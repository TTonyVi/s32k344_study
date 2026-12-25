# S32K344 (172 HDQFP) - Pin mux, interrupts, clocks and PHY-mode for CAN / LIN(LPUART) / Ethernet(EMAC)

> Companion of `01_CAN_FlexCAN.md`, `02_LIN_LPUART.md`, `03_ETH_EMAC.md`. Source: S32K3xx Reference Manual Rev. 11 (2025-07-11) **plus the spreadsheets embedded in the PDF**: `S32K344_S32K324_S32K314_IOMUX.xlsx` (sheets "IO Signal Table", "Input Muxing", "S32K34x_Ethernet Use cases") and `S32K3xx_interrupt_map.xlsx`. Pin numbers are the **172 HDQFP** column. Only pins that exist on the 172-pin package are listed.

## 0. Device facts for S32K344

- FlexCAN: **CAN0-CAN5** (6 instances). LPUART: **LPUART0-LPUART15** (all 16 appear in the S32K344 IOMUX/interrupt sheets). Ethernet: **EMAC** (10/100, MII/RMII), 1 instance, base `4048_0000h`. S32K344 has no GMAC.
- Base addresses: CAN0 `4030_4000h`, CAN1 `4030_8000h`, CAN2 `4030_C000h`, CAN3 `4031_0000h`, CAN4 `4031_4000h`, CAN5 `4031_8000h`; LPUART0 `4032_8000h` ... LPUART7 `4034_4000h` (step 0x4000), LPUART8-15 `4048_C000h`...`404A_8000h` (see README); EMAC `4048_0000h`; SIUL2 `4029_0000h`; DCM_GPR `402A_C000h`; MC_CGM `402D_8000h`; MC_ME `402D_C000h`.
- IMCR numbering: the IOMUX sheet names inputs `SIUL_IMCR<n+512>`; the SIUL2 register is **IMCR<n>** at `SIUL2 + 0xA40 + 4n` (RM §10.1.2). MSCR<n> is at `SIUL2 + 0x240 + 4n`. Addresses in the tables below are already computed with these formulas.
- To route a signal: (1) pick the pad row below, (2) write `SIUL2.MSCR[n]`: `SSS` = the code in the table, `OBE=1` for outputs, `IBE=1` for inputs/bidirectional, (3) for **input** functions (RX, EMAC RXD...), also write `SIUL2.IMCR[m]` with the listed SSS so the peripheral input listens to that pad (the RM notes unused input functions should be left at "disabled low/high"). MSCR/IMCR numbering and register layout: §4.4.3, §10.1.2, §10.6.20-21 reproduced in section 5.

Note: in all tables below, pure input functions (RX, CTS, RXD...) are listed only in the "Inputs" tables (IMCR); the "Outputs" tables list pads you drive (Dir `O`) or bidirectional (`I/O`) and need `MSCR[SSS]` set to the code shown. For an input pad also set `MSCR[IBE]=1`.

## 1. CAN (FlexCAN) pin mux

### 1.1 Outputs (TX) - set MSCR[SSS], OBE=1

| Function | Port | Pin (172) | MSCR n | MSCR address | SSS (MSCR[SSS]) | Dir |
|---|---|---|---|---|---|---|
| CAN0_TX | PTA27 | 28 | MSCR27 | 0x402902AC | 0000_0101 | O |
| CAN0_TX | PTC3 | 49 | MSCR67 | 0x4029034C | 0000_0011 | O |
| CAN0_TX | PTB1 | 94 | MSCR33 | 0x402902C4 | 0000_0101 | O |
| CAN0_TX | PTA7 | 100 | MSCR7 | 0x4029025C | 0000_0100 | O |
| CAN1_TX | PTB22 | 67 | MSCR54 | 0x40290318 | 0000_0001 | O |
| CAN1_TX | PTC8 | 98 | MSCR72 | 0x40290360 | 0000_0011 | O |
| CAN1_TX | PTA11 | 160 | MSCR11 | 0x4029026C | 0000_0001 | O |
| CAN2_TX | PTC17 | 65 | MSCR81 | 0x40290384 | 0000_0011 | O |
| CAN2_TX | PTC15 | 68 | MSCR79 | 0x4029037C | 0000_0001 | O |
| CAN2_TX | PTC7 | 140 | MSCR71 | 0x4029035C | 0000_0111 | O |
| CAN2_TX | PTE24 | 157 | MSCR152 | 0x402904A0 | 0000_0011 | O |
| CAN3_TX | PTE9 | 36 | MSCR137 | 0x40290464 | 0000_0100 | O |
| CAN3_TX | PTC0 | 62 | MSCR64 | 0x40290340 | 0000_0001 | O |
| CAN3_TX | PTC28 | 96 | MSCR92 | 0x402903B0 | 0000_0001 | O |
| CAN4_TX | PTE3 | 27 | MSCR131 | 0x4029044C | 0000_0001 | O |
| CAN4_TX | PTB3 | 74 | MSCR35 | 0x402902CC | 0000_0101 | O |
| CAN4_TX | PTC30 | 101 | MSCR94 | 0x402903B8 | 0000_0001 | O |
| CAN5_TX | PTE12 | 29 | MSCR140 | 0x40290470 | 0000_0010 | O |
| CAN5_TX | PTC10 | 92 | MSCR74 | 0x40290368 | 0000_0011 | O |
| CAN5_TX | PTC27 | 93 | MSCR91 | 0x402903AC | 0000_0001 | O |

### 1.2 Inputs (RX) - MSCR[IBE]=1 on the pad AND IMCR[SSS] selects the pad as source

| Function | IMCR n | IMCR address | SSS (IMCR[SSS]) | Source pad | Pin (172) |
|---|---|---|---|---|---|
| CAN0_RX | IMCR0 | 0x40290A40 | 0000_0100 | PTA28 | 30 |
| CAN0_RX | IMCR0 | 0x40290A40 | 0000_0001 | PTC2 | 50 |
| CAN0_RX | IMCR0 | 0x40290A40 | 0000_0011 | PTB0 | 95 |
| CAN0_RX | IMCR0 | 0x40290A40 | 0000_0010 | PTA6 | 102 |
| CAN1_RX | IMCR1 | 0x40290A44 | 0000_0100 | PTB23 | 69 |
| CAN1_RX | IMCR1 | 0x40290A44 | 0000_0001 | PTC9 | 97 |
| CAN1_RX | IMCR1 | 0x40290A44 | 0000_0010 | PTA12 | 159 |
| CAN2_RX | IMCR2 | 0x40290A48 | 0000_0001 | PTC16 | 66 |
| CAN2_RX | IMCR2 | 0x40290A48 | 0000_0010 | PTC14 | 71 |
| CAN2_RX | IMCR2 | 0x40290A48 | 0000_0110 | PTC6 | 141 |
| CAN2_RX | IMCR2 | 0x40290A48 | 0000_0011 | PTE25 | 158 |
| CAN3_RX | IMCR3 | 0x40290A4C | 0000_0001 | PTD15 | 35 |
| CAN3_RX | IMCR3 | 0x40290A4C | 0000_0010 | PTC1 | 61 |
| CAN3_RX | IMCR3 | 0x40290A4C | 0000_0011 | PTC29 | 99 |
| CAN4_RX | IMCR4 | 0x40290A50 | 0000_0001 | PTE14 | 26 |
| CAN4_RX | IMCR4 | 0x40290A50 | 0000_0010 | PTB2 | 79 |
| CAN4_RX | IMCR4 | 0x40290A50 | 0000_0011 | PTC31 | 103 |
| CAN5_RX | IMCR5 | 0x40290A54 | 0000_0001 | PTD17 | 31 |
| CAN5_RX | IMCR5 | 0x40290A54 | 0000_0010 | PTC11 | 90 |
| CAN5_RX | IMCR5 | 0x40290A54 | 0000_0101 | PTC26 | 91 |

## 2. LIN / UART (LPUART) pin mux

LIN uses the LPUART TX/RX pads (external LIN transceiver, e.g. TJA1021 etc.). No dedicated LIN pins.

### 2.1 Outputs (TX, RTS) - MSCR[SSS], OBE=1

| Function | Port | Pin (172) | MSCR n | MSCR address | SSS (MSCR[SSS]) | Dir |
|---|---|---|---|---|---|---|
| LPUART0_RTS | PTC9 | 97 | MSCR73 | 0x40290364 | 0000_0011 | O |
| LPUART0_RTS | PTA1 | 135 | MSCR1 | 0x40290244 | 0000_0011 | O |
| LPUART0_TX | PTA27 | 28 | MSCR27 | 0x402902AC | 0000_0100 | O |
| LPUART0_TX | PTC3 | 49 | MSCR67 | 0x4029034C | 0000_0100 | O |
| LPUART0_TX | PTB1 | 94 | MSCR33 | 0x402902C4 | 0000_0010 | O |
| LPUART0_TX | PTA3 | 123 | MSCR3 | 0x4029024C | 0000_0110 | O |
| LPUART1_RTS | PTE16 | 4 | MSCR144 | 0x40290480 | 0000_0101 | O |
| LPUART1_RTS | PTA7 | 100 | MSCR7 | 0x4029025C | 0000_0101 | O |
| LPUART1_RTS | PTE6 | 146 | MSCR134 | 0x40290458 | 0000_0011 | O |
| LPUART1_TX | PTA18 | 1 | MSCR18 | 0x40290288 | 0000_0011 | O |
| LPUART1_TX | PTD14 | 40 | MSCR110 | 0x402903F8 | 0000_0011 | O |
| LPUART1_TX | PTB22 | 67 | MSCR54 | 0x40290318 | 0000_0101 | O |
| LPUART1_TX | PTC9 | 97 | MSCR73 | 0x40290364 | 0000_0010 | O |
| LPUART1_TX | PTC7 | 140 | MSCR71 | 0x4029035C | 0000_0010 | O |
| LPUART2_RTS | PTE3 | 27 | MSCR131 | 0x4029044C | 0000_0101 | O |
| LPUART2_RTS | PTD16 | 34 | MSCR112 | 0x40290400 | 0000_0110 | O |
| LPUART2_RTS | PTD12 | 54 | MSCR108 | 0x402903F0 | 0000_0011 | O |
| LPUART2_TX | PTE12 | 29 | MSCR140 | 0x40290470 | 0000_0011 | O |
| LPUART2_TX | PTA29 | 32 | MSCR29 | 0x402902B4 | 0000_0100 | O |
| LPUART2_TX | PTD7 | 51 | MSCR103 | 0x402903DC | 0000_0010 | O |
| LPUART2_TX | PTC15 | 68 | MSCR79 | 0x4029037C | 0000_0101 | O |
| LPUART2_TX | PTA9 | 171 | MSCR9 | 0x40290264 | 0000_0010 | O |
| LPUART3_TX | PTE16 | 4 | MSCR144 | 0x40290480 | 0000_0010 | O |
| LPUART3_TX | PTA7 | 100 | MSCR7 | 0x4029025C | 0000_0001 | O |
| LPUART3_TX | PTD2 | 121 | MSCR98 | 0x402903C8 | 0000_0110 | O |
| LPUART4_TX | PTE11 | 9 | MSCR139 | 0x4029046C | 0000_0001 | O |
| LPUART4_TX | PTA17 | 109 | MSCR17 | 0x40290284 | 0000_0100 | O |
| LPUART4_TX | PTB16 | 112 | MSCR48 | 0x40290300 | 0000_0100 | O |
| LPUART5_TX | PTD1 | 7 | MSCR97 | 0x402903C4 | 0000_0001 | O |
| LPUART5_TX | PTE14 | 26 | MSCR142 | 0x40290478 | 0000_0100 | O |
| LPUART5_TX | PTB27 | 75 | MSCR59 | 0x4029032C | 0000_0001 | O |
| LPUART6_TX | PTD9 | 63 | MSCR105 | 0x402903E4 | 0000_0100 | O |
| LPUART6_TX | PTB29 | 80 | MSCR61 | 0x40290334 | 0000_0001 | O |
| LPUART6_TX | PTA16 | 143 | MSCR16 | 0x40290280 | 0000_0101 | O |
| LPUART7_TX | PTC19 | 84 | MSCR83 | 0x4029038C | 0000_0001 | O |
| LPUART7_TX | PTB15 | 113 | MSCR47 | 0x402902FC | 0000_0110 | O |
| LPUART7_TX | PTE1 | 162 | MSCR129 | 0x40290444 | 0000_0110 | O |
| LPUART8_TX | PTD16 | 34 | MSCR112 | 0x40290400 | 0000_0111 | O |
| LPUART8_TX | PTB13 | 116 | MSCR45 | 0x402902F4 | 0000_0110 | O |
| LPUART9_TX | PTB3 | 74 | MSCR35 | 0x402902CC | 0000_0001 | O |
| LPUART9_TX | PTB10 | 129 | MSCR42 | 0x402902E8 | 0000_0101 | O |
| LPUART10_TX | PTC13 | 81 | MSCR77 | 0x40290374 | 0000_0001 | O |
| LPUART10_TX | PTE6 | 146 | MSCR134 | 0x40290458 | 0000_0101 | O |
| LPUART11_TX | PTC10 | 92 | MSCR74 | 0x40290368 | 0000_0010 | O |
| LPUART11_TX | PTA13 | 155 | MSCR13 | 0x40290274 | 0000_0111 | O |
| LPUART12_TX | PTE4 | 13 | MSCR132 | 0x40290450 | 0000_0101 | O |
| LPUART12_TX | PTC24 | 88 | MSCR88 | 0x402903A0 | 0000_0001 | O |
| LPUART13_TX | PTB18 | 42 | MSCR50 | 0x40290308 | 0000_0001 | O |
| LPUART13_TX | PTC26 | 91 | MSCR90 | 0x402903A8 | 0000_0001 | O |
| LPUART14_TX | PTB20 | 44 | MSCR52 | 0x40290310 | 0000_0001 | O |
| LPUART14_TX | PTD26 | 131 | MSCR122 | 0x40290428 | 0000_0001 | O |
| LPUART15_TX | PTB25 | 72 | MSCR57 | 0x40290324 | 0000_0001 | O |
| LPUART15_TX | PTD28 | 134 | MSCR124 | 0x40290430 | 0000_0001 | O |

