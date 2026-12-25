# Tính bit timing cho FlexCAN (S32K344, classical CAN)

Phạm vi: thanh ghi `CTRL1` (chế độ mặc định của driver, `CBT = 0`). Code tương ứng: `can/src/can_timing.c`.

Ký hiệu nguồn:
- **[RM]**: S32K3xx Reference Manual Rev. 11, §73.3.10.8 (Protocol timing), §73.6.2.3 (CTRL1), Table 508, Table 513. Đọc qua bản trích `docs/01_CAN_FlexCAN.md`, chưa đối chiếu từng trang với PDF.
- **[Chung]**: kiến thức CAN chung. ISO 11898-1 không có trong workspace, nên các ý này chưa xác minh từ chính tiêu chuẩn.

## Quy trình

1. **Số xung clock mỗi bit:** `N = f_PE / bitrate`. Không chia hết thì không tạo được đúng bitrate với clock đó. [RM, Equation 13, 14]
2. **Phân tích `N = P × T`:** `P` là prescaler (1 đến 256), `T` là số TQ mỗi bit.
   - `T` tối thiểu 8. [RM]
   - `T` tối đa với `CTRL1` là `1 + 8 + 8 + 8 = 25`.
3. **Chia `T = 1 + Prop + PS1 + PS2`.** Sync cố định 1 TQ, không có trường thanh ghi. [RM §73.3.10.8.2]

   | Đoạn | Giới hạn trong `CTRL1` |
   |---|---|
   | Prop | 1 đến 8 |
   | PS1 | 1 đến 8 |
   | PS2 | 2 đến 8 (PS2 ≥ 2 vì IPT = 2 TQ) |

4. **Bảng tuân thủ** (Table 508 [RM]): với mỗi PS2, `TSEG1 = Prop + PS1` và RJW phải nằm trong

   | PS2 | TSEG1 | RJW |
   |---|---|---|
   | 2 | 5 đến 10 | 1 đến 2 |
   | 3 | 4 đến 11 | 1 đến 3 |
   | 4 | 5 đến 12 | 1 đến 4 |
   | 5 | 6 đến 13 | 1 đến 4 |
   | 6 | 7 đến 14 | 1 đến 4 |
   | 7 | 8 đến 15 | 1 đến 4 |
   | 8 | 9 đến 16 | 1 đến 4 |

   RM nhắc người dùng phải tự bảo đảm bit time tuân thủ ISO 11898-1.
5. **Điểm lấy mẫu:** `(1 + Prop + PS1) / T`. Driver nhắm gần 80%. Dải thường dùng khoảng 75 đến 87,5%. [Chung]
6. **RJW:** theo bảng ở bước 4. RJW không nên lớn hơn PS1. [Chung]
7. **Độ dài Prop:** `Prop × TQ` phải lớn hơn trễ vòng lặp (TXD đến bus đến RXD, hai chiều). [Chung]
8. **Mã hóa vào `CTRL1`.** Mỗi trường lưu `giá trị − 1`:

   ```text
   CTRL1 = (P−1)<<24 | (RJW−1)<<22 | (PS1−1)<<19 | (PS2−1)<<16 | (Prop−1)
   ```

9. **Kiểm lại:** `bitrate = f_PE / (P × T)`. Clock bus ngoại vi (CHI) phải lớn hơn clock PE và đủ số xung mỗi bit theo Table 513. [RM §73.3.11.1]

## Ví dụ: 16 MHz, 500 kbit/s (cấu hình thật của board)

`N = 32`, ứng viên `T = 8` (P = 4) và `T = 16` (P = 2).
Với `T = 16`: PS2 = 3 cần TSEG1 = 12, vượt giới hạn 11, nên loại. PS2 = 4 cần TSEG1 = 11 (trong giới hạn 12), điểm lấy mẫu `12 / 16 = 75%`.

Driver chọn `Sync 1 + Prop 7 + PS1 4 + PS2 4`, P = 2, RJW = 4, `CTRL1 = 0x01DB0006`.
Bitrate 2 µs mỗi bit đã được xác minh bằng logic analyzer (2026-12-22). Điểm lấy mẫu chưa đo.

## Bài tập

**Bài 1.** Clock PE = 40 MHz, bitrate 500 kbit/s. Liệt kê mọi cặp (P, T) hợp lệ. Với từng T, tìm điểm lấy mẫu tốt nhất theo bảng ở bước 4 (gần 80%). Chọn phương án cuối, ghi bộ Sync/Prop/PS1/PS2 và RJW.

**Bài 2.** Giải mã `CTRL1 = 0x0F490004`: tìm P, RJW, PS1, PS2, Prop và tổng T. Nếu clock PE = 80 MHz thì bitrate và điểm lấy mẫu là bao nhiêu?

**Bài 3.** Clock PE = 16 MHz, bitrate 250 kbit/s. Tính bộ số theo quy trình rồi mã hóa thành giá trị `CTRL1` đầy đủ.

**Bài 4.** Với clock PE = 16 MHz, các bitrate sau có tạo được không? Nếu không thì vì sao: (a) 300 kbit/s, (b) 125 kbit/s, (c) 1 Mbit/s.

**Bài 5.** Bộ `1 + 7 + 5 + 3`, P = 2.
- Mục nào của quy trình bị vi phạm?
- Mã hóa thành `CTRL1`.
- Giả sử trễ vòng lặp là 400 ns (số minh họa, không phải của TJA1043) và 1 TQ = 125 ns. Prop = 7 có đủ không?

## Ghi chú

- Hàm tự động của driver chỉ chọn trong Table 508 và nhắm 80%. Chưa có tùy chọn để người dùng chỉ định bit timing (đang bàn: thêm trường tùy chọn trong `config`).
- Mở rộng bằng thanh ghi `CBT` (đoạn dài hơn) chưa được dùng. Nếu cần, phải sửa driver để bật `CBT[BTF]`.
