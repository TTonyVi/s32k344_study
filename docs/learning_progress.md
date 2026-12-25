# Learning progress — S32K344 Protocol Driver

Cập nhật: 2026-12-21

## Trạng thái hiện tại

- **Protocol:** CAN (FlexCAN)
- **Phase:** driver RX/TX polling
- **Trạng thái:** S32DS PROJECT BUILDS, HOST TESTS PASS / BOARD TEST PENDING
- **Topic:** review driver; tiếp theo là clock và `Board_CanInit()`

## Đã học (các buổi trước)

- Controller và transceiver, data path, hai loại arbitration.
- ACK Error, Bit Error, acceptance filter.
- RX Message Buffer, IFLAG/IMASK, W1C, polling và interrupt.
- API `CAN_ReceivePolling()`.
- SPSC ring buffer, ownership `head`/`tail`.
- Nhiều RX MB không mặc nhiên là FIFO.

## Đã hoàn thành trong buổi 2026-12-21

- Round-robin, `next_mb`, starvation.
- Frame budget: đánh đổi giữa thời gian chạy của hàm và nguy cơ overrun.
- Xử lý Queue đầy, overrun và giới hạn của bộ đếm overrun.
- TIMER dùng chung trong một instance; unlock không tự clear IFLAG.

## Quyết định đã thống nhất

- `next_mb` là MB ngay sau MB vừa đọc thành công, giữ giá trị giữa các lần gọi.
- MB rỗng thì bỏ qua; mỗi lần gọi quét tối đa một vòng.
- Kiểm tra Queue đầy ở đầu thân vòng lặp, trước khi đọc MB. Đầy thì `break`, không đụng vào MB.
- Đọc MB thấy `OVERRUN` thì tăng bộ đếm (`rx_overrun_count`) và vẫn lấy frame.
  - Bộ đếm là số lần phát hiện overrun, không phải số frame mất.
- Frame chờ trong MB khi Queue đầy: nếu bị ghi đè thì mất frame cũ, giữ frame mới.
- Một producer duy nhất cho Queue, nên `CAN_ReceivePolling()` chưa cần tách thành hai hàm.
- API: `CAN_StatusType CAN_RxProcess(void)`; thêm `CAN_QUEUE_FULL` vào enum.
  - Mặc định `CAN_NO_DATA`; Enqueue thành công thì `CAN_OK`; Queue đầy thì `CAN_QUEUE_FULL` (ưu tiên cao nhất).
  - `CAN_QUEUE_FULL`: bên gọi Dequeue trước rồi gọi lại.

## Register facts

Nguồn: S32K3xx Reference Manual Rev. 11 (2025-07-11), đọc qua bản trích `docs/01_CAN_FlexCAN.md`.
**Chưa đối chiếu từng trang với PDF gốc.**

| Nội dung | Vị trí |
|---|---|
| CODE RX MB: INACTIVE `0000b`, EMPTY `0100b`, FULL `0010b`, OVERRUN `0110b` | Table 529, p.3216 trở đi |
| Sau khi đọc và unlock, CODE vẫn là FULL | §73.3.4, p.3075; Table 529 |
| Trình tự: đọc CS → chờ BUSY = 0 → đọc MB → clear IFLAG → đọc TIMER | §73.3.4, p.3075 |
| Poll IFLAG, không poll CODE | §73.3.4, p.3075 |
| Unlock: đọc TIMER, đọc CS của MB khác, hoặc ghi CS (không khuyến nghị) | §73.3.7.3, p.3083 |
| TIMER: một thanh ghi 16-bit cho mỗi instance, offset `8h` | §73.6.2.4, p.3137 |
| Chọn MB khi nhiều MB cùng khớp phụ thuộc `MCR[IRMQ]` | §73.3.5.1, p.3078 |

Board (UM12406 Rev. 2.4): CAN0_RX = PTA6, CAN0_TX = PTA7, TJA1043 (EN = PTC21, STB = PTC20), connector J15. Potentiometer: PTA9 (ADC0_P7).

## Code