### 2.2 Inputs (RX, CTS) - MSCR[IBE]=1 and IMCR[SSS]

| Function | IMCR n | IMCR address | SSS (IMCR[SSS]) | Source pad | Pin (172) |
|---|---|---|---|---|---|
| LPUART0_CTS | IMCR360 | 0x40290FE0 | 0000_0010 | PTC8 | 98 |
| LPUART0_CTS | IMCR360 | 0x40290FE0 | 0000_0001 | PTA0 | 137 |
| LPUART0_RX | IMCR187 | 0x40290D2C | 0000_0100 | PTA28 | 30 |
| LPUART0_RX | IMCR187 | 0x40290D2C | 0000_0011 | PTC2 | 50 |
| LPUART0_RX | IMCR187 | 0x40290D2C | 0000_0010 | PTB0 | 95 |
| LPUART0_RX | IMCR187 | 0x40290D2C | 0000_0001 | PTA2 | 124 |
| LPUART0_TX | IMCR363 | 0x40290FEC | 0000_0100 | PTA27 | 28 |
| LPUART0_TX | IMCR363 | 0x40290FEC | 0000_0011 | PTC3 | 49 |
| LPUART0_TX | IMCR363 | 0x40290FEC | 0000_0010 | PTB1 | 94 |
| LPUART0_TX | IMCR363 | 0x40290FEC | 0000_0001 | PTA3 | 123 |
| LPUART1_CTS | IMCR361 | 0x40290FE4 | 0000_0011 | PTE15 | 5 |
| LPUART1_CTS | IMCR361 | 0x40290FE4 | 0000_0010 | PTA6 | 102 |
| LPUART1_CTS | IMCR361 | 0x40290FE4 | 0000_0001 | PTE2 | 147 |
| LPUART1_RX | IMCR188 | 0x40290D30 | 0000_0101 | PTA19 | 2 |
| LPUART1_RX | IMCR188 | 0x40290D30 | 0000_0011 | PTD13 | 41 |
| LPUART1_RX | IMCR188 | 0x40290D30 | 0000_0100 | PTB23 | 69 |
| LPUART1_RX | IMCR188 | 0x40290D30 | 0000_0010 | PTC8 | 98 |
| LPUART1_RX | IMCR188 | 0x40290D30 | 0000_0001 | PTC6 | 141 |
| LPUART1_TX | IMCR364 | 0x40290FF0 | 0000_0100 | PTA18 | 1 |
| LPUART1_TX | IMCR364 | 0x40290FF0 | 0000_0011 | PTD14 | 40 |
| LPUART1_TX | IMCR364 | 0x40290FF0 | 0000_0101 | PTB22 | 67 |
| LPUART1_TX | IMCR364 | 0x40290FF0 | 0000_0010 | PTC9 | 97 |
| LPUART1_TX | IMCR364 | 0x40290FF0 | 0000_0001 | PTC7 | 140 |
| LPUART2_CTS | IMCR362 | 0x40290FE8 | 0000_0010 | PTD15 | 35 |
| LPUART2_CTS | IMCR362 | 0x40290FE8 | 0000_0011 | PTE9 | 36 |
| LPUART2_CTS | IMCR362 | 0x40290FE8 | 0000_0001 | PTD11 | 55 |
| LPUART2_RX | IMCR189 | 0x40290D34 | 0000_0010 | PTD17 | 31 |
| LPUART2_RX | IMCR189 | 0x40290D34 | 0000_0100 | PTA30 | 33 |
| LPUART2_RX | IMCR189 | 0x40290D34 | 0000_0001 | PTD6 | 52 |
| LPUART2_RX | IMCR189 | 0x40290D34 | 0000_0101 | PTC16 | 66 |
| LPUART2_RX | IMCR189 | 0x40290D34 | 0000_0011 | PTA8 | 172 |
| LPUART2_TX | IMCR365 | 0x40290FF4 | 0000_0100 | PTE12 | 29 |
| LPUART2_TX | IMCR365 | 0x40290FF4 | 0000_0101 | PTA29 | 32 |
| LPUART2_TX | IMCR365 | 0x40290FF4 | 0000_0011 | PTD7 | 51 |
| LPUART2_TX | IMCR365 | 0x40290FF4 | 0000_0010 | PTC15 | 68 |
| LPUART2_TX | IMCR365 | 0x40290FF4 | 0000_0001 | PTA9 | 171 |
| LPUART3_RX | IMCR190 | 0x40290D38 | 0000_0001 | PTE15 | 5 |
| LPUART3_RX | IMCR190 | 0x40290D38 | 0000_0010 | PTA6 | 102 |
| LPUART3_RX | IMCR190 | 0x40290D38 | 0000_0011 | PTD3 | 120 |
| LPUART3_TX | IMCR366 | 0x40290FF8 | 0000_0011 | PTE16 | 4 |
| LPUART3_TX | IMCR366 | 0x40290FF8 | 0000_0001 | PTA7 | 100 |
| LPUART3_TX | IMCR366 | 0x40290FF8 | 0000_0010 | PTD2 | 121 |
| LPUART4_RX | IMCR191 | 0x40290D3C | 0000_0010 | PTE10 | 10 |
| LPUART4_RX | IMCR191 | 0x40290D3C | 0000_0100 | PTE7 | 104 |
| LPUART4_RX | IMCR191 | 0x40290D3C | 0000_0011 | PTB17 | 110 |
| LPUART4_TX | IMCR367 | 0x40290FFC | 0000_0011 | PTE11 | 9 |
| LPUART4_TX | IMCR367 | 0x40290FFC | 0000_0001 | PTA17 | 109 |
| LPUART4_TX | IMCR367 | 0x40290FFC | 0000_0010 | PTB16 | 112 |
| LPUART5_RX | IMCR192 | 0x40290D40 | 0000_0010 | PTD0 | 8 |
| LPUART5_RX | IMCR192 | 0x40290D40 | 0000_0001 | PTE3 | 27 |
| LPUART5_RX | IMCR192 | 0x40290D40 | 0000_0100 | PTB28 | 76 |
| LPUART5_TX | IMCR368 | 0x40291000 | 0000_0001 | PTD1 | 7 |
| LPUART5_TX | IMCR368 | 0x40291000 | 0000_0010 | PTE14 | 26 |
| LPUART5_TX | IMCR368 | 0x40291000 | 0000_0011 | PTB27 | 75 |
| LPUART6_RX | IMCR193 | 0x40290D44 | 0000_0001 | PTD8 | 64 |
| LPUART6_RX | IMCR193 | 0x40290D44 | 0000_0100 | PTC18 | 82 |
| LPUART6_RX | IMCR193 | 0x40290D44 | 0000_0010 | PTA15 | 145 |
| LPUART6_TX | IMCR369 | 0x40291004 | 0000_0010 | PTD9 | 63 |
| LPUART6_TX | IMCR369 | 0x40291004 | 0000_0011 | PTB29 | 80 |
| LPUART6_TX | IMCR369 | 0x40291004 | 0000_0001 | PTA16 | 143 |
| LPUART7_RX | IMCR194 | 0x40290D48 | 0000_0100 | PTC20 | 85 |
| LPUART7_RX | IMCR194 | 0x40290D48 | 0000_0001 | PTB14 | 114 |
| LPUART7_RX | IMCR194 | 0x40290D48 | 0000_0010 | PTE0 | 163 |
| LPUART7_TX | IMCR370 | 0x40291008 | 0000_0010 | PTC19 | 84 |
| LPUART7_TX | IMCR370 | 0x40291008 | 0000_0001 | PTB15 | 113 |
| LPUART7_TX | IMCR370 | 0x40291008 | 0000_0011 | PTE1 | 162 |
| LPUART8_RX | IMCR195 | 0x40290D4C | 0000_0010 | PTD15 | 35 |
| LPUART8_RX | IMCR195 | 0x40290D4C | 0000_0001 | PTB12 | 117 |
| LPUART8_TX | IMCR371 | 0x4029100C | 0000_0010 | PTD16 | 34 |
| LPUART8_TX | IMCR371 | 0x4029100C | 0000_0001 | PTB13 | 116 |
| LPUART9_RX | IMCR196 | 0x40290D50 | 0000_0010 | PTB2 | 79 |
| LPUART9_RX | IMCR196 | 0x40290D50 | 0000_0001 | PTB9 | 130 |
| LPUART9_TX | IMCR372 | 0x40291010 | 0000_0001 | PTB3 | 74 |
| LPUART9_TX | IMCR372 | 0x40291010 | 0000_0010 | PTB10 | 129 |
| LPUART10_RX | IMCR197 | 0x40290D54 | 0000_0010 | PTC12 | 83 |
| LPUART10_RX | IMCR197 | 0x40290D54 | 0000_0001 | PTE2 | 147 |
| LPUART10_TX | IMCR373 | 0x40291014 | 0000_0001 | PTC13 | 81 |
| LPUART10_TX | IMCR373 | 0x40291014 | 0000_0010 | PTE6 | 146 |
| LPUART11_RX | IMCR198 | 0x40290D58 | 0000_0001 | PTC11 | 90 |
| LPUART11_RX | IMCR198 | 0x40290D58 | 0000_0010 | PTA12 | 159 |
| LPUART11_TX | IMCR374 | 0x40291018 | 0000_0010 | PTC10 | 92 |
| LPUART11_TX | IMCR374 | 0x40291018 | 0000_0001 | PTA13 | 155 |
| LPUART12_RX | IMCR199 | 0x40290D5C | 0000_0001 | PTE5 | 12 |
| LPUART12_RX | IMCR199 | 0x40290D5C | 0000_0010 | PTC25 | 89 |
| LPUART12_TX | IMCR375 | 0x4029101C | 0000_0010 | PTE4 | 13 |
| LPUART12_TX | IMCR375 | 0x4029101C | 0000_0001 | PTC24 | 88 |
| LPUART13_RX | IMCR200 | 0x40290D60 | 0000_0001 | PTB19 | 43 |
| LPUART13_RX | IMCR200 | 0x40290D60 | 0000_0010 | PTC27 | 93 |
| LPUART13_TX | IMCR376 | 0x40291020 | 0000_0001 | PTB18 | 42 |
| LPUART13_TX | IMCR376 | 0x40291020 | 0000_0010 | PTC26 | 91 |
| LPUART14_RX | IMCR201 | 0x40290D64 | 0000_0001 | PTB21 | 45 |
| LPUART14_RX | IMCR201 | 0x40290D64 | 0000_0010 | PTD27 | 132 |
| LPUART14_TX | IMCR377 | 0x40291024 | 0000_0001 | PTB20 | 44 |
| LPUART14_TX | IMCR377 | 0x40291024 | 0000_0010 | PTD26 | 131 |
| LPUART15_RX | IMCR202 | 0x40290D68 | 0000_0001 | PTB26 | 73 |
| LPUART15_RX | IMCR202 | 0x40290D68 | 0000_0010 | PTD29 | 136 |
| LPUART15_TX | IMCR378 | 0x40291028 | 0000_0001 | PTB25 | 72 |
| LPUART15_TX | IMCR378 | 0x40291028 | 0000_0010 | PTD28 | 134 |

## 3. Ethernet (EMAC) pin mux

### 3.1 Outputs / bidirectional (TXD, TX_EN, MDC, MDIO, TX_CLK in RMII-out modes, PPS)

| Function | Port | Pin (172) | MSCR n | MSCR address | SSS (MSCR[SSS]) | Dir |
|---|---|---|---|---|---|---|
| EMAC_MII_RMII_MDC | PTD17 | 31 | MSCR113 | 0x40290404 | 0000_0011 | O |
| EMAC_MII_RMII_MDC | PTE8 | 46 | MSCR136 | 0x40290460 | 0000_0101 | O |
| EMAC_MII_RMII_MDC | PTB5 | 47 | MSCR37 | 0x402902D4 | 0000_0111 | O |
| EMAC_MII_RMII_MDIO | PTD16 | 34 | MSCR112 | 0x40290400 | 0000_0011 | O |
| EMAC_MII_RMII_MDIO | PTB4 | 48 | MSCR36 | 0x402902D0 | 0000_0101 | O |
| EMAC_MII_RMII_TXD[0] | PTB5 | 47 | MSCR37 | 0x402902D4 | 0000_0001 | O |
| EMAC_MII_RMII_TXD[0] | PTC2 | 50 | MSCR66 | 0x40290348 | 0000_0101 | O |
| EMAC_MII_RMII_TXD[0] | PTD7 | 51 | MSCR103 | 0x402903DC | 0000_0001 | O |
| EMAC_MII_RMII_TXD[1] | PTB4 | 48 | MSCR36 | 0x402902D0 | 0000_0001 | O |
| EMAC_MII_RMII_TXD[1] | PTC2 | 50 | MSCR66 | 0x40290348 | 0000_0001 | O |
| EMAC_MII_RMII_TXD[1] | PTD7 | 51 | MSCR103 | 0x402903DC | 0000_0101 | O |
| EMAC_MII_RMII_TX_EN | PTE9 | 36 | MSCR137 | 0x40290464 | 0000_0110 | O |
| EMAC_MII_RMII_TX_EN | PTD12 | 54 | MSCR108 | 0x402903F0 | 0000_0101 | O |
| EMAC_MII_RMII_TX_EN | PTD11 | 55 | MSCR107 | 0x402903EC | 0000_0011 | O |
| EMAC_MII_TXD2 | PTD6 | 52 | MSCR102 | 0x402903D8 | 0000_0101 | O |
| EMAC_MII_TXD2 | PTD5 | 53 | MSCR101 | 0x402903D4 | 0000_0001 | O |
| EMAC_MII_TXD2 | PTD11 | 55 | MSCR107 | 0x402903EC | 0000_0001 | O |
| EMAC_MII_TXD3 | PTD6 | 52 | MSCR102 | 0x402903D8 | 0000_0001 | O |
| EMAC_MII_TXD3 | PTD5 | 53 | MSCR101 | 0x402903D4 | 0000_0101 | O |
| EMAC_MII_TXD3 | PTD10 | 56 | MSCR106 | 0x402903E8 | 0000_0001 | O |
| EMAC_PPS0 | PTE3 | 27 | MSCR131 | 0x4029044C | 0000_0110 | O |
| EMAC_PPS0 | PTD14 | 40 | MSCR110 | 0x402903F8 | 0000_0101 | O |
| EMAC_PPS1 | PTE14 | 26 | MSCR142 | 0x40290478 | 0000_0111 | O |
| EMAC_PPS1 | PTA27 | 28 | MSCR27 | 0x402902AC | 0000_0011 | O |
| EMAC_PPS1 | PTD13 | 41 | MSCR109 | 0x402903F4 | 0000_0101 | O |
| EMAC_PPS2 | PTD17 | 31 | MSCR113 | 0x40290404 | 0000_0111 | O |
| EMAC_PPS2 | PTA29 | 32 | MSCR29 | 0x402902B4 | 0000_0011 | O |
| EMAC_PPS2 | PTD15 | 35 | MSCR111 | 0x402903FC | 0000_0101 | O |
| EMAC_PPS3 | PTE12 | 29 | MSCR140 | 0x40290470 | 0000_0101 | O |
| EMAC_PPS3 | PTE9 | 36 | MSCR137 | 0x40290464 | 0000_0101 | O |
| EMAC_PPS3 | PTB28 | 76 | MSCR60 | 0x40290330 | 0000_0111 | O |

