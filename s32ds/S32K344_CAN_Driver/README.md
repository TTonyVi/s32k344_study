# S32K344_CAN_Driver — test driver CAN trên FRDM-A-S32K344

Driver nằm ở `../../can` (project liên kết tới đó, không copy). Code board: `board/`, startup: `startup/`.
Không dùng RTD/MCAL. S32DS 3.4. **Chưa chạy trên board lần nào.**

## Ba cấu hình build

| Cấu hình | Dùng để | Cần gì |
|---|---|---|
| `LOOPBACK` | FlexCAN tự nhận frame của mình | 1 board, không cần dây |
| `SENDER` | gửi tốc độ giả lập 0..200 mỗi 100 ms | ECU1 |
| `RECEIVER` | nhận tốc độ | ECU2 |

Launch tương ứng: `Project_Settings/Debugger/S32K344_CAN_Driver_<cấu hình>.launch`.

## Cách test

1. Build cấu hình (mũi tên cạnh nút búa), rồi Run > Debug Configurations > `S32K344_CAN_Driver_<cấu hình>` > Debug, sau đó Resume.
2. Làm `LOOPBACK` trước.
3. Sau đó nối J15 hai board: CANH-CANH (chân 1), CANL-CANL (chân 2), GND-GND (chân 3).
   Không thêm điện trở ngoài, không nối VSUP. Nạp `SENDER` và `RECEIVER`, cắm từng board khi nạp.

## Đèn RGB

| Đèn | Ý nghĩa |
|---|---|
| Xanh lá đảo trạng thái (~5 Hz chớp) | hoạt động bình thường |
| Xanh dương | tốc độ > 150 |
| Đỏ | quá 0,5 s không gửi/nhận được, bus-off, lỗi khởi tạo hoặc fault |

Lệnh đỏ và xanh lá chỉ sáng lúc đầu khi RECEIVER chưa thấy SENDER là bình thường.

## Xem trong debugger (Expressions: `g_app`)

- `initStep`: 1 = clock lỗi, 2 = `CAN_Init` lỗi (xem `initStatus`), 3 = đang chạy.
- `txAccepted`, `txBusy`, `rxFrames`, `overruns`, `errorState`, `speed`.

Nếu chương trình dừng trong `Fault_Handler`: đọc `0xE000ED28` (CFSR) và `0xE000ED38` (BFAR).

## Giới hạn đã biết

- Tốc độ là số giả lập, chưa đọc biến trở (chưa có driver ADC).
- Core chạy 48 MHz sau reset (suy ra từ đo logic analyzer: chu kỳ gửi ra 50 ms khi code giả định 24 MHz); chưa tra RM, nhưng chu kỳ 100 ms giờ phải đúng.
- System clock giữ mặc định sau reset (FIRC); PE clock CAN lấy từ thạch anh 16 MHz.