Viết theo yêu cầu trực tiếp của người học, người học chưa review.

- `can/include/`: `can.h` (API chính), `can_types.h`, `can_rx.h`, `can_rx_queue.h`
- `can/src/`: `can.c` (`CAN_Init`, `CAN_SendMessage`, `CAN_GetErrorState`), `can_timing.c`, `can_receive.c`, `can_rx_process.c`, `can_rx_queue.c`; `can/private/`: `can_regs.h`, `can_timing.h` (header riêng của driver)
- `can/tests/`: `test_can_driver.c` (FlexCAN giả lập), `test_can_rx_process.c`

Phạm vi: CAN0, classical CAN, Standard ID, polling, tối đa 32 MB. RX MB đứng trước, sau đó mỗi message TX một MB.

## Build/test

- 2026-12-21: hai chương trình test chạy qua trên PC (zig cc, bản tạm, không cài vào máy).
- Biên dịch sạch cho Cortex-M7 bằng arm-none-eabi-gcc 10.2 trong S32DS 3.4 (`-Wall -Wextra -Werror`).
- **Chưa chạy trên board.** FlexCAN giả lập viết theo cách hiểu RM, không thay được test phần cứng.

## Câu hỏi và việc còn mở

- ĐÃ XÁC MINH (2026-12-23): dải RAM cần khởi tạo của **S32K344 FlexCAN0** là `080h–ADFh` và `C20h–31FFh` (bảng "FlexCAN memory initialization" trong RM, bản trích `docs/01_CAN_FlexCAN.md` dòng 261; §73.3.15). Khớp với code `InitRam`. Board đã chạy không fault.
- Giới hạn chờ (`CAN_ACK_RETRY_LIMIT`, `CAN_BUSY_RETRY_LIMIT`) là số tự chọn.
- Clock CHI phải lớn hơn PE clock (§73.3.11.1); cần bảo đảm khi cấu hình clock.
- `CAN_RxProcess()` bỏ qua `CAN_ERROR` từ `CAN_ReceivePolling()` như MB rỗng.
- Máy có S32DS 3.4; CLAUDE.md ghi 3.5, cần xác nhận.
- Thiếu tài liệu: S32K344 datasheet, errata.

## Bước tiếp theo

1. Người học review kiến trúc driver.
2. Clock và `Board_CanInit()` (PTA6, PTA7, TJA1043).
3. Test loopback nội bộ trên một board, rồi test hai board.

## Thiết kế `CAN_Init()` (bắt đầu 2026-12-21, người học đã đồng ý chuyển sang)

- Ngoài driver: clock (khởi tạo hệ thống), pin mux và TJA1043 (`Board_CanInit()`).
- Trong `CAN_Init(&config)`: Freeze mode, bit timing, MB/filter, khởi tạo Queue, thoát Freeze.
- `config` (chốt): PE clock, bitrate, danh sách RX (ID, mask), danh sách ID TX. Register do driver tự lo.
- Đã chốt trình tự `CAN_Init()`: kiểm tra config và bit timing → bật module → Freeze → bit timing → MB RAM, RX MB, filter → Queue → thoát Freeze. Các bước chờ phần cứng đều có timeout (`CAN_TIMEOUT`).
- Người học chọn thiết kế TX (`CAN_SendMessage()`) trước khi viết `CAN_Init()`.

## Thiết kế TX (`CAN_SendMessage()`)

- Non-blocking. `CAN_OK`: driver đã nhận yêu cầu gửi, chưa phải đã gửi xong. TX MB bận: `CAN_BUSY` (cần thêm vào enum).
- Driver không quyết định thay hay chờ; tầng trên giữ giá trị tốc độ mới nhất (mượn cách chia tầng của AUTOSAR, chưa đối chiếu SWS).
- Phiên bản đầu không dùng abort: chấp nhận ECU2 nhận một frame cũ trước khi nhận giá trị mới.
- Application kết luận mất liên lạc theo ngưỡng thời gian; driver chỉ cung cấp `CAN_BUSY` và trạng thái lỗi (dự kiến `CAN_GetErrorState()`).
- Mỗi message TX có TX MB riêng (ví dụ tốc độ, cảnh báo) để message ưu tiên thấp không chặn message ưu tiên cao.
- Application gọi bằng tên logic (`CAN_TX_SPEED`), `config` ánh xạ sang ID và MB. `CTRL1[LBUF] = 0`: ID nhỏ nhất gửi trước.