### 3.2 Inputs (RXD, RX_DV, RX_ER, RX_CLK, TX_CLK, CRS, COL, MDIO in)

| Function | IMCR n | IMCR address | SSS (IMCR[SSS]) | Source pad | Pin (172) |
|---|---|---|---|---|---|
| EMAC_MII_COL | IMCR289 | 0x40290EC4 | 0000_0001 | PTB23 | 69 |
| EMAC_MII_COL | IMCR289 | 0x40290EC4 | 0000_0010 | PTC14 | 71 |
| EMAC_MII_CRS | IMCR290 | 0x40290EC8 | 0000_0001 | PTB22 | 67 |
| EMAC_MII_CRS | IMCR290 | 0x40290EC8 | 0000_0010 | PTC15 | 68 |
| EMAC_MII_RMII_MDIO | IMCR291 | 0x40290ECC | 0000_0010 | PTD16 | 34 |
| EMAC_MII_RMII_MDIO | IMCR291 | 0x40290ECC | 0000_0001 | PTB4 | 48 |
| EMAC_MII_RMII_RXD[0] | IMCR294 | 0x40290ED8 | 0000_0001 | PTC1 | 61 |
| EMAC_MII_RMII_RXD[0] | IMCR294 | 0x40290ED8 | 0000_0010 | PTC0 | 62 |
| EMAC_MII_RMII_RXD[0] | IMCR294 | 0x40290ED8 | 0000_0011 | PTD9 | 63 |
| EMAC_MII_RMII_RXD[1] | IMCR295 | 0x40290EDC | 0000_0010 | PTC1 | 61 |
| EMAC_MII_RMII_RXD[1] | IMCR295 | 0x40290EDC | 0000_0001 | PTC0 | 62 |
| EMAC_MII_RMII_RXD[1] | IMCR295 | 0x40290EDC | 0000_0011 | PTD8 | 64 |
| EMAC_MII_RMII_RX_DV | IMCR292 | 0x40290ED0 | 0000_0001 | PTC17 | 65 |
| EMAC_MII_RMII_RX_DV | IMCR292 | 0x40290ED0 | 0000_0010 | PTC15 | 68 |
| EMAC_MII_RMII_RX_ER | IMCR293 | 0x40290ED4 | 0000_0001 | PTC16 | 66 |
| EMAC_MII_RMII_RX_ER | IMCR293 | 0x40290ED4 | 0000_0010 | PTC14 | 71 |
| EMAC_MII_RMII_TX_CLK | IMCR296 | 0x40290EE0 | 0000_0010 | PTD6 | 52 |
| EMAC_MII_RMII_TX_CLK | IMCR296 | 0x40290EE0 | 0000_0011 | PTD12 | 54 |
| EMAC_MII_RMII_TX_CLK | IMCR296 | 0x40290EE0 | 0000_0001 | PTD11 | 55 |
| EMAC_MII_RMII_TX_CLK | IMCR296 | 0x40290EE0 | 0000_0100 | PTC0 | 62 |
| EMAC_MII_RXD2 | IMCR301 | 0x40290EF4 | 0000_0001 | PTD9 | 63 |
| EMAC_MII_RXD2 | IMCR301 | 0x40290EF4 | 0000_0010 | PTC15 | 68 |
| EMAC_MII_RXD3 | IMCR302 | 0x40290EF8 | 0000_0001 | PTD8 | 64 |
| EMAC_MII_RXD3 | IMCR302 | 0x40290EF8 | 0000_0010 | PTC14 | 71 |
| EMAC_MII_RX_CLK | IMCR300 | 0x40290EF0 | 0000_0010 | PTD5 | 53 |
| EMAC_MII_RX_CLK | IMCR300 | 0x40290EF0 | 0000_0001 | PTD10 | 56 |
| EMAC_MII_RX_CLK | IMCR300 | 0x40290EF0 | 0000_0011 | PTC1 | 61 |
| EMAC_PPS0 | IMCR144 | 0x40290C80 | 0000_0001 | PTE3 | 27 |
| EMAC_PPS0 | IMCR144 | 0x40290C80 | 0000_0010 | PTD14 | 40 |
| EMAC_PPS1 | IMCR145 | 0x40290C84 | 0000_0001 | PTE14 | 26 |
| EMAC_PPS1 | IMCR145 | 0x40290C84 | 0000_0011 | PTA27 | 28 |
| EMAC_PPS1 | IMCR145 | 0x40290C84 | 0000_0010 | PTD13 | 41 |
| EMAC_PPS2 | IMCR146 | 0x40290C88 | 0000_0001 | PTD17 | 31 |
| EMAC_PPS2 | IMCR146 | 0x40290C88 | 0000_0011 | PTA29 | 32 |
| EMAC_PPS2 | IMCR146 | 0x40290C88 | 0000_0010 | PTD15 | 35 |
| EMAC_PPS3 | IMCR147 | 0x40290C8C | 0000_0011 | PTE12 | 29 |
| EMAC_PPS3 | IMCR147 | 0x40290C8C | 0000_0001 | PTE9 | 36 |
| EMAC_PPS3 | IMCR147 | 0x40290C8C | 0000_0010 | PTB28 | 76 |

### 3.3 NXP reference pin sets ("S32K34x_Ethernet Use cases" sheet, 172 HDQFP)

Columns: port, pins (100HDQFP/172 HDQFP/257BGA), pad type, ENET signal, then the pad function used in each use case (RMII or MII with TJA1100 / Broadcom BCM89810 PHY, QSPI+MII, 200 Mbps MII companion die, loopback). The merged header cells are flattened here (first rows of the dump below), so match columns by position against the header rows. Raw rows:

```text
 |  |  |  |  |  | Ethernet Use Case |  |  |  |  | QUADSPI + ETHERNET USE CASE |  |  | 200Mbps use case |  | Loopback Use case
 |  |  |  |  |  | NXP TJA1100 RMII or MII |  |  | Broadcoam Phy BCM89810 RMII or MII |  | QSPI +MII  TJA1100 |  |  | Companion Die (200 mbps). MII onlye
PORT | 100HDQFP | 172 HDQFP | 257 BGA | PAD Type | K3 ENET SIGNAL | 100HDQFP | 172 HDQFP | 257 BGA | 172 HDQFP | 257 BGA | 100HDQFP | 172 HDQFP | 257 BGA | 172 HDQFP | 257 BGA
PTD17 | 20 | 31 | N3 | c40esf3_p_io_standard_mv | MII_RMII_MDC |  |  |  |  |  | MII_MDC | MII_MDC | MII_MDC | MII_MDC
PTD16 | 21 | 34 | P2 | c40esf3_p_io_standard_mv | MII_RMII_MDIO |  |  |  |  |  | MIII_MDIO | MII_MDIO | MII_MDIO | MIII_MDIO
PTE9 | 23 | 36 | R3 | c40esf3_p_io_standard_plus_mv | MII_RMII_TX_EN |  |  |  |  |  | TXEN | TXEN | TXEN
PTE8 | 26 | 46 | R4 | c40esf3_p_io_medium_mv | MII_RMII_MDC
PTB5 | 27 | 47 | U2 | c40esf3_p_io_standard_plus_mv | MII_RMII_MDC/TXD0 | MII_RMII_MDC | MII_RMII_MDC | MII_RMII_MDC | MII_RMII_MDC | MII_RMII_MDC | MII_TXD0 | MII_TXD0 | MII_TXD0
PTB4 | 28 | 48 | U3 | c40esf3_p_io_standard_plus_mv | MII_RMII_MDIO/TXD1 | MII_RMII_MDIO | MII_RMII_MDIO | MII_RMII_MDIO | MII_RMII_MDIO | MII_RMII_MDIO | MII_TXD1 | MII_TXD1 | MII_TXD1
PTC3 | 29 | 49 | T3 | c40esf3_p_io_medium_mv | QSPI_PCSFA |  |  |  |  |  | QSPI_PCSFA | QSPI_PCSFA | QSPI_PCSFA
PTC2 | 30 | 50 | T4 | c40esf3_p_io_fast_mv | MII_RMII_TXD[0]/MII_RMII_TXD[1] | MII_RMII_TXD[0] | MII_RMII_TXD[0] | MII_RMII_TXD[0] | MII_RMII_TXD[0] | MII_RMII_TXD[1] | QSPI_IOFA3 | QSPI_IOFA3 | QSPI_IOFA3 | MII_TXD[0] | MII_TXD[0] | MII_RMII_TXD[0]
PTD7 | 31 | 51 | U4 | c40esf3_p_io_fast_mv | MII_RMII_TXD[1]/MII_RMII_TXD[0] | MII_RMII_TXD[1] | MII_RMII_TXD[1] | MII_RMII_TXD[1] | MII_RMII_TXD[1] | MII_RMII_TXD[0] | QSPI_IOFA1 | QSPI_IOFA1 | QSPI_IOFA1 | MII_TXD[1] | MII_TXD[1] | MII_RMII_TXD[1]
PTD6 | 32 | 52 | T5 | c40esf3_p_io_medium_mv | MII_RMII_TX_CLK/MII_TXD2/MII_TXD3 | MII_TXD2 | MII_TXD2 | MII_TXD2 | MII_TXD2 | MII_TXD3 | MII_TXD2 | MII_TXD2 | MII_TXD3 | MII_TX_CLK | MII_TX_CLK | MII_TXD2
PTD5 | 33 | 53 | U5 | c40esf3_p_io_medium_mv | MII_RX_CLK/ MII_TXD3/MII_TXD2 | MII_TXD3 | MII_TXD3 | MII_TXD3 | MII_TXD3 | MII_TXD2 | MII_TXD3 | MII_TXD3 | MII_TXD2 | MIII_RX_CLK | MII_RX_CLK | MII_TXD3
PTD12 | 34 | 54 | R5 | c40esf3_p_io_fast_mv | MII_RMII_TX_EN/MII_RMII_TX_CLK | MII_RMII_TX_EN | MII_RMII_TX_EN | MII_RMII_TX_EN | MII_RMII_TX_EN | MII_RMII_TX_CLK | QSPI_IOFA2 | QSPI_IOFA2 | QSPI_IOFA2 | MII_TX_EN | MII_TX_EN | MII_RMII_TX_EN
PTD11 | 35 | 55 | U6 | c40esf3_p_io_fast_mv | MII_RMII_TX_CLK/ MII_TXD2/TXEN | MII_RMII_TX_CLK | MII_RMII_TX_CLK | MII_RMII_TX_CLK | MII_RMII_TX_CLK | TXEN | QSPI_IOFA0 | QSPI_IOFA0 | QSPI_IOFA0 | MII_TXD2 | MII_TXD2 | MII_RMII_TX_CLK
PTD10 | 36 | 56 | T6 | c40esf3_p_io_fast_mv | MIII_RX_CLK/ MII_TXD3 | MII_RX_CLK | MII_RX_CLK | MII_RX_CLK | MII_RX_CLK | MII_RX_CLK | QSPI_SCKFA | QSPI_SCKFA | QSPI_SCKFA | MII_TXD3 | MII_TXD3 | MII_RX_CLK
PTC1 | 39 | 61 | T8 | c40esf3_p_io_standard_plus_mv | MII_RMII_RXD[0]/ MII_RMII_RXD[1]/RXCLK | MII_RMII_RXD[0] | MII_RMII_RXD[0] | MII_RMII_RXD[1] | MII_RMII_RXD[0] | MII_RMII_RXD[1] | MIII_RX_CLK | MIII_RX_CLK | MIII_RX_CLK | MIII_RXD[1] | MII_RXD[1] | MII_RMII_RXD[1]
PTC0 | 40 | 62 | U7 | c40esf3_p_io_standard_plus_mv | MII_RMII_RXD[1] / MII_RMII_RXD[0]/TXCLK | MII_RMII_RXD[1] | MII_RMII_RXD[1] | MII_RMII_RXD[0] | MII_RMII_RXD[1] | MII_RMII_RXD[0] | MII_TX_CLK | MII_TX_CLK | MII_TX_CLK | MII_RXD[0] | MII_RXD[0] | MII_RMII_RXD[0]
PTD9 | 41 | 63 | U8 | c40esf3_p_io_standard_plus_mv | MII_RXD2/ MII_RMII_RXD0 | MII_RXD2 | MII_RXD2 | MII_RXD2 | MII_RXD2 | MII_RXD2 | MII_RXD0 | MII_RXD0 | MII_RXD0 | MII_RXD2 | MII_RXD2 | MII_RXD2
PTD8 | 42 | 64 | R8 | c40esf3_p_io_standard_plus_mv | MII_RXD3/MII_RMII_RXD1 | MII_RXD3 | MII_RXD3 | MII_RXD3 | MII_RXD3 | MII_RXD3 | MII_RXD1 | MII_RXD1 | MII_RXD1 | MII_RXD3 | MII_RXD3 | MII_RXD3
PTC17 | 43 | 65 | R6 | c40esf3_p_io_standard_plus_mv | MII_RMII_RX_DV | MII_RMII_RX_DV | MII_RMII_RX_DV |  | MII_RMII_RX_DV |  | MII_RX_DV | MII_RX_DV | MII_RX_DV | MII_RX_DV |  | MII_RMII_RX_DV
PTC16 | 44 | 66 | P6 | c40esf3_p_io_medium_mv | MII_RMII_RX_ER | MII_RMII_RX_ER | MII_RMII_RX_ER |  | MII_RMII_RX_ER |  | MIII_RX_ER | MIII_RX_ER | MIII_RX_ER | MIII_RX_ER |  | MII_RMII_RX_ER
PTB22 | - | 67 | M6 | c40esf3_p_io_standard_plus_mv | MII_CRS
PTC15 | 45 | 68 | U9 | c40esf3_p_io_standard_plus_mv | MII_RMII_RX_DV/TMII_RXD2/MII_CRS |  |  | MII_RMII_RX_DV |  | MII_RMII_RX_DV | RXD2 | RXD2 | RXD2 |  | MII_RX_DV
PTC14 | 46 | 71 | T9 | c40esf3_p_io_standard_mv | MII_RMII_RX_ER/MII_RXD3/MII_COL |  |  | MII_RMII_RX_ER |  | MII_RMII_RX_ER | RXD3 | RXD3 | RXD3 |  | MII_RX_ER
PTB23 | - | 69 | M7 | c40esf3_p_io_standard_mv | MII_COL
```

