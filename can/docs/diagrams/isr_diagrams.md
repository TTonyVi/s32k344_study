# Sơ đồ RX ngắt: hàng đợi theo từng nhóm MB

> **Giả định minh họa, chưa phải thiết kế đã chốt.** MB0 = STOP, MB1 = ADJUST (một MB, đã chốt), MB2 = tin nhắn thường khác để minh họa hàng đợi nhiều MB, hai hàng đợi.
> Mở file này rồi bấm **Open Preview to the Side** (Ctrl+K V) để xem sơ đồ.

## 1. Cấu trúc dữ liệu: MB, hàng đợi, bit IMASK1

```mermaid
flowchart LR
    subgraph HW["Phần cứng FlexCAN0 (MB0..MB2 là RX)"]
        MB0["MB0<br/>ID: STOP"]
        MB1["MB1<br/>ID: ADJUST"]
        MB2["MB2<br/>ID thường khác"]
    end

    subgraph IM["IMASK1: bit n cho ngắt của MBn"]
        B0["bit 0"]
        B1["bit 1"]
        B2["bit 2"]
    end

    subgraph SW["Phần mềm"]
        Q0[("Hàng đợi 0<br/>ưu tiên")]
        Q1[("Hàng đợi 1<br/>thường")]
    end

    MB0 -- "qIndex = 0" --> Q0
    MB1 -- "qIndex = 1" --> Q1
    MB2 -- "qIndex = 1" --> Q1

    B0 -.-> MB0
    B1 -.-> MB1
    B2 -.-> MB2

    QM["qmask[0] = 0b001<br/>qmask[1] = 0b110<br/>tính ở Init, chỉ đọc"]
    QM -.-> B0
    QM -.-> B1
    QM -.-> B2
```

## 2. Dòng thời gian: hàng đợi 1 đầy, che, rồi bật lại

Phần có dấu `?` là câu hỏi dành cho bạn điền.

```mermaid
sequenceDiagram
    autonumber
    participant Bus as Bus CAN
    participant MB as MB1 (thuộc hàng đợi 1)
    participant ISR as ISR FlexCAN0_1
    participant Q as Hàng đợi 1
    participant App as main / ứng dụng

    Bus->>MB: frame ADJUST
    MB->>ISR: IFLAG1 bit 1 = 1 và IMASK1 bit 1 = 1 → ngắt
    ISR->>Q: Enqueue được (còn chỗ)

    Note over Q: Hàng đợi 1 đã đầy (7 frame)

    Bus->>MB: frame ADJUST tiếp theo
    MB->>ISR: ngắt
    ISR->>Q: kiểm tra: đầy, không đọc MB
    ISR->>MB: IMASK1 &= ~qmask[1] (che bit 1 và bit 2)
    Note over ISR: thoát ISR. Hàng đợi 0 (MB0) không bị đụng

    Bus->>MB: frame ADJUST mới đến lúc đang bị che
    Note over MB: ❓ Frame đang ở đâu? IFLAG1 bit 1 = ?

    App->>Q: CAN_ReceiveMessage: Dequeue
    App->>App: vào vùng găng (chặn IRQ 110)
    App->>MB: IMASK1 |= qmask[1]
    App->>App: ra vùng găng

    Note over MB,ISR: ❓ ISR có chạy ngay không? Vì sao?
```

## 3. Máy trạng thái của một hàng đợi (suy ra từ IMASK1)

```mermaid
stateDiagram-v2
    [*] --> BinhThuong: Init bật IMASK1 bit của hàng đợi
    BinhThuong: Bình thường<br/>(IMASK1 & qmask) == qmask
    BiChe: Bị che<br/>(IMASK1 & qmask) == 0

    BinhThuong --> BiChe: ISR thấy hàng đợi đầy<br/>IMASK1 &= ~qmask
    BiChe --> BinhThuong: main Dequeue rồi<br/>IMASK1 |= qmask (trong vùng găng)
```

## 4. Ai ghi cái gì

| Dữ liệu | Bên ghi | Ghi khi nào | Cần bảo vệ race? |
|---|---|---|---|
| `qmask[q]` | `CAN_Init()` | một lần lúc init | Không, chỉ đọc sau init |
| Bit IMASK1 (xoá) | ISR | hàng đợi đầy | Có: IMASK1 là thanh ghi đọc-ghi thường (RMW) |
| Bit IMASK1 (đặt) | `CAN_ReceiveMessage()` | sau Dequeue, nếu đang bị che | Có: làm trong vùng găng chặn IRQ 110 |
| `head` của hàng đợi | ISR | mỗi lần Enqueue | Release/acquire với `tail` |
| `tail` của hàng đợi | main | mỗi lần Dequeue | Release/acquire với `head` |