## Project S32DS (2026-12-21, theo yêu cầu trực tiếp)

- `s32ds/S32K344_CAN_Driver/` (liên kết tới `can/src`), đã import vào `C:\NXP\workspace` (S32DS 3.4).
- Cấu hình `LOOPBACK`, `SENDER`, `RECEIVER`: build 0 lỗi, 0 cảnh báo. Driver có thêm `config.loopback`.
- Register clock/pin trong `board/`: theo RM, UM12406; giá trị FXOSC lấy từ cấu hình RTD của `twoCanNode`.
- Chưa xác minh trên board: trình tự clock, startup tự viết, khởi tạo RAM FlexCAN, tần số core (chu kỳ gửi), SIUL2 không cần bật clock.

**Kết quả test trên board:**
- 2026-12-22, `LOOPBACK`: **đạt** (người học báo, xem `g_app`). `initStep = 3`, `initStatus = CAN_OK`, `txAccepted = rxFrames = 29`, `txBusy = 0`, `overruns = 0`, `CAN_ERROR_ACTIVE`, đèn xanh chớp.
- Đã chứng minh: clock/`CAN_Init`/khởi tạo RAM không fault, đường TX và RX polling, IFLAG/unlock.
- Chưa chứng minh (loopback không qua chân): pin PTA6/PTA7, TJA1043, bitrate thật, ACK, thứ tự byte với DLC > 1.

- 2026-12-22, `SENDER` + `RECEIVER` hai board: **đạt** (người học báo). Hai board nháy xanh giống nhau; rút dây thì board nhận sáng đỏ.
- 2026-12-22, logic analyzer (PTA6 = RX, PTA7 = TX của board gửi): **đã xác minh**. Giải mã ra `Standard CAN Identifier 0x100`, `Data 0xC8` (= 200), có CRC và bit ACK (RX thấy ACK, TX thấy recessive nên analyzer ghi NACK ở phía TX).
  - Bitrate: `data_field` 14 µs cho 8 bit, `crc_field` 28 µs cho 15 bit, tức 2 µs/bit = **500 kbit/s** (đo bằng thiết bị ngoài).
  - Core clock: hai khung liên tiếp cách nhau ≈ 49,9 ms trong khi code đặt 100 ms với giả định core 24 MHz, suy ra core = **48 MHz**. Đã sửa `TICK_RELOAD` thành 48000; cần nạp lại để kiểm tra chu kỳ 100 ms. Chưa tra RM về điểm này.
- Chưa kiểm: thứ tự byte với DLC > 1, bus-off, phục hồi sau khi cắm lại dây, tải bus cao.

**Bước tiếp theo:** nạp lại `SENDER`, đo lại chu kỳ (kỳ vọng 100 ms); sau đó chọn hạng mục tiếp (ngắt RX, ADC, UART + GUI).

## Thiết kế RX interrupt (2026-12-23, người học xác nhận từng quyết định; CHƯA có code)

Giữ code polling (dùng lại, không viết lại). Mỗi MB chỉ một bên đọc.