## 4. Interrupt vectors (NVIC) - S32K344

From `S32K3xx_interrupt_map.xlsx`, rows flagged YES for S32K344. Vector = position in the vector table (address = vector x 4); IRQ = NVIC IRQ number (vector - 16). `Instance` labels are the spreadsheet's.

| Instance | Interrupt request | Vector | IRQ | Vector address |
|---|---|---|---|---|
| EMAC 0 | common interrupt | 121 | 105 | 0x0000_01E4 |
| EMAC 1 | tx interrupt 0 ; tx interrupt 1 | 122 | 106 | 0x0000_01E8 |
| EMAC 2 | rx interrupt 0 ; rx interrupt 1 | 123 | 107 | 0x0000_01EC |
| EMAC 3 | safety interrupt correctable ; safety interrupt un-correctable | 124 | 108 | 0x0000_01F0 |
| FlexCAN0_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 125 | 109 | 0x0000_01F4 |
| FlexCAN0_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 ; The number of messages stored in FIFO is greater than the FIFO watermarker ; At least one message stored in FIFO. ; An underflow occurs in the FIFO ; An overflow occurs in the FIFO | 126 | 110 | 0x0000_01F8 |
| FlexCAN0_2 | Message Buffer Interrupt line 32 ; Message Buffer Interrupt line 33 ; Message Buffer Interrupt line 34 ; Message Buffer Interrupt line 35 ; Message Buffer Interrupt line 36 ; Message Buffer Interrupt line 37 ; Message Buffer Interrupt line 38 ; Message Buffer Interrupt line 39 ; Message Buffer Interrupt line 40 ; Message Buffer Interrupt line 41 ; Message Buffer Interrupt line 42 ; Message Buffer Interrupt line 43 ; Message Buffer Interrupt line 44 ; Message Buffer Interrupt line 45 ; Message Buffer Interrupt line 46 ; Message Buffer Interrupt line 47 ; Message Buffer Interrupt line 48 ; Message Buffer Interrupt line 49 ; Message Buffer Interrupt line 50 ; Message Buffer Interrupt line 51 ; Message Buffer Interrupt line 52 ; Message Buffer Interrupt line 53 ; Message Buffer Interrupt line 54 ; Message Buffer Interrupt line 55 ; Message Buffer Interrupt line 56 ; Message Buffer Interrupt line 57 ; Message Buffer Interrupt line 58 ; Message Buffer Interrupt line 59 ; Message Buffer Interrupt line 60 ; Message Buffer Interrupt line 61 ; Message Buffer Interrupt line 62 ; Message Buffer Interrupt line 63 | 127 | 111 | 0x0000_01FC |
| FlexCAN0_3 | Message Buffer Interrupt line 64 ; Message Buffer Interrupt line 65 ; Message Buffer Interrupt line 66 ; Message Buffer Interrupt line 67 ; Message Buffer Interrupt line 68 ; Message Buffer Interrupt line 69 ; Message Buffer Interrupt line 70 ; Message Buffer Interrupt line 71 ; Message Buffer Interrupt line 72 ; Message Buffer Interrupt line 73 ; Message Buffer Interrupt line 74 ; Message Buffer Interrupt line 75 ; Message Buffer Interrupt line 76 ; Message Buffer Interrupt line 77 ; Message Buffer Interrupt line 78 ; Message Buffer Interrupt line 79 ; Message Buffer Interrupt line 80 ; Message Buffer Interrupt line 81 ; Message Buffer Interrupt line 82 ; Message Buffer Interrupt line 83 ; Message Buffer Interrupt line 84 ; Message Buffer Interrupt line 85 ; Message Buffer Interrupt line 86 ; Message Buffer Interrupt line 87 ; Message Buffer Interrupt line 88 ; Message Buffer Interrupt line 89 ; Message Buffer Interrupt line 90 ; Message Buffer Interrupt line 91 ; Message Buffer Interrupt line 92 ; Message Buffer Interrupt line 93 ; Message Buffer Interrupt line 94 ; Message Buffer Interrupt line 95 | 128 | 112 | 0x0000_0200 |
| FlexCAN1_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 129 | 113 | 0x0000_0204 |
| FlexCAN1_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 ; The number of messages stored in FIFO is greater than the FIFO watermarker ; At least one message stored in FIFO. ; An underflow occurs in the FIFO ; An overflow occurs in the FIFO | 130 | 114 | 0x0000_0208 |
| FlexCAN1_2 | Message Buffer Interrupt line 32 ; Message Buffer Interrupt line 33 ; Message Buffer Interrupt line 34 ; Message Buffer Interrupt line 35 ; Message Buffer Interrupt line 36 ; Message Buffer Interrupt line 37 ; Message Buffer Interrupt line 38 ; Message Buffer Interrupt line 39 ; Message Buffer Interrupt line 40 ; Message Buffer Interrupt line 41 ; Message Buffer Interrupt line 42 ; Message Buffer Interrupt line 43 ; Message Buffer Interrupt line 44 ; Message Buffer Interrupt line 45 ; Message Buffer Interrupt line 46 ; Message Buffer Interrupt line 47 ; Message Buffer Interrupt line 48 ; Message Buffer Interrupt line 49 ; Message Buffer Interrupt line 50 ; Message Buffer Interrupt line 51 ; Message Buffer Interrupt line 52 ; Message Buffer Interrupt line 53 ; Message Buffer Interrupt line 54 ; Message Buffer Interrupt line 55 ; Message Buffer Interrupt line 56 ; Message Buffer Interrupt line 57 ; Message Buffer Interrupt line 58 ; Message Buffer Interrupt line 59 ; Message Buffer Interrupt line 60 ; Message Buffer Interrupt line 61 ; Message Buffer Interrupt line 62 ; Message Buffer Interrupt line 63 | 131 | 115 | 0x0000_020C |
| FlexCAN2_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 132 | 116 | 0x0000_0210 |
| FlexCAN2_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 ; The number of messages stored in FIFO is greater than the FIFO watermarker ; At least one message stored in FIFO. ; An underflow occurs in the FIFO ; An overflow occurs in the FIFO | 133 | 117 | 0x0000_0214 |
| FlexCAN2_2 | Message Buffer Interrupt line 32 ; Message Buffer Interrupt line 33 ; Message Buffer Interrupt line 34 ; Message Buffer Interrupt line 35 ; Message Buffer Interrupt line 36 ; Message Buffer Interrupt line 37 ; Message Buffer Interrupt line 38 ; Message Buffer Interrupt line 39 ; Message Buffer Interrupt line 40 ; Message Buffer Interrupt line 41 ; Message Buffer Interrupt line 42 ; Message Buffer Interrupt line 43 ; Message Buffer Interrupt line 44 ; Message Buffer Interrupt line 45 ; Message Buffer Interrupt line 46 ; Message Buffer Interrupt line 47 ; Message Buffer Interrupt line 48 ; Message Buffer Interrupt line 49 ; Message Buffer Interrupt line 50 ; Message Buffer Interrupt line 51 ; Message Buffer Interrupt line 52 ; Message Buffer Interrupt line 53 ; Message Buffer Interrupt line 54 ; Message Buffer Interrupt line 55 ; Message Buffer Interrupt line 56 ; Message Buffer Interrupt line 57 ; Message Buffer Interrupt line 58 ; Message Buffer Interrupt line 59 ; Message Buffer Interrupt line 60 ; Message Buffer Interrupt line 61 ; Message Buffer Interrupt line 62 ; Message Buffer Interrupt line 63 | 134 | 118 | 0x0000_0218 |
| FlexCAN3_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 135 | 119 | 0x0000_021C |
| FlexCAN3_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 | 136 | 120 | 0x0000_0220 |
| FlexCAN4_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 137 | 121 | 0x0000_0224 |
| FlexCAN4_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 | 138 | 122 | 0x0000_0228 |
| FlexCAN5_0 | Interrupt indicating that the CAN bus went to Bus Off state. ; Interrupt indicating that the FlexCAN has completed the Bus Off count process (it has counted 11 recessive bits 128 times) and is ready for bus off recover ; Interrupt indicating that errors were detected on the CAN bus ; Interrupt indicating that errors were detected on the CAN bus for FD messages in the Fast Bit Rate region. ; Interrupt indicating Transmit Error Counter transition from < 96 to >= 96. ; Interrupt indicating Receive Error Counter transition from < 96 to >= 96. ; Interrupt asserted due to correctable error detected in memory read access ; Interrupt asserted due to non-correctable error detected in memory read access by host (cpu) ; Interrupt asserted due to non-correctable error detected in memory read access by FlexCAN | 139 | 123 | 0x0000_022C |
| FlexCAN5_1 | Message Buffer Interrupt line 0 ; Message Buffer Interrupt line 1 ; Message Buffer Interrupt line 2 ; Message Buffer Interrupt line 3 ; Message Buffer Interrupt line 4 ; Message Buffer Interrupt line 5 ; Message Buffer Interrupt line 6 ; Message Buffer Interrupt line 7 ; Message Buffer Interrupt line 8 ; Message Buffer Interrupt line 9 ; Message Buffer Interrupt line 10 ; Message Buffer Interrupt line 11 ; Message Buffer Interrupt line 12 ; Message Buffer Interrupt line 13 ; Message Buffer Interrupt line 14 ; Message Buffer Interrupt line 15 ; Message Buffer Interrupt line 16 ; Message Buffer Interrupt line 17 ; Message Buffer Interrupt line 18 ; Message Buffer Interrupt line 19 ; Message Buffer Interrupt line 20 ; Message Buffer Interrupt line 21 ; Message Buffer Interrupt line 22 ; Message Buffer Interrupt line 23 ; Message Buffer Interrupt line 24 ; Message Buffer Interrupt line 25 ; Message Buffer Interrupt line 26 ; Message Buffer Interrupt line 27 ; Message Buffer Interrupt line 28 ; Message Buffer Interrupt line 29 ; Message Buffer Interrupt line 30 ; Message Buffer Interrupt line 31 | 140 | 124 | 0x0000_0230 |
| LPUART0 | Transmit Interrupt ; Receive Interrupt | 157 | 141 | 0x0000_0274 |
| LPUART 1 | Transmit Interrupt ; Receive Interrupt | 158 | 142 | 0x0000_0278 |
| LPUART 2 | Transmit Interrupt ; Receive Interrupt | 159 | 143 | 0x0000_027C |
| LPUART 3 | Transmit Interrupt ; Receive Interrupt | 160 | 144 | 0x0000_0280 |
| LPUART 4 | Transmit Interrupt ; Receive Interrupt | 161 | 145 | 0x0000_0284 |
| LPUART 5 | Transmit Interrupt ; Receive Interrupt | 162 | 146 | 0x0000_0288 |
| LPUART 6 | Transmit Interrupt ; Receive Interrupt | 163 | 147 | 0x0000_028C |
| LPUART 7 | Transmit Interrupt ; Receive Interrupt | 164 | 148 | 0x0000_0290 |
| LPUART 8 | Transmit Interrupt ; Receive Interrupt | 165 | 149 | 0x0000_0294 |
| LPUART 9 | Transmit Interrupt ; Receive Interrupt | 166 | 150 | 0x0000_0298 |
| LPUART 10 | Transmit Interrupt ; Receive Interrupt | 167 | 151 | 0x0000_029C |
| LPUART 11 | Transmit Interrupt ; Receive Interrupt | 168 | 152 | 0x0000_02A0 |
| LPUART 12 | Transmit Interrupt ; Receive Interrupt | 169 | 153 | 0x0000_02A4 |
| LPUART 13 | Transmit Interrupt ; Receive Interrupt | 170 | 154 | 0x0000_02A8 |
| LPUART 14 | Transmit Interrupt ; Receive Interrupt | 171 | 155 | 0x0000_02AC |
| LPUART 15 | Transmit Interrupt ; Receive Interrupt | 172 | 156 | 0x0000_02B0 |

## 5. Pad control registers and where they are described

#### 4.4.3 MSCR/IMCR description/explanation  <sub>(PDF p.45)</sub>

MSCR assignments The Implemented SIUL2 Multiplexed Single Configuration Register details is provided in the I/O Signal Description Table attached as excel. Example: If user wants to configure PTB0 as CAN0RX and PTB1 as CAN0TX, then the following configuration can be used in SIUL2 registers:

