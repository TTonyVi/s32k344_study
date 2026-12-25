# S32K3xx Communication Peripherals - Driver Reference Pack (CAN/CAN-FD, LIN, Ethernet)

Extracted from **S32K3xx Reference Manual, Rev. 11, 2025-07-11** (NXP), Part "Communication".
Purpose: let any coding agent write bare-metal / HAL drivers for FlexCAN, LIN (on LPUART) and Ethernet (EMAC / GMAC) **without opening the 5267-page PDF**.

Every section heading carries the manual section number (`§`) and the PDF page (`PDF p.N`, identical to the page counter printed in the manual) so the original can be opened for figures.

## 1. Files

| File | Content | Size |
|---|---|---|
| `01_CAN_FlexCAN.md` | FlexCAN / CAN-FD, manual ch.73 (PDF p.3062-3237). Whole chapter: instances, modes, TX/RX/matching, RX FIFO, bit timing, interrupts, init sequence (§73.5.1), all 41 registers, message-buffer layouts | ~360 KB |
| `02_LIN_LPUART.md` | LPUART, manual ch.77 (PDF p.4605-4690). S32K3 has **no separate LIN controller**: LIN is done on LPUART (break generation/detection in hardware, frame/checksum/scheduling in software). Whole chapter, all 23 registers | ~145 KB |
| `03_ETH_EMAC.md` | EMAC (10/100, MII/RMII), manual ch.75 (PDF p.3288-3877). Architecture, signals, PHY interfaces, filtering basics, flow control, loopback, descriptors (TX/RX), programming/init sequences, registers (MAC, MDIO, MMC counters, MTL, DMA) | ~500 KB |
| `03_ETH_EMAC_advanced.md` | EMAC optional features: VLAN, Rx parser, IEEE 1588/PTP, EST/FPE/TBS/AVB, safety (ECC/FSM), L3/L4 filters + their registers | ~430 KB |
| `04_ETH_GMAC.md` | GMAC (10/100/1000, MII/RMII/RGMII), manual ch.76 (PDF p.3878-4604). Same structure as EMAC (same Synopsys DWC_EQOS core, plus Gbit, more queues/channels) | ~615 KB |
| `04_ETH_GMAC_advanced.md` | GMAC optional features (same split as EMAC) | ~590 KB |
| `05_S32K344_172HDQFP_pinmux_irq_clock.md` | **Part-specific pack for S32K344 in 172 HDQFP**: pin mux tables for CAN0-5, LPUART0-15 and EMAC (pin number, port, MSCR/IMCR index and address, SSS code), NVIC vectors/IRQ numbers, MSCR/IMCR register definitions, PHY mode select (`DCMRWF1[MAC_CONF_SEL]`) and EMAC clock-mux bits (DCM_GPR), clocking sections for FlexCAN/EMAC/LPUART. Built from the IOMUX and interrupt-map spreadsheets embedded in the PDF plus RM chapters 4, 10, 24, 38 | ~90 KB |
| `registers.json` | Machine-readable register map for all four modules: base addresses, and per register `abbr, name, offset, width, access, reset, section, pdf_page, file, fields[{bits,name,title}]` (1,052 EMAC fields, 1,563 GMAC fields, 189 CAN fields, 146 LPUART fields). Use it to generate `*_regs.h` / bit-field structs | ~1 MB |

Register counts: CAN 41, LPUART 23, EMAC 283, GMAC 396 (equal to the number of rows in each memory-map table).

## 2. How an agent should read this (files are large - do not load whole)

1. Read this README, then the **Chip-specific** section (`§73.1`, `§77.1`, `§75.1`, `§76.1`) at the top of the module file: instances, FIFO sizes, clock restrictions.
2. Grep, do not scroll. Patterns:
   - register detail: `grep -n "^#### MCR " 01_CAN_FlexCAN.md` (headings are `#### ABBR - Full name (§section, PDF p.N)`)
   - memory map table: heading `... memory map`, columns Offset / Register / Width / Access / Reset
   - field lines: `- **[31:24] PRESDIV** - Title. Description` followed by enum lines `` `0b` meaning ``
   - single 32-bit-field registers in Ethernet (MMC counters, hash tables, addresses) are one-line bullets: `- **ABBR** @`offset` (§, p.) Name - [31:0] FIELD: ...`
3. Use `registers.json` for code generation; use the `.md` for semantics (write-protection conditions such as "write only in Freeze mode", reset behaviour, side effects of read/write).
4. Always honour notes of the form "can be written only in Freeze mode", "write 1 to clear", "read clears flag" - they are kept in the field descriptions.