- ISR không chờ BUSY: gặp BUSY thì bỏ qua MB đó, giữ IFLAG, quét tiếp MB khác, lần ngắt sau đọc lại (cờ còn bật nên ISR vào lại ngay; hành vi ngắt theo mức là kiến thức chung, chưa tra RM).
- Queue đầy: ISR không đọc MB, tắt bit IMASK của MB RX rồi thoát (nếu không, cờ còn bật làm ISR bị gọi liên tục, `main` đói, không ai Dequeue: livelock).
- IMASK1 chỉ ISR và `main` được sửa. Phía `main` sửa trong critical section bằng cách chặn riêng IRQ FlexCAN0_1 trong NVIC (không dùng PRIMASK), khôi phục trạng thái cũ, có barrier. ISR không bao giờ chờ `main` (một core, ISR chen ngang → deadlock).
- `s_rxOverrunCount`: chỉ ISR ghi (trong chế độ ngắt); khai báo `volatile` hoặc `_Atomic`. Khác `head`/`tail` vì `head` công bố dữ liệu slot nên cần acquire/release.
- Chỉ bật IMASK cho MB RX (MB0..rxCount-1); TX MB (từ rxCount) không sinh ngắt. Layout MB trong code: RX trước, TX sau (`can.c:10`).
- Tránh gọi nhầm: chọn phương án B. Lõi nội bộ dùng chung; `CAN_RxProcess()` công khai cho polling và trả `CAN_ERROR` nếu đang ở chế độ ngắt; handler ngắt không khai báo trong header công khai. `CAN_ConfigType` thêm trường chọn chế độ.
- Bật lại IMASK: chọn phương án 1, hàm công khai kiểu `CAN_ReceiveMessage()` (Dequeue rồi bật lại IMASK nếu đang bị tắt vì Queue đầy). Thứ tự: **Dequeue trước, kiểm tra cờ `s_rxMasked` sau**.
- Đã xác minh (2026-12-23, `docs/05`, S32K3xx_interrupt_map.xlsx): FlexCAN0_1 (MB line 0–31) = vector 126, IRQ 110, địa chỉ vector `0x1F8`; FlexCAN0_0 (bus-off/lỗi) = vector 125, IRQ 109; FlexCAN0_2 (MB 32–63) = vector 127, IRQ 111. RM §73.6.2.11: nếu IFLAG đang set, ghi IMASK1 có thể set hoặc xóa yêu cầu ngắt.
- Chưa xác minh/chưa làm: ghi chú NVIC/barrier cho S32K344, mục nhập bảng vector trong `startup.S`, mức ưu tiên NVIC; tắt bit IMASK của riêng MB hay của tất cả RX MB; ISR quét theo `rxCount`/budget hay theo cờ IFLAG1; trường chọn chế độ trong `CAN_ConfigType`.

## Mini project hai chiều (2026-12-23, người học đề xuất; thiết kế đang mở, CHƯA có code)