//.CAN0.RX.(PTB0): SIUL2.IMCR0.B.SSS.=.0b011;.//.Select.CAN0-RX SIUL2.MSCR32.B.IBE.=.1;....//.Enable.the.input.buffer

//.CAN0.TX.(PTB1): SIUL2.MSCR33.B.SSS.=.0b101;.//.Select.CAN0-TX SIUL2.MSCR33.B.OBE.=.1;.//.Enable.the.output.buffer

MSCR bit fields correspond to pin/pad basis, these are independent of muxing implemented on that specific pin/pad. As an example, pad PTA31 has SSS, SMC, DSE, PUS, PKE, INV, IBE and OBE are implemented with the reset value 0 and SRC is implemented with reset value 1.

In the 'IO Signal Table' tab of the IOMUX file attached, the MSCR register bits shows ‘0’, ‘1’, and ‘-’ for state of all bits associated with different ports. ‘0’ or ’1’ represents the reset state and ‘-’ represents the bit is not supported on the respective port.

NOTE The GPIOs 38 and 39 are used for direct connections and FXOSC.

### 10.1 Chip-specific SIUL2 information  <sub>(PDF p.303)</sub>

#### 10.1.1 Feature availability  <sub>(PDF p.303)</sub>

This chip:
- Supports input filter enable (MSCR5[IFE]) only for the reset pad (PTA5). For details, see the "Pad signal description" table in the "Signal Multiplexing" chapter.
- Does not implement the open-drain feature. LPI2C directly configures only the pads related to the I2C and LPUART functions in pseudo open-drain when these functions are muxed to the pads. See the LPI2C and LPUART chapters for more information.
- Reserves GPDO[25:24] and PGPDO1[7:6] because PTA24 and PTA25 are input-only pins.

NOTE
- EIRQ[0-15] can be used either for interrupt or DMA request. EIRQ[16-31] can only be used for interrupt request.

- When a pad is used with IBE=1, the PAD must be actively driven. Otherwise, IO states are not deterministic.

#### 10.1.2 Mapping of MSCR and IMCR instances  <sub>(PDF p.303)</sub>

- CR numbers 0-511 correspond to the MSCR instances.
- CR numbers 512-1023 correspond to the IMCR instances. IMCRs defined in the attached IOMUX file have an offset of 512 with respect to the IMCR number defined in SIUL2 memory map section.

NOTE IMCR register only supports 32 bit access, any other access might result in unexpected data. See IOMUX file attached to this document for the reset value and exact number of IMCR and MSCR register instances.

NOTE SIUL2 registers description in the "memory map" section is generic. The valid fields for MSCR0- MSCR323 must be checked from the IOMUX file attached to this document.

### SIUL2 registers (base `4029_0000h`)

#### MSCR0 - MSCR323 - Multiplexed Signal Configuration  <sub>(§10.6.20, PDF p.414)</sub>
- Offset table: MSCR0 | 240h ; MSCR1 | 244h ; MSCR2 | 248h ; MSCR3 | 24Ch ; MSCR4 | 250h ; MSCR5 | 254h ; MSCR6 | 258h ; Register | Offset ; MSCR7 | 25Ch ; MSCR8 | 260h ; MSCR9 | 264h ; MSCR10 | 268h ; MSCR11 | 26Ch ; MSCR12 | 270h ; MSCR13 | 274h ; MSCR14 | 278h ; MSCR15 | 27Ch ; MSCR16 | 280h ; MSCR17 | 284h ; MSCR18 | 288h ; MSCR19 | 28Ch ; MSCR20 | 290h ; MSCR21 | 294h ; MSCR22 | 298h ; MSCR23 | 29Ch ; MSCR24 | 2A0h ; MSCR25 | 2A4h ; MSCR26 | 2A8h ; MSCR27 | 2ACh ; MSCR28 | 2B0h ; MSCR29 | 2B4h ; MSCR30 | 2B8h ; MSCR31 | 2BCh ; MSCR32 | 2C0h ; MSCR33 | 2C4h ; MSCR34 | 2C8h ; MSCR35 | 2CCh ; MSCR36 | 2D0h ; MSCR37 | 2D4h ; MSCR40 | 2E0h ; Register | Offset ; MSCR41 | 2E4h ; MSCR42 | 2E8h ; MSCR43 | 2ECh ; MSCR44 | 2F0h ; MSCR45 | 2F4h ; MSCR46 | 2F8h ; MSCR47 | 2FCh ; MSCR48 | 300h ; MSCR49 | 304h ; MSCR50 | 308h ; MSCR51 | 30Ch ; MSCR52 | 310h ; MSCR53 | 314h ; MSCR54 | 318h ; MSCR55 | 31Ch ; MSCR56 | 320h ; MSCR57 | 324h ; MSCR58 | 328h ; MSCR59 | 32Ch ; MSCR60 | 330h ; MSCR61 | 334h ; MSCR62 | 338h ; MSCR63 | 33Ch ; MSCR64 | 340h ; MSCR65 | 344h ; MSCR66 | 348h ; MSCR67 | 34Ch ; MSCR68 | 350h ; MSCR69 | 354h ; MSCR70 | 358h ; MSCR71 | 35Ch ; MSCR72 | 360h ; Register | Offset ; MSCR73 | 364h ; MSCR74 | 368h ; MSCR75 | 36Ch ; MSCR76 | 370h ; MSCR77 | 374h ; MSCR78 | 378h ; MSCR79 | 37Ch ; MSCR80 | 380h ; MSCR81 | 384h ; MSCR82 | 388h ; MSCR83 | 38Ch ; MSCR84 | 390h ; MSCR85 | 394h ; MSCR86 | 398h ; MSCR87 | 39Ch ; MSCR88 | 3A0h ; MSCR89 | 3A4h ; MSCR90 | 3A8h ; MSCR91 | 3ACh ; MSCR92 | 3B0h ; MSCR93 | 3B4h ; MSCR94 | 3B8h ; MSCR95 | 3BCh ; MSCR96 | 3C0h ; MSCR97 | 3C4h ; MSCR98 | 3C8h ; MSCR99 | 3CCh ; MSCR100 | 3D0h ; MSCR101 | 3D4h ; MSCR102 | 3D8h ; MSCR103 | 3DCh ; MSCR104 | 3E0h ; Register | Offset ; MSCR105 | 3E4h ; MSCR106 | 3E8h ; MSCR107 | 3ECh ; MSCR108 | 3F0h ; MSCR109 | 3F4h ; MSCR110 | 3F8h ; MSCR111 | 3FCh ; MSCR112 | 400h ; MSCR113 | 404h ; MSCR114 | 408h ; MSCR115 | 40Ch ; MSCR116 | 410h ; MSCR117 | 414h ; MSCR118 | 418h ; MSCR119 | 41Ch ; MSCR120 | 420h ; MSCR121 | 424h ; MSCR122 | 428h ; MSCR123 | 42Ch ; MSCR124 | 430h ; MSCR125 | 434h ; MSCR126 | 438h ; MSCR127 | 43Ch ; MSCR128 | 440h ; MSCR129 | 444h ; MSCR130 | 448h ; MSCR131 | 44Ch ; MSCR132 | 450h ; MSCR133 | 454h ; MSCR134 | 458h ; MSCR135 | 45Ch ; MSCR136 | 460h ; Register | Offset ; MSCR137 | 464h ; MSCR138 | 468h ; MSCR139 | 46Ch ; MSCR140 | 470h ; MSCR142 | 478h ; MSCR143 | 47Ch ; MSCR144 | 480h ; MSCR145 | 484h ; MSCR146 | 488h ; MSCR147 | 48Ch ; MSCR148 | 490h ; MSCR149 | 494h ; MSCR150 | 498h ; MSCR151 | 49Ch ; MSCR152 | 4A0h ; MSCR153 | 4A4h ; MSCR154 | 4A8h ; MSCR155 | 4ACh ; MSCR156 | 4B0h ; MSCR157 | 4B4h ; MSCR158 | 4B8h ; MSCR159 | 4BCh ; MSCR160 | 4C0h ; MSCR161 | 4C4h ; MSCR162 | 4C8h ; MSCR163 | 4CCh ; MSCR164 | 4D0h ; MSCR165 | 4D4h ; MSCR166 | 4D8h ; MSCR167 | 4DCh ; MSCR168 | 4E0h ; MSCR169 | 4E4h ; Register | Offset ; MSCR170 | 4E8h ; MSCR171 | 4ECh ; MSCR172 | 4F0h ; MSCR173 | 4F4h ; MSCR174 | 4F8h ; MSCR175 | 4FCh ; MSCR176 | 500h ; MSCR177 | 504h ; MSCR178 | 508h ; MSCR179 | 50Ch ; MSCR180 | 510h ; MSCR181 | 514h ; MSCR182 | 518h ; MSCR183 | 51Ch ; MSCR184 | 520h ; MSCR185 | 524h ; MSCR186 | 528h ; MSCR187 | 52Ch ; MSCR188 | 530h ; MSCR189 | 534h ; MSCR190 | 538h ; MSCR191 | 53Ch ; MSCR192 | 540h ; MSCR193 | 544h ; MSCR194 | 548h ; MSCR195 | 54Ch ; MSCR196 | 550h ; MSCR197 | 554h ; MSCR198 | 558h ; MSCR199 | 55Ch ; MSCR200 | 560h ; MSCR201 | 564h ; Register | Offset ; MSCR202 | 568h ; MSCR203 | 56Ch ; MSCR204 | 570h ; MSCR205 | 574h ; MSCR206 | 578h ; MSCR207 | 57Ch ; MSCR208 | 580h ; MSCR209 | 584h ; MSCR210 | 588h ; MSCR211 | 58Ch ; MSCR212 | 590h ; MSCR213 | 594h ; MSCR214 | 598h ; MSCR215 | 59Ch ; MSCR216 | 5A0h ; MSCR217 | 5A4h ; MSCR218 | 5A8h ; MSCR219 | 5ACh ; MSCR220 | 5B0h ; MSCR221 | 5B4h ; MSCR222 | 5B8h ; MSCR223 | 5BCh ; MSCR224 | 5C0h ; MSCR225 | 5C4h ; MSCR226 | 5C8h ; MSCR227 | 5CCh ; MSCR228 | 5D0h ; MSCR229 | 5D4h ; MSCR230 | 5D8h ; MSCR231 | 5DCh ; MSCR232 | 5E0h ; MSCR233 | 5E4h ; Register | Offset ; MSCR234 | 5E8h ; MSCR235 | 5ECh ; MSCR236 | 5F0h ; MSCR237 | 5F4h ; MSCR238 | 5F8h ; MSCR239 | 5FCh ; MSCR240 | 600h ; MSCR241 | 604h ; MSCR242 | 608h ; MSCR243 | 60Ch ; MSCR244 | 610h ; MSCR245 | 614h ; MSCR246 | 618h ; MSCR247 | 61Ch ; MSCR248 | 620h ; MSCR249 | 624h ; MSCR250 | 628h ; MSCR251 | 62Ch ; MSCR252 | 630h ; MSCR253 | 634h ; MSCR254 | 638h ; MSCR255 | 63Ch ; MSCR256 | 640h ; MSCR257 | 644h ; MSCR258 | 648h ; MSCR259 | 64Ch ; MSCR260 | 650h ; MSCR261 | 654h ; MSCR262 | 658h ; MSCR263 | 65Ch ; MSCR264 | 660h ; MSCR265 | 664h ; Register | Offset ; MSCR266 | 668h ; MSCR267 | 66Ch ; MSCR268 | 670h ; MSCR269 | 674h ; MSCR270 | 678h ; MSCR271 | 67Ch ; MSCR272 | 680h ; MSCR273 | 684h ; MSCR274 | 688h ; MSCR275 | 68Ch ; MSCR276 | 690h ; MSCR277 | 694h ; MSCR278 | 698h ; MSCR279 | 69Ch ; MSCR280 | 6A0h ; MSCR281 | 6A4h ; MSCR282 | 6A8h ; MSCR283 | 6ACh ; MSCR284 | 6B0h ; MSCR285 | 6B4h ; MSCR286 | 6B8h ; MSCR287 | 6BCh ; MSCR288 | 6C0h ; MSCR289 | 6C4h ; MSCR290 | 6C8h ; MSCR291 | 6CCh ; MSCR292 | 6D0h ; MSCR293 | 6D4h ; MSCR294 | 6D8h ; MSCR295 | 6DCh ; MSCR296 | 6E0h ; MSCR297 | 6E4h ; Register | Offset ; MSCR298 | 6E8h ; MSCR299 | 6ECh ; MSCR300 | 6F0h ; MSCR301 | 6F4h ; MSCR302 | 6F8h ; MSCR303 | 6FCh ; MSCR304 | 700h ; MSCR305 | 704h ; MSCR306 | 708h ; MSCR307 | 70Ch ; MSCR308 | 710h ; MSCR309 | 714h ; MSCR310 | 718h ; MSCR311 | 71Ch ; MSCR312 | 720h ; MSCR313 | 724h ; MSCR314 | 728h ; MSCR315 | 72Ch ; MSCR316 | 730h ; MSCR317 | 734h ; MSCR318 | 738h ; MSCR319 | 73Ch ; MSCR320 | 740h ; MSCR321 | 744h ; MSCR322 | 748h ; MSCR323 | 74Ch

Selects the source signal connected to the register's associated destination, which is a chip output pin or a chip pin that can be configured as an output. It also specifies the electrical properties of the associated pin. This register supports only 32-bit accesses. Byte and half-word write accesses are not supported. For chip-pin MSCR assignments and pin types, see the IOMUX file attached to this document.

NOTE
- Configure these registers only during application initialization; you must not modify them during application runtime.

- Accessing a reserved MSCRn register generates a transfer error.

- These registers are a part of the SIUL memory map but the physical implementation of these registers is a part of the IOMUX RTL.

- SIUL2 interprets accesses to MSCRn at the module level.