## 3. Quick facts (generic; for S32K344 172 HDQFP see file 05 first) (all taken from the extracted text; verify in the PDF before relying on them for a specific part number)

**FlexCAN** - up to 12 instances, base addresses: CAN_0 `4030_4000h`, CAN_1 `4030_8000h`, CAN_2 `4030_C000h`, CAN_3 `4031_0000h`, CAN_4 `4031_4000h`, CAN_5 `4031_8000h`, CAN_6 `4031_C000h`, CAN_7 `4032_0000h`, CAN_8 `4057_0000h`, CAN_9 `4057_4000h`, CAN_10 `4057_8000h`, CAN_11 `4057_C000h`. Message-buffer RAM starts at offset `0x80`. Generic init: Freeze mode -> MCR -> CTRL1/CBT/FDCBT -> init all MB RAM (and ECC) -> RXIMR -> IMASK -> clear `MCR[HALT]` (§73.5.1). CAN-FD needs `MCR[FDEN]`; the Legacy RX FIFO (`MCR[RFEN]`) cannot be combined with FD (use Enhanced RX FIFO `ERFCR[ERFEN]`).

**LIN / LPUART** - 16 instances: LPUART_0 `4032_8000h`, _1 `4032_C000h`, _2 `4033_0000h`, _3 `4033_4000h`, _4 `4033_8000h`, _5 `4033_C000h`, _6 `4034_0000h`, _7 `4034_4000h`, _8 `4048_C000h`, _9 `4049_0000h`, _10 `4049_4000h`, _11 `4049_8000h`, _12 `4049_C000h`, _13 `404A_0000h`, _14 `404A_4000h`, _15 `404A_8000h` (instance count depends on the device; see Table 686). LIN-relevant fields: `BAUD[SBR,OSR,M10,LBKDIE]`, `STAT[LBKDE,BRK13,LBKDIF,LBKFE]`, `CTRL[SBK,TE,RE]`, `DATA[LINBRK]`. "LIN master and slave operation" is listed for all columns of Table 687; the footnote "only LPUART_0/1" belongs to MODBUS/PROFIBUS only (checked on PDF p.4606). FIFO depth depends on the device group (Table 687): 4 words everywhere on the S32K344/324/314/312 group; 16 words on instances 0-1 (4 words on the others) for the other groups.

**EMAC vs GMAC** (Tables 549 and 618): EMAC (`4048_0000h`, one instance, MII/RMII only, 8 KB Rx/Tx FIFO) is present on S32K322/342/341/314/324/344. GMAC (MII/RMII/RGMII, 1 Gbit, 16 KB FIFOs) is present on S32K358/356/348/338/328 (one instance, called `GMAC` in Table 618) and S32K388/389 (two instances). The memory map lists GMAC_0 `4048_4000h` and GMAC_1 `4048_8000h`; the single instance is assumed to be the first one - confirm in the PDF. Register space accessed beyond 8 KB generates a transfer error. The "DMA" in these chapters is the MAC's internal DMA, not the device eDMA.

Suggested reading order for an Ethernet driver: PHY interface (§75.5 / §76.5) -> descriptors (§75.15 / §76.15) -> programming (§75.16.1-.8 / §76.16.1-.8: DMA init, MTL init, MAC init, start/stop) -> MAC_Configuration, MAC_Packet_Filter, MAC_MDIO_Address/Data, MTL_*, DMA_CH0_* registers -> interrupts (§75.3.5 / §76.3.5).

## 4. Extraction caveats

- **Figures/diagrams are not extracted** (block diagrams, timing diagrams, descriptor pictures). Where a figure's labels leaked into text they may look scrambled; for descriptors use the per-bit tables (`TDESx/RDESx ... Read/Write-back format`), which are complete.
- Tables are kept as fixed-width text in ```text blocks. **Multi-column chip-variant tables** (e.g. "which device has which instance/FIFO size") lose their merged header cells; the device groups are listed in the header rows, but verify against the PDF page given in the heading when it matters.
- Register field tables were parsed programmatically and then validated: for every register the field bit ranges (including reserved) cover the full register width without overlap, and every register offset matches the memory-map table. Reserved fields are omitted from the field lists.
- Pin mux, interrupt numbers, PHY-mode select and clocks for **S32K344 172 HDQFP** are in file 05. Still not extracted: MC_CGM / MC_ME register programming (clock source selection, peripheral clock gating registers), DMAMUX request numbers, and pin data for other packages/devices (the PDF embeds IOMUX sheets for every device).
- Sections stated as "Synopsys Proprietary. Used with permission" and the NXP text remain under their original copyright; use this pack for internal development only.