- Kiến trúc đã chốt: Node A đọc biến trở, gửi SPEED cho Node B; Node B đẩy tốc độ lên PC qua UART; PC yêu cầu tăng tốc/giảm tốc/dừng xe, Node B gửi COMMAND qua CAN cho Node A; Node A chỉ báo bằng LED, không tác động biến trở. Tài liệu: `can/docs/mini_project_design.html`.
- SPEED: giữ giá trị mới nhất. **Đã chốt phương án 4 cho lệnh:** `CMD_STOP` (dừng xe) có ID riêng và MB riêng (ID nhỏ nhất); `CMD_ADJUST` (tăng/giảm) chung một ID, số MB chưa chốt. Rủi ro còn mở: hàng đợi phần mềm là một FIFO chung nên STOP có thể xếp sau các frame khác. Chưa chốt: ID cụ thể, chu kỳ, mã hóa lệnh, ý nghĩa LED, giao thức UART, có cần phản hồi từ node A.
- **Đã chốt thêm (2026-12-24, người học xác nhận):** (a) `CMD_ADJUST` dùng **1 MB**, giữ thứ tự nhờ FIFO phần mềm; chấp nhận giới hạn đã biết: **ADJUST có thể mất một lần bấm khi hàng đợi đầy** (frame mới ghi đè frame cũ trong MB, CODE=OVERRUN; RM Table 529). Đã loại: 2 MB (đảo thứ tự giữa các MB cùng ID, cần IRMQ=1 và Timestamp/số thứ tự, chưa xác minh) và lệnh "đặt mức". (b) Che ngắt **theo từng hàng đợi** khi có nhiều hàng đợi: ISR chỉ xoá bit IMASK1 của các MB thuộc hàng đợi đầy (`qmask[q]`, tính ở Init, chỉ đọc); `CAN_ReceiveMessage()` chỉ bật lại bit của hàng đợi vừa Dequeue; "hàng đợi q bị che" suy ra từ `(IMASK1 & qmask[q]) == 0`, **không cần biến `s_rxMasked` riêng** (chỉ dùng ở chế độ ngắt, sau Init). Ghi IMASK1 vẫn trong vùng găng chặn IRQ 110. Hàng đợi ưu tiên: strict priority, chấp nhận starvation, ghi giới hạn vào tài liệu API. Câu hỏi đang chờ người học: khi main bật lại IMASK, frame đang nằm trong MB (IFLAG=1) có làm ISR chạy ngay không (người học trả lời "ISR không chạy vì đang bị che", cần sửa: bật lại thì ISR chạy ngay). Ngoài ra người học muốn dùng sơ đồ ASCII trong chat; sơ đồ ở `can/docs/diagrams/` (Mermaid, Draw.io). Mục 6.3 của manual chưa cập nhật theo các quyết định này.
- **Đã chốt thiết kế quét MB của ISR (2026-12-24, người học xác nhận):** (1) Câu hỏi "tắt IMASK của MB hay tất cả RX MB" và "quét theo `rxCount`/budget hay theo cờ IFLAG1" ở mục RX interrupt phía trên **đã được trả lời**: che theo từng hàng đợi (xem trên), quét **theo cờ**. (2) Vào ISR: `pending = IFLAG1 & IMASK1` chụp một lần; duyệt các bit đang bằng 1 từ MB thấp đến cao, mỗi MB tối đa một frame mỗi lần vào; hàng đợi của MB đầy thì xoá bit IMASK1 của hàng đợi đó (`qmask`) và bỏ qua; MB BUSY thì bỏ qua và giữ IFLAG; còn lại thì đọc, Enqueue, xoá IFLAG (W1C, chỉ bit của mình), đọc TIMER. (3) **Không budget, không `s_nextMb` trong ISR**: không bị cắt giữa chừng nên không MB nào bị bỏ đói; thời gian ISR bị chặn trên bởi `rxCount` frame (ước lượng thời gian thực tế **chưa đo**). (4) Quy ước cấu hình: **MB index thấp = được phục vụ trước** (message quan trọng đặt ở MB nhỏ), phải ghi vào tài liệu API. (5) Bật lại IMASK khi IFLAG đang bằng 1 thì ISR chạy ngay (RM ghi ở IMASK1; người học đã trả lời đúng). Bước kế tiếp: thống nhất API và pseudo-code (trường chọn chế độ trong `CAN_ConfigType`, tên handler, bật IRQ 110, ưu tiên NVIC), chưa viết code. Còn chưa xác minh: bảng vector `startup.S`, mức ưu tiên NVIC, ISER/ICER cho IRQ 110.
- **Code RX ngắt đã viết (2026-12-24, người học yêu cầu viết code trực tiếp; một hàng đợi, chưa có hàng đợi ưu tiên):**
  - API: `CAN_RxModeType` (`can_types.h`, POLLING=0 mặc định / INTERRUPT=1), trường `rxMode` cuối `CAN_ConfigType`; `CAN_ReceiveMessage()` (`can_rx.h`) là đường đọc công khai duy nhất ở cả hai chế độ (Dequeue trước, rồi bật lại IMASK nếu bị che); `g_canRxQueue` và `CAN_RxProcess_Init()` chuyển sang header nội bộ mới `can/private/can_rx_internal.h`; `CAN_RxProcess()` trả `CAN_ERROR` ở chế độ ngắt. Ở chế độ polling ứng dụng vẫn tự gọi `CAN_RxProcess()` (Claude tự chọn, người học chưa duyệt).
  - `can_receive.c`: lõi `CAN_ReadRxMb(mb, msg, waitBusy)`; ISR `FlexCAN0_1_IRQHandler` (chụp `IFLAG1 & IMASK1` một lần, MB thấp trước, mỗi MB một frame, hàng đợi đầy thì xoá bit RX trong IMASK1, BUSY thì bỏ qua); `CAN_RxIrq_Start/Stop/ResumeIfMasked` (vùng găng chỉ chặn IRQ 110). `can.c`: Init kiểm tra `rxMode`, dừng IRQ trước khi làm gì, thứ tự queue → NVIC → IMASK1.
  - NVIC (`can_regs.h`): ISER `0xE000E100`, ICER `0xE000E180` + DSB/ISB — **kiến thức chung ARMv7-M, chưa đối chiếu tài liệu S32K344**; mức ưu tiên NVIC để mặc định (chưa đặt). Có thể S32K344 cần cấu hình định tuyến ngắt riêng: **chưa xác minh**.
  - Board: `startup.S` thêm IRQ 0..109 → `Fault_Handler`, IRQ 110 → `FlexCAN0_1_IRQHandler`; `Board_InterruptsEnable()` (`cpsie i`, vì `Reset_Handler` tắt ngắt toàn cục) gọi trong `main` sau `CAN_Init`; `main.c` có `APP_RX_INTERRUPT` (mặc định 1, `-DAPP_RX_INTERRUPT=0` để quay lại polling).
  - **Kết quả thực tế:** host test (`gcc` msys32 của S32DS, `-Wall -Wextra -Wpedantic -Werror`): `test_can_driver.c` (có `TestInterrupt`: 1 frame, 2 MB cùng lúc, BUSY, đầy hàng đợi → che, đọc → bật lại trong vùng găng, giữ thứ tự 7+1 frame, Init lại tắt ngắt) và `test_can_rx_process.c` đều PASS. Thử đột biến (bỏ che IMASK; bỏ vùng găng) → test FAIL đúng chỗ. Build ARM gcc 10.2 thủ công ngoài project (cùng cờ compile) cho 3 vai trò × 2 chế độ: 0 cảnh báo, link OK; vector 126 (`0x4005F8`) trỏ đúng handler. **Chưa chạy trên board.**
  - **Sự cố:** lệnh `make clean` của Claude đã xoá toàn bộ thư mục build tự sinh `LOOPBACK/`, `SENDER/`, `RECEIVER/` (makefile, .args, .elf). Mã nguồn, `.cproject`, launch không bị ảnh hưởng; cần **Build lại trong S32DS** để IDE sinh lại.
  - Chưa làm: hàng đợi ưu tiên + `qmask` theo từng hàng đợi (hiện một hàng đợi nên mask = tất cả RX MB), cập nhật manual mục 6, test trên board.