```text
               Destination (module port)   Internal connections
  Input port
                                                                               Input buffer
                                                                                                Pin a
Module 0
                                                                               Input buffer
 Output port   Pin b
```

Module-port IMCR

Output Chip-pin MSCR buffer

Destination (chip pin) Output port

Module n

Output port

**Figure 26. MSCR and IMCR port and pin connection**

- **[21] OBE** - GPIO Output Buffer Enable. Applies only to digital pins. Otherwise this bit is reserved.
  - `0b` Output driver disabled
  - `1b` Output driver enabled
- **[19] IBE** - Input Buffer Enable. Used only when the associated destination is a chip pin. Enables the associated pin's input buffer.
  - `0b` Disabled
  - `1b` Enabled
- **[17] INV** - Invert. Inverts the signal selected by SSS before transmitting it to the associated destination (chip pin or module port).
  - `0b` Don't invert
  - `1b` Invert
- **[16] PKE** - Pad keeping enable. Pad keeping enable
  - `0b` Disabled
  - `1b` Enabled
- **[14] SRC** - Slew Rate Control
  - `0b` Fastest setting
  - `1b` Slowest setting
- **[13] PUE** - Pull Enable. Enables the pull function. Used only when the associated destination is a chip pin.
  - `0b` Disabled
  - `1b` Enabled
- **[11] PUS** - Pull Select. Determines whether the pull function is a pullup or pulldown when the pull function is enabled by the PUE field. Used only when the associated destination is a chip pin.
  - `0b` Pull down
  - `1b` Pull up
- **[8] DSE** - DSE. Drive strength enable
  - `0b` Disabled
  - `1b` Enabled
- **[6] IFE** - IFE. Input filter enable
NOTE: This field is supported for RESET pad only (PTA5).
  - `0b` Disabled
  - `1b` Enabled
- **[5] SMC** - Safe Mode Control. Used only when the associated destination is a chip pin. Specifies whether the chip disables the pin's output buffer when the chip enters Safe mode.
  - `0b` Disable (The output buffer returns to its previous state when the chip leaves Safe mode.)
  - `1b` Don't disable
- **[3] SSS_3** - Source Signal Select_3. Selects a function for the pad. Refer to "SSS" column of the 'IO Signal Table' tab of the IOMUX spreadsheet attachment.
- **[2] SSS_2** - Source Signal Select_2. Selects a function for the pad. Refer to "SSS" column of the 'IO Signal Table' tab of the IOMUX spreadsheet attachment.
- **[1] SSS_1** - Source Signal Select_1. Selects a function for the pad. Refer to "SSS" column of the 'IO Signal Table' tab of the IOMUX spreadsheet attachment.
- **[0] SSS_0** - Source Signal Select_0. Selects a function for the pad. Refer to "SSS" column of the 'IO Signal Table' tab of the IOMUX spreadsheet attachment.

#### IMCR0 - IMCR473 - Input Multiplexed Signal Configuration  <sub>(§10.6.21, PDF p.429)</sub>
- Offset table: IMCR0 | A40h ; IMCR1 | A44h ; IMCR2 | A48h ; IMCR3 | A4Ch ; IMCR4 | A50h ; IMCR5 | A54h ; IMCR16 | A80h ; IMCR17 | A84h ; IMCR18 | A88h ; IMCR19 | A8Ch ; IMCR20 | A90h ; IMCR21 | A94h ; IMCR22 | A98h ; IMCR23 | A9Ch ; IMCR24 | AA0h ; IMCR25 | AA4h ; IMCR26 | AA8h ; IMCR27 | AACh ; IMCR28 | AB0h ; IMCR29 | AB4h ; IMCR30 | AB8h ; IMCR31 | ABCh ; IMCR32 | AC0h ; IMCR33 | AC4h ; IMCR34 | AC8h ; IMCR35 | ACCh ; IMCR36 | AD0h ; IMCR37 | AD4h ; IMCR38 | AD8h ; IMCR39 | ADCh ; Register | Offset ; IMCR40 | AE0h ; IMCR41 | AE4h ; IMCR42 | AE8h ; IMCR43 | AECh ; IMCR44 | AF0h ; IMCR45 | AF4h ; IMCR46 | AF8h ; IMCR47 | AFCh ; IMCR48 | B00h ; IMCR49 | B04h ; IMCR50 | B08h ; IMCR51 | B0Ch ; IMCR52 | B10h ; IMCR53 | B14h ; IMCR54 | B18h ; IMCR55 | B1Ch ; IMCR56 | B20h ; IMCR57 | B24h ; IMCR58 | B28h ; IMCR59 | B2Ch ; IMCR60 | B30h ; IMCR61 | B34h ; IMCR62 | B38h ; IMCR63 | B3Ch ; IMCR64 | B40h ; IMCR65 | B44h ; IMCR66 | B48h ; IMCR67 | B4Ch ; IMCR68 | B50h ; IMCR69 | B54h ; IMCR70 | B58h ; IMCR71 | B5Ch ; Register | Offset ; IMCR80 | B80h ; IMCR81 | B84h ; IMCR82 | B88h ; IMCR83 | B8Ch ; IMCR84 | B90h ; IMCR85 | B94h ; IMCR86 | B98h ; IMCR87 | B9Ch ; IMCR88 | BA0h ; IMCR89 | BA4h ; IMCR90 | BA8h ; IMCR91 | BACh ; IMCR92 | BB0h ; IMCR93 | BB4h ; IMCR94 | BB8h ; IMCR95 | BBCh ; IMCR96 | BC0h ; IMCR97 | BC4h ; IMCR98 | BC8h ; IMCR99 | BCCh ; IMCR100 | BD0h ; IMCR101 | BD4h ; IMCR102 | BD8h ; IMCR103 | BDCh ; IMCR112 | C00h ; IMCR113 | C04h ; IMCR114 | C08h ; IMCR115 | C0Ch ; IMCR116 | C10h ; IMCR117 | C14h ; IMCR118 | C18h ; IMCR119 | C1Ch ; Register | Offset ; IMCR120 | C20h ; IMCR121 | C24h ; IMCR122 | C28h ; IMCR123 | C2Ch ; IMCR124 | C30h ; IMCR125 | C34h ; IMCR126 | C38h ; IMCR127 | C3Ch ; IMCR128 | C40h ; IMCR129 | C44h ; IMCR130 | C48h ; IMCR131 | C4Ch ; IMCR132 | C50h ; IMCR133 | C54h ; IMCR134 | C58h ; IMCR135 | C5Ch ; IMCR144 | C80h ; IMCR145 | C84h ; IMCR146 | C88h ; IMCR147 | C8Ch ; IMCR148 | C90h ; IMCR149 | C94h ; IMCR152 | CA0h ; IMCR153 | CA4h ; IMCR154 | CA8h ; IMCR155 | CACh ; IMCR156 | CB0h ; IMCR157 | CB4h ; IMCR158 | CB8h ; IMCR159 | CBCh ; IMCR160 | CC0h ; IMCR161 | CC4h ; Register | Offset ; IMCR162 | CC8h ; IMCR163 | CCCh ; IMCR164 | CD0h ; IMCR165 | CD4h ; IMCR166 | CD8h ; IMCR167 | CDCh ; IMCR168 | CE0h ; IMCR169 | CE4h ; IMCR170 | CE8h ; IMCR171 | CECh ; IMCR172 | CF0h ; IMCR173 | CF4h ; IMCR174 | CF8h ; IMCR175 | CFCh ; IMCR176 | D00h ; IMCR177 | D04h ; IMCR178 | D08h ; IMCR179 | D0Ch ; IMCR180 | D10h ; IMCR181 | D14h ; IMCR182 | D18h ; IMCR183 | D1Ch ; IMCR184 | D20h ; IMCR185 | D24h ; IMCR186 | D28h ; IMCR187 | D2Ch ; IMCR188 | D30h ; IMCR189 | D34h ; IMCR190 | D38h ; IMCR191 | D3Ch ; IMCR192 | D40h ; IMCR193 | D44h ; Register | Offset ; IMCR194 | D48h ; IMCR195 | D4Ch ; IMCR196 | D50h ; IMCR197 | D54h ; IMCR198 | D58h ; IMCR199 | D5Ch ; IMCR200 | D60h ; IMCR201 | D64h ; IMCR202 | D68h ; IMCR211 | D8Ch ; IMCR212 | D90h ; IMCR213 | D94h ; IMCR214 | D98h ; IMCR215 | D9Ch ; IMCR216 | DA0h ; IMCR217 | DA4h ; IMCR218 | DA8h ; IMCR219 | DACh ; IMCR220 | DB0h ; IMCR221 | DB4h ; IMCR222 | DB8h ; IMCR223 | DBCh ; IMCR224 | DC0h ; IMCR225 | DC4h ; IMCR226 | DC8h ; IMCR227 | DCCh ; IMCR228 | DD0h ; IMCR229 | DD4h ; IMCR230 | DD8h ; IMCR231 | DDCh ; IMCR232 | DE0h ; IMCR233 | DE4h ; Register | Offset ; IMCR234 | DE8h ; IMCR235 | DECh ; IMCR236 | DF0h ; IMCR237 | DF4h ; IMCR238 | DF8h ; IMCR239 | DFCh ; IMCR240 | E00h ; IMCR241 | E04h ; IMCR242 | E08h ; IMCR243 | E0Ch ; IMCR244 | E10h ; IMCR245 | E14h ; IMCR246 | E18h ; IMCR247 | E1Ch ; IMCR248 | E20h ; IMCR249 | E24h ; IMCR250 | E28h ; IMCR251 | E2Ch ; IMCR252 | E30h ; IMCR253 | E34h ; IMCR254 | E38h ; IMCR255 | E3Ch ; IMCR256 | E40h ; IMCR257 | E44h ; IMCR258 | E48h ; IMCR259 | E4Ch ; IMCR260 | E50h ; IMCR261 | E54h ; IMCR262 | E58h ; IMCR263 | E5Ch ; IMCR264 | E60h ; IMCR265 | E64h ; Register | Offset ; IMCR266 | E68h ; IMCR267 | E6Ch ; IMCR268 | E70h ; IMCR289 | EC4h ; IMCR290 | EC8h ; IMCR291 | ECCh ; IMCR292 | ED0h ; IMCR293 | ED4h ; IMCR294 | ED8h ; IMCR295 | EDCh ; IMCR296 | EE0h ; IMCR297 | EE4h ; IMCR298 | EE8h ; IMCR299 | EECh ; IMCR300 | EF0h ; IMCR301 | EF4h ; IMCR302 | EF8h ; IMCR303 | EFCh ; IMCR304 | F00h ; IMCR305 | F04h ; IMCR306 | F08h ; IMCR307 | F0Ch ; IMCR308 | F10h ; IMCR309 | F14h ; IMCR315 | F2Ch ; IMCR316 | F30h ; IMCR317 | F34h ; IMCR318 | F38h ; IMCR319 | F3Ch ; IMCR320 | F40h ; IMCR321 | F44h ; IMCR322 | F48h ; Register | Offset ; IMCR323 | F4Ch ; IMCR324 | F50h ; IMCR325 | F54h ; IMCR343 | F9Ch ; IMCR344 | FA0h ; IMCR345 | FA4h ; IMCR346 | FA8h ; IMCR347 | FACh ; IMCR348 | FB0h ; IMCR349 | FB4h ; IMCR350 | FB8h ; IMCR351 | FBCh ; IMCR352 | FC0h ; IMCR353 | FC4h ; IMCR354 | FC8h ; IMCR355 | FCCh ; IMCR356 | FD0h ; IMCR357 | FD4h ; IMCR358 | FD8h ; IMCR359 | FDCh ; IMCR360 | FE0h ; IMCR361 | FE4h ; IMCR362 | FE8h ; IMCR363 | FECh ; IMCR364 | FF0h ; IMCR365 | FF4h ; IMCR366 | FF8h ; IMCR367 | FFCh ; IMCR368 | 1000h ; IMCR369 | 1004h ; IMCR370 | 1008h ; IMCR373 | 1014h ; Register | Offset ; IMCR374 | 1018h ; IMCR375 | 101Ch ; IMCR376 | 1020h ; IMCR377 | 1024h ; IMCR378 | 1028h ; IMCR389 | 1054h ; IMCR398 | 1078h ; IMCR399 | 107Ch ; IMCR409 | 10A4h ; IMCR410 | 10A8h ; IMCR411 | 10ACh ; IMCR412 | 10B0h ; IMCR413 | 10B4h ; IMCR414 | 10B8h ; IMCR415 | 10BCh ; IMCR416 | 10C0h ; IMCR417 | 10C4h ; IMCR418 | 10C8h ; IMCR440 | 1120h ; IMCR448 | 1140h ; IMCR449 | 1144h ; IMCR450 | 1148h ; IMCR451 | 114Ch ; IMCR452 | 1150h ; IMCR453 | 1154h ; IMCR454 | 1158h ; IMCR455 | 115Ch ; IMCR456 | 1160h ; IMCR457 | 1164h ; IMCR458 | 1168h ; IMCR459 | 116Ch ; IMCR460 | 1170h ; Register | Offset ; IMCR461 | 1174h ; IMCR462 | 1178h ; IMCR463 | 117Ch ; IMCR464 | 1180h ; IMCR465 | 1184h ; IMCR466 | 1188h ; IMCR467 | 118Ch ; IMCR468 | 1190h ; IMCR469 | 1194h ; IMCR470 | 1198h ; IMCR471 | 119Ch ; IMCR472 | 11A0h ; IMCR473 | 11A4h

Selects the source signal connected to the register's associated destination, which is an internal module port that is an input port or can be configured as an input. This register supports only 32-bit accesses. Byte and half-word write accesses are not supported. For IMCR assignments and field values, see the IOMUX file attached to this document.

NOTE
- Configure these registers only during application initialization; you must not modify them during application runtime.

- Accessing a reserved IMCRn register generates a transfer error.

- These registers are a part of the SIUL memory map but the physical implementation of these registers is a part of the IOMUX RTL.

- SIUL2 interprets accesses to MSCRn at the module level.