- Chưa xác minh: chân ADC cho biến trở, LPUART nào nối cổng USB/virtual COM của board (cần UM12406).
- Lộ trình đề xuất (chưa duyệt): (1) hai chiều trên CAN với dữ liệu giả, (2) RX ngắt, (3) ADC, (4) UART + giao diện PC.

## Tài liệu tra cứu (2026-12-23, theo yêu cầu trực tiếp)

- `can/docs/driver_manual.html`: manual HTML cho cả TX/RX, từ thiết kế tới thanh ghi/bit và lý do. Đã viết: §1 tổng quan, §2 `CAN_Init`, §3 `CAN_ReceivePolling`, §4 `CAN_SendMessage`, §5 `CAN_RxProcess` + hàng đợi, §6 ngắt RX (chỉ phần thiết kế). Chưa viết: lỗi/bus-off, TX completion, kiểm thử board. Cần cập nhật §6 khi có code ISR. Cả hai tài liệu HTML được chia tab (manual: Tổng quan / Khởi tạo / Truyền / Nhận / Nhận bằng ngắt; mini project: Tổng quan / Node A / Node B / Lệnh dồn dập và MB / Triển khai / Việc cần chốt). Phần thiết kế của từng hàm có lưu đồ SVG (sinh bằng script tạm, nhúng thẳng vào HTML; đã kiểm tra hiển thị bằng Edge headless).