```text
               Destination (module port)   Internal connections
  Input port
                                                                             Input buffer
                                                                                              Pin a
Module 0
                                                                             Input buffer
 Output port   Pin b
```

Module-port IMCR

Output Chip-pin MSCR buffer

Destination (chip pin) Output port

Module n

Output port

**Figure 27. MSCR and IMCR port and pin connection**

- **[3:0] SSS** - Source Signal Select. Selects which source signal is connected to the associated destination (chip pin).

## 6. PHY interface mode selection and CAN timestamp source (DCM_GPR, base `402A_C000h`)

`DCMRWF1[MAC_CONF_SEL]` (bits 7:6) selects the Ethernet interface mode (00b = MII, 01b = RGMII, 10b = RMII; 11b reserved). Other EMAC clock/loopback bits are in DCMRWF1 and DCMRWF3. Complete register definitions below (reserved fields omitted).

#### DCMRWF1 - Read Write GPR On Functional Reset 1  <sub>(§38.2.48, PDF p.1442)</sub>

Contains information related to:
- Voltage dividers, LFAST clocks, and supply voltage monitoring.
- I/O configurations. This field resets after functional reset 1.

- **[31] MAC_TX_RMII_CLK_LPBCK_EN** - MAC_TX_RMII_CLK Loopback Enable. Enables the MAC_TX_RMII_CLK loopback.
  - `0b` Disables
  - `1b` Enables
- **[27] VDD_1_5_VLT_DVDR_EN** - VDD1P5 Voltage Divider Enable. Enables the VDD1P5 2:1 divider for voltage measurement using the supply voltage that ADC monitors.
  - `0b` Disables
  - `1b` Enables
- **[26] VDD_HV_B_VLT_DVDR_EN** - VDD_HV_B Voltage Divider Enable. Enables the VDD_HV_B 2:1 divider for voltage measurement by using the supply voltage that ADC monitors.
  - `0b` Disables
  - `1b` Enables
- **[25] VDD_HV_A_VLT_DVDR_EN** - VDD_HV_A Voltage Divider Enable. Enables the VDD_HV_A 2:1 divider for voltage measurement by using supply voltage that ADC monitors.
  - `0b` Disables
  - `1b` Enables
- **[24] ?VSS_LV_ANMUX_EN** - VSS_LV Monitoring Enable. Enables VSS_LV monitoring.
NOTE: You must write 1 to this field (with DCMRWF1[SUPPLY_MON_EN] = 1b0 for VSS_LV monitoring by ADC0).
  - `0b` Disables
  - `1b` Enables
- **[23:21] SUPPLY_MON_SEL** - Supply Monitoring Select. Selects the source of voltage that ADC uses for supply monitoring.
NOTE:
  - The SUPPLY_MON_SEL configurations are effective only when SUPPLY_MON_EN is 1.
  - When SUPPLY_MON_EN is 0 and VSS_LV_ANMUX_EN is 1, VSS_LV is monitored.
  - `000b` VDD_HV_A_DIV
  - `001b` VDD_HV_B_DIV
  - `010b` VDD_1.5_DIV
  - `011b` VDD_2.5_OSC
  - `100b` VDD1.1_PD1_HOT_POINT
  - `101b` VDD1.1_PD1_COLD_POINT
  - `110b` VDD1.1_PLL
  - `111b` VDD1.1_PD0
- **[20] SUPPLY_MON_EN** - Supply Monitoring Enable. Enables the ADC supply voltage monitoring.
  - `0b` Disables
  - `1b` Enables
- **[19] ?MAC_SB_END_CTRL** - MAC Sideband Data Endianness Control
  - `0b` The MAC sideband data is transferred in little-endian mode.
  - `1b` The MAC sideband data is transferred in big-endian mode.
- **[18] exit.PMIC_PGOOD_HNDSHK_BYP** - Controls the PMIC_PGOOD handshake with the external Power Management IC (PMIC) while standby
  - `0b` The standby exit proceeds only when the active edge (as per DCMRWF2[PGOOD_POLARITY] configuration) is detected on the PGOOD signal.
  - `1b` The PMIC_PGOOD handshake with the PMIC is bypassed.
- **[16] STANDBY_IO_CONFIG** - Standby I/O Configuration. Controls the IO state in the standby mode. This bit needs to be written both at the standby entry as well as standby exit as per the below description.
  - `0b` Must be written as 0 before IO configurations are done in standby entry sequence.
  - `1b` Must be written as 1 after IO configurations are done on standby exit.
- **[15] ?VDD_HV_B_IO_CTRL_LATCH** - VDD_HV_B I/O Control Latch. Controls the IO controls (SRC, DSE, PKE, PUS, PUE, IBE and OBE) latching in low frequency RUN mode to reduce power consumption on VDD_HV_B domain pins. The pad output path is functional as usual.
NOTE: This field must remain 0, except in FIRC 3 MHz and FIRC 187.5 kHz operation modes.
  - `0b` VDD_HV_B domain pins function as normal.
  - `1b` The IO controls of VDD_HV_B domain pins are latched.
- **[7:6] MAC_CONF_SEL** - Selects between MII and RMII mode of ethernet.
  - `00b` MII mode
  - `01b` RGMII mode
  - `10b` RMII mode
  - `11b` Reserved
- **[5] FCCU_SW_NCF3** - FCCU Software NCF 3. Specifies whether NCF 3 to FCCU is generated. For the exact FCCU slot, see the "Fault Collection and Control Unit (FCCU)" chapter.
  - `0b` Not generated
  - `1b` Generated
- **[4] FCCU_SW_NCF2** - FCCU Software NCF 2. Specifies whether NCF 2 to FCCU is generated. For the exact FCCU slot, see the "Fault Collection and Control Unit (FCCU)" chapter.
  - `0b` Not generated
  - `1b` Generated
- **[3] FCCU_SW_NCF1** - FCCU Software NCF 1. Specifies whether NCF 1 to FCCU is generated. For the exact FCCU slot, see the "Fault Collection and Control Unit (FCCU)" chapter.
  - `0b` Not generated
  - `1b` Generated
- **[2] FCCU_SW_NCF0** - FCCU Software NCF 0. Specifies whether NCF0 to FCCU is generated. For the exact FCCU slot, see the "Fault Collection and Control Unit (FCCU)" chapter.
  - `0b` Not generated
  - `1b` Generated
- **[1] CAN_TIMESTAMP_EN** - FlexCAN Timestamp Enable. Enables the FlexCAN timestamping feature.
  - `0b` Disables
  - `1b` Enables
- **[0] CAN_TIMESTAMP_SEL** - FlexCAN Timestamp Select. Selects either EMAC or STM for FlexCAN timestamping.
  - `0b` EMAC
  - `1b` STM0

#### DCMRWF3 - Read Write GPR On Functional Reset 3  <sub>(§38.2.50, PDF p.1450)</sub>

Controls and specifies sources of WKPU. This register resets after functional reset 3.

- **[15] MAC_TX_CLK_MUX_BYPASS** - MAC TX Clock MUX Bypass. Bypasses the MAC_TX_CLK mux MC_CGM_MUX8 and the TX_CLK arrives without MC_CGM_MUX8 to the MAC in case of external clock source.
NOTE: The MAC_RX_CLK in this configuration is derived based on DCMRWF2[10:9] configuration.
  - `0b` The MAC_TX_CLK is derived from MC_CGM_MUX8.
  - `1b` The MAC_TX_CLK arrives directly from the RMII_TX_CLK pin.
- **[14:13] MAC_RX_CLK_MUX_BYPASS** - MAC RX Clock MUX Bypass. Bypasses the MAC_RX_CLK mux MC_CGM_MUX7 and the RX_CLK arrives without MC_CGM_MUX7 to the MAC in case of external clock source.
NOTE: The MAC_RX_CLK in this configuration is derived based on DCMRWF2[10:9] configuration.
  - `00b` The MAC_RX_CLK is derived from MC_CGM_MUX7.
  - `01b` The MAC_RX_CLK arrives directly from the RX_CLK pin.
  - `10b` The MAC_RX_CLK arrives directly from the RMII_TX_CLK pin. RESERVED for S32K388 and S32K389.
  - `11b` Reserved

## 7. Clocking relevant to CAN / LPUART / EMAC

#### 24.3.7 EMAC clocks (S32K344, S32K324, S32K314, S32K322, S32K341 and S32K342)  <sub>(PDF p.913)</sub>

MUX_7_CSC[SELCTL]

```text
                                                                    MUX_7_DC_0[DIV]
                                                  25
                                                  24
                                                                          1...64   EMAC_CLK_RX

                          FIRC_CLK   0

           EMAC_MII_RMII_TX_CLK   MUX_8_CSC[SELCTL]
```

MUX_8_DC_0[DIV] 24

```text
1...64   EMAC_CLK_TX
```

0

```text
                   EMAC_MII_RX_CLK   MUX_9_CSC[SELCTL]

                                                                    MUX_9_DC_0[DIV]
                                                  25
                                                  24   1...64   EMAC_CLK_TS

                      PLL_PHI0_CLK   8
                        FXOSC_CLK   2
                                                  0
```

**Figure 65. EMAC clocks (S32K344, S32K324, S32K314, S32K322, S32K341 and S32K342)**

###### 24.6.1.1.1 FlexCANn clocking  <sub>(PDF p.934)</sub>

The figure below shows the FlexCANn clocking.

FlexCANn

```text
AIPS_PLAT_CLK   MODULE_CLK
                                  REG_INTF_CLK
```

CAN_CHI_CLK

```text
FLEXCANn_PE_CLK   CAN_PE_CLK
```

**Figure 73. FlexCANn clocking**

FlexCAN has the following unique clocks:
- CAN_CHI_CLK—FlexCAN controller host interface clock
- CAN_PE_CLK—FlexCAN protocol engine clock For all S32K3xx devices, the clock multiplexer to the CAN_FD protocol engine (PE) clock has an option to use the FXOSC_CLK (see Table 120 and Table 121). With a 40 MHz crystal source, FlexCAN supports up to an 8 Mbps data rate. With a 16 MHz crystal source, 3.2 Mbps is achievable. For baud rate calculations, see the section "Protocol timing" in the "CAN (FlexCAN)" chapter. For some devices, the clock multiplexer to the CAN_FD protocol engine (PE) clock has an option to use the CORE_CLK. See Table 120 and Table 121. When the CORE_CLK is running at 240 MHz, the PLL derived clock to the CAN_FD protocol engine (PE) clock will be at 120 MHz (using the option to divide by 2), at 80 MHz (using the option to divide by 3), or at 60 MHz (using the option to divide by 4).

NOTE
- See the section "Feature comparison" in this reference manual's "Introduction" chapter for details on this module's availability on your chip variant.

- For MC_CGM input sources for different variants, see clocking diagram in 'Clocking Overview' section in 'Clocking' chapter

###### 24.6.1.1.1.1 FlexCAN timestamp implementation  <sub>(PDF p.935)</sub>

The following figure shows the FlexCAN timestamping implementation. The related table shows the timestamp sources and corresponding clock nodes.

TS0_CNT_IN

```text
TS0_CLK   TS_CNT_OUT
```

TS1_CNT_IN

TS1_CLK

```text
TS_OUT_CLK_SEL   D   Q   D   Q
DCM.DCMRWF1[0]
                           clk   clk
```

TS_OUT_CLK

**Figure 74. FlexCAN timestamping**

**Table 124. Timestamp sources and clock nodes**

```text
          Timestamp   Module   TS clock domain

TS0_CLK   EMAC/GMAC   EMAC_CLK_TS/GMAC_CLK_TS

TS1_CLK   STM0   AIPS_PLAT_CLK

TS_OUT_CLK   FlexCANn   EMAC_CLK_TS/GMAC_CLK_TS
```

NOTE
- See section "Feature comparison" in this reference manual's "Introduction" chapter for details on this module's availability on your chip variant.

- The timestamp clock (TS_OUT_CLK, EMAC_TS_CLK/GMAC_CLK_TS) must be greater than or equal to FLEXCANn_PE_CLK. When using STM0 as the timestamp source, the FlexCAN timestamp clock (TS_OUT_CLK, EMAC_TS_CLK/GMAC_CLK_TS) must be greater than or equal to STM0_CLK.

###### 24.6.1.1.4 EMAC clocking  <sub>(PDF p.945)</sub>

Clocking details of EMAC for different modes is described in this section.

```text
                                                                     MC_CGM   EMAC

                                                                                                                       RMII_CLK
                              SIUL2   MUX_7_CSC[SELCTL]
                                                                        MUX_7_DC_0[DIV]
                                                                25
                                                                                            EMAC_CLK_RX
                                                                24   1...64   RX_CLK
                             IMCR300[SSS]   Only available on:
                                                                0   S32K328, S32K338, S32K348,
                                                                                          S32K358, S32K356, S32K388
                                                                                                CORE_CLK
                                                                                                                       REG_INTF_CLK
    EMAC_MII_RX_CLK   AIPS_PLAT_CLK
                                                                                          Only available on:   MODULE_CLK
                                                                        MUX_8_DC_0[DIV]   S32K314, S32K322, S32K324,
                                                                24   S32K341, S32K342, S32K344
                             IMCR296[SSS]   1...64   TX_CLK
                                                                                            EMAC_CLK_TX
                                                                0

EMAC_MII_RMII_TX_CLK   MUX_8_CSC[SELCTL]

                                                                25   MUX_9_DC_0[DIV]
                                                                24   EMAC_CLK_TS
                               PLL_PHI0_CLK   8   1...64   TS_CLK
                               FXOSC_CLK   2
                               FIRC_CLK   0
```

MUX_9_CSC[SELCTL]

**Figure 81. EMAC clocking**

NOTE EMAC operates only in Clock options A, B, A+, and A++, since the module clock becomes lower than the protocol clock (RMII/MII clocks) in other modes.

NOTE
- See the section "Feature comparison" in this reference manual's "Introduction" chapter for details on this module's availability on your chip variant.

- For MC_CGM input sources for different variants, see clocking diagram in 'Clocking Overview' section in 'Clocking' chapter

PLL_AUX should be used for the GMAC TX and TS clocks to support 1 Gbps Ethernet operation. PLL_AUX should operate in integer mode to meet the RGMII clock accuracy requirements.

###### 24.6.1.1.4.1 EMAC RMII clocking  <sub>(PDF p.946)</sub>

The following table shows the EMAC RMII clocking, and the related table shows the SIUL2 clock signal configuration for RMII.

```text
                                                                        MC_CGM   EMAC

                                                                                                                           RMII_CLK
                                SIUL2   MUX_7_CSC[SELCTL]
                                                                           MUX_7_DC_0[DIV]
                                                                                                EMAC_CLK_RX
                                                                   24   1...64   RX_CLK
                              IMCR300[SSS]   Only available on:
                                                                                              S32K328, S32K338, S32K348,
                                                                                              S32K358, S32K356, S32K388
                                                                                                    CORE_CLK
                                                                                                                           REG_INTF_CLK
    EMAC_MII_RX_CLK   AIPS_PLAT_CLK
                                                                           MUX_8_DC_0[DIV]   Only available on:   MODULE_CLK
                                                                   24   S32K314, S32K322, S32K324,
                                                                                              S32K341, S32K342, S32K344
                              IMCR296[SSS]   1...64   TX_CLK
                                                                                               EMAC_CLK_TX

EMAC_MII_RMII_TX_CLK   MUX_8_CSC[SELCTL]

                                                                   25   MUX_9_DC_0[DIV]
                                                                   24   EMAC_CLK_TS
                                 PLL_PHI0_CLK   8   1...64   TS_CLK
                                 FXOSC_CLK   2
                                 FIRC_CLK   0
```

MUX_9_CSC[SELCTL]

**Figure 82. EMAC RMII clocking**

NOTE
- See the IOMUX file for your chip variant, attached to this document for details on the ports that support this function.

- The value of CGM divider depends on mode of working. For example, if 25 MHz mode is selected, then the divider value is 2, if 2.5 MHz mode is selected then the divider value is 20.

###### 24.6.1.1.4.2 EMAC MII clocking  <sub>(PDF p.946)</sub>

The following figure shows the EMAC MII clocking, and the related table shows the SIUL2 clock signal configuration for MII.

```text
                                                                        MC_CGM   EMAC

                                                                                                                           RMII_CLK
                                SIUL2   MUX_7_CSC[SELCTL]
                                                                           MUX_7_DC_0[DIV]
                                                                   25
                                                                                                EMAC_CLK_RX
                                                                                 1...64   RX_CLK
                              IMCR300[SSS]   Only available on:
                                                                                              S32K328, S32K338, S32K348,
                                                                                              S32K358, S32K356, S32K388
                                                                                                    CORE_CLK
                                                                                                                           REG_INTF_CLK
    EMAC_MII_RX_CLK   AIPS_PLAT_CLK
                                                                           MUX_8_DC_0[DIV]   Only available on:   MODULE_CLK
                                                                                              S32K314, S32K322, S32K324,
                                                                   24   S32K341, S32K342, S32K344
                              IMCR296[SSS]   1...64   TX_CLK
                                                                                               EMAC_CLK_TX

EMAC_MII_RMII_TX_CLK   MUX_8_CSC[SELCTL]

                                                                   25   MUX_9_DC_0[DIV]
                                                                   24   EMAC_CLK_TS
                                 PLL_PHI0_CLK   8   1...64   TS_CLK
                                 FXOSC_CLK   2
                                 FIRC_CLK   0
```

MUX_9_CSC[SELCTL]

**Figure 83. EMAC MII clocking**

NOTE
- See the IOMUX file for your chip variant, attached to this document for details on the ports that support this function.

- The value of CGM divider depends on mode of working. For example, if 25 MHz mode is selected, then the divider value is 2, if 2.5 MHz mode is selected then the divider value is 20.

###### 24.6.1.1.6 LPUARTn clocking  <sub>(PDF p.948)</sub>

The following figure shows the LPUARTn clocking configuration, and the related table shows LPUART use case baud rates.

LPUARTn

```text
AIPS_PLAT_CLK   MODULE_CLK
```

REG_INTF_CLK

LPUARTn

```text
AIPS_SLOW_CLK   MODULE_CLK
```

REG_INTF_CLK

**Figure 85. LPUARTn clocking**

See the following table to get correct configuration for each instance in your chip variant.

**Table 130. LPUARTn instance clocking**

```text
Variant   LPUARTn instance   Description

For S32K344, S32K324, and S32K314   16   LPUART [0] and [8] is clocked
                                                                                                by AIPS_PLAT_CLK
                                                                                                LPUART [1:7] and [9:15] is clocked
                                                                                                by AIPS_SLOW_CLK

For S32K312   8   LPUART [0] is clocked
                                                                                                by AIPS_PLAT_CLK
                                                                                                LPUART [1:7] is clocked
                                                                                                by AIPS_SLOW_CLK

For S32K42, S32K341, S32K322,   4   LPUART [0] and [1] is clocked
S32K311, and S32K310   by AIPS_PLAT_CLK
                                                                                                LPUART [2:3] is clocked
                                                                                                by AIPS_SLOW_CLK

For S32K358, S32K356, S32K348,   16   LPUART [0], [1], and [8] is clocked
S32K338, and S32K328   by AIPS_PLAT_CLK
                                                                                                LPUART [2:7] and [9:15] is clocked
                                                                                                by AIPS_SLOW_CLK

For S32K388 and S32K389   16   LPUART [0:15] is clocked
                                                                                                by AIPS_PLAT_CLK
```

NOTE See the section "Feature comparison" in this reference manual's "Introduction" chapter for details on this module's availability on your chip variant.

**Table 131. LPUART baud rate calculation**

```text
 Required baud rate   LPUART_CLK   OSR   SBR[12:0]   Calculated baud rate
       (bps)   (MHz)   (bps) 1

8192   40   4   976   8196

8192   80   15   610   8196

8192   48   15   366   8196

115200   48   15   26   115384

115200   40   7   43   116279

19200   80   4   833   19207

19200   40   7   260   19230

38400   40   7   130   38461
```

1. MODULE_CLK ÷ (LPUART.BAUD[SBR] × (LPUART.BAUD[OSR] + 1))

#### 24.6.2 Peripheral data rates  <sub>(PDF p.969)</sub>

**Table 147. Peripheral data rates**

```text
 Peripheral   Maximum data rate

                S32K322, S32K342, S32K341, S32K314, S32K324,   S32K310, S32K311, and S32K312
                S32K344, S32K328, S32K338, S32K348, S32K358,
                       S32K356, S32K388, and S32K389

ADC   See the S32K3xx Data Sheet for details.   See the S32K3xx Data Sheet for details.

eMIOS1   Able to shift PWM edge by 1 ÷ (240 MHz) = 4.17 ns12. Able to shift PWM edge by 1 ÷ (120 MHz) = 8.33 ns.
```

**Table 147. Peripheral data rates (continued)**

```text
 Peripheral   Maximum data rate

               S32K322, S32K342, S32K341, S32K314, S32K324,   S32K310, S32K311, and S32K312
               S32K344, S32K328, S32K338, S32K348, S32K358,
                      S32K356, S32K388, and S32K389
```

Able to shift PWM edge by 1 ÷ (160 MHz) = 6.25 ns2.

```text
BCTU3   BCTU to generate triggers at 160 MHz.   BCTU to generate triggers at 120 MHz.

LCU   Same domain as EMIOS and BCTU.   Same domain as EMIOS and BCTU.

                   • Flash memory interface: SDR 120 MHz 4   -

QuadSPI   • Flash memory interface: SDR 125 MHz2
                   • DDR and hyperflash not supported12

              See the section "Description" in the "Ethernet Media   See the section "Description" in the "Ethernet Media
EMAC
              Access Controller (EMAC)" chapter for details.   Access Controller (EMAC)" chapter for details.

FlexCAN5   8 Mbps   8 Mbps

LPI2C6   400 Kbps in fast mode.   400 Kbps in fast mode.

              For all variants except S32K389:   • LPSPI0 is to have a high clock rate of 15 Mbps
                   • LPSPI0 is to have a high clock rate of 20 Mbps   • LPSPI1–LPSPI3 can be 7.5 Mbps in case of 50:50
                                                                              percent duty cycle
LPSPI7   • LPSPI1–LPSPI5 can be 10 Mbps
                                                                            • LPSPI1–LPSPI3 can be 10 Mbps in case of 33:66
              For S32K389:
                                                                              or 66:33 percent duty cycle
                   • LPSPI0–LPSPI5 can be 20 Mbps

                   • Bit rate = 12.288 MHz (12.288 Mbps—bit clock
                     frequency governs the bit rate)
SAI0/SAI1
                   • Master clock = 24.576 MHz   -
(I2S)8,9
                   • SAI0 and SAI1 operate asynchronously to
                     each other

              See the section "Baud rate generation" in the "Low   See the section "Baud rate generation" in the "Low
LPUART10   Power Universal Asynchronous Receiver/ Transmitter   Power Universal Asynchronous Receiver/ Transmitter
              (LPUART)" chapter and Table 131 for details   (LPUART)" chapter and Table 131 for details

FlexIO11   The different protocol data rates supported by FlexIO   The different protocol data rates supported by FlexIO
              are listed below. For master mode, max baud rate is   are listed below. For master mode, max baud rate is
              FLEXIO_CLK ÷ 4. For slave mode, max baud rate   FLEXIO_CLK ÷ 4. For slave mode, max baud rate
              is FLEXIO_CLK ÷ 6. The baud rate is controlled by   is FLEXIO_CLK ÷ 6. The baud rate is controlled by
              TIMCMP (lower 8 bits in 8-bit mode and 16 bits in   TIMCMP (lower 8 bits in 8-bit mode and 16 bits in
              16-bit mode).   16-bit mode).
                   • UART: 19200 bps   • UART: 19200 bps
                   • I2C: 400 Kbps   • I2C: 400 Kbps
                   • SPI: 10 Mbps   • SPI: 7.5 Mbps
                   • I2S: 12.288 Mbps   • I2S: 12.288 Mbps
```

**Table 147. Peripheral data rates (continued)**

```text
 Peripheral   Maximum data rate

                S32K322, S32K342, S32K341, S32K314, S32K324,   S32K310, S32K311, and S32K312
                S32K344, S32K328, S32K338, S32K348, S32K358,
                       S32K356, S32K388, and S32K389

Trace   • Fast-speed pins: 120 MHz4   • SWO trace
                   • Fast-speed pins: 125 MHz2
                   • Standard plus-speed pins: 25 MHz

uSDHC12   • eMMC mode: 800 Mbps   -
```

- SD mode: Maximum of 200 Mbps

1. See section "Global Clock Prescaler Submodule (GCP)" in the "Enhanced Modular IO Subsystem (eMIOS)" chapter for details.
2. Only applicable for S32K388/S32K389.
3. See section "Triggers" in the "Enhanced Modular IO Subsystem (eMIOS)" chapter.
4. Only applicable for S32K322, S32K341, S32K342, S32K314, S32K324, S32K344, S32K328, S32K338, S32K348, S32K356, and S32K358.
5. See the section "Protocol timing" in the "CAN (FlexCAN)" chapter for data rate calculation details.
6. See the section "Clocks" in the "Low Power Inter-Integrated Circuit (LPI2C)" chapter for LPI2C_CLK frequency details.
7. See the section "Clocks" in the "Low Power Serial Peripheral Interface (LPSPI)" chapter.
8. SAI is not present in S32K310,S32K311, and S32K12.
9. See the section "SAI clocking" in the "Synchronous Audio Interface (SAI)" chapter and SAIn clocking for details.
10. At least one pair of LPUART instances (LPUART0 and LPUART1 for S32K328, S32K338, S32K348, S32K356, and S32K358) support up to 12 Mbps.
11. See the section "Application Information" and "Chip-specific FlexIO information" in the "Flexible I/O (FlexIO)" chapter and FlexIO clocking for baud configuration details.
12. Only applicable for S32K328, S32K338, S32K348, S32K356, and S32K358.

#### 24.6.3 Core and peripheral clock control  <sub>(PDF p.971)</sub>

The chip provides provisions for core and peripheral clock gating. The next sections describe the details on clock gating possibilities and controls (see "Power Management Controller (PMC)" and "Mode Entry Module (MC_ME)" for details).

##### 24.6.3.1 Clock gating  <sub>(PDF p.971)</sub>

Application core clocks are gated by individual MC_ME core clock enable bits. Additionally, application cores can be clock gated by executing WFI (see the "Mode Entry Module (MC_ME)" chapter for details).

```text
                APP DEBUGEN
          DAP-PWRUP REQUEST
MDMAPCTL[CM7_n_CORE_ACCESS]   FCLKEN
```

CLKEN Cortex-M7_n CCTL gating Cortex-M7_n

```text
                          MC_ME_PCTL | (CORE CM7 CCTL & !CORE SLEEPING)   HCLKEN

                                                                           CORE_CLK   CLKIN
```

**Figure 121. Cortex-M7 core clock gating**

To support core debug across functional reset, challenge response done (application debug enable) gating is done so that the debugger can access core debug logic. When the debugger completes its programming with core debug logic, it must program the MDM_AP DAP control bit to shift the control of CLKIN and FCLK to CCTL. See the section "MDM_AP register descriptions" in the "Debug Subsystem" chapter and the "Memory Map" chapter for details. There are two cases in which other masters can access the TCM of each core:
- When the TCM is used as system memory—HCLK will always remain on if TCM PCTL is 1.
- In applications where TCM is not used as system memory, TCM PCTL is written to 0. TCM will then function as the core's memory and HCLK will be gated on WFI. Ensure that the TCM AHBS interface is not accessed with HCLK disabled. In such case, the read/write transactions do not result in any error response.

##### 24.6.3.2 Peripheral clock gating  <sub>(PDF p.972)</sub>

See the tables in section "Core and peripheral clock control" for the chip partitions, plus peripheral initialization and shutdown details.
