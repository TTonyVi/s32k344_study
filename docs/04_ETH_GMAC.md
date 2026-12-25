# S32K3xx - Gigabit Ethernet MAC (GMAC)

> Source: **S32K3xx Reference Manual, Rev. 11, 2025-07-11** (NXP), PDF pages 3878-4604, chapter 76.
> Auto-extracted for driver development. Section numbers (`§`) and `PDF p.N` match the manual so you can open the original for figures/diagrams (figures are NOT extracted).

## 76.1 Chip-specific GMAC information  <sub>(PDF p.3878)</sub>

### 76.1.1 GMAC instances and configuration  <sub>(PDF p.3878)</sub>

This chip supports up to two instances of GMAC.

**Table 618. GMAC instances**

```text
Instance   S32K310/S32K311/   S32K358/S32K356/S32K348/   S32K388/S32K389
                     S32K312/S32K322/   S32K338/S32K328
                     S32K342/S32K341/
                     S32K314/S32K324/S32K344

GMAC   No   Yes (one instance: GMAC)   Yes (two instances: GMAC_0
                                                                                          and GMAC_1)
```

NOTE
- DWC_EQOS refer to the Synopsys GMAC IP.

- GMAC receives only octet aligned preambles.

- The description for some GMAC registers include references to configurations of the Synopsis Ethernet MAC IP. Refer to MAC_HW_Feature registers for the specific features available in this chip.

- For multi-master applications, it is recommended to configure the DMA_SysBus_Mode[FB] bit to 1 in order to fix the length and avoid any master taking over the bus which would represent a performance drop in the throughput.

NOTE
- S32K358/S32K356: GMAC operates only in Clock options A+ and B, since the module clock becomes lower than the protocol clock (RGMII/RMII/MII clocks) in other modes. For maximum performance option A+ needs to be selected.

- S32K388/S32K389: GMAC operates only in Clock options A++ and A+, since the module clock becomes lower than the protocol clock (RGMII/RMII/MII clocks) in other modes. For maximum performance option A++ needs to be selected.

Following key features are supported:
- This chip supports MII/RMII/RGMII interfaces.
- 4 bit MII interface operating at 2.5/25/50 Mhz, MII can run at 10/100/200 Mbps.
- 2 bit RMII interface operating at 50 MHz, RMII can run at 10/100 Mbps
- 4 bit MII-Lite interface operating at 2.5/25 MHz
- 4 bit RGMII interface operation at 125 MHz in DDR mode
- 4 PPS are supported using DMA trigger
- Supports 4-bit Reduced Gigabit MII (RGMII) operating at 125 MHz
- The Ethernet module supports a data rate of 1Gbps (1000 Mbps)
- MTL Receive FIFO size 16384 bytes
- MTL Transmit FIFO size 16384 bytes

NOTE The DMA referred within GMAC chapter refers to the internal GMAC DMA engine and not the device AXBS master DMA.

NOTE Register access beyond 8k address space is not supported and will generate a transfer error.

NOTE Always use store and forward mode if possible. In cut through mode, if multiple masters are active then there is chance (even in round robin arbitration mode) that GMAC DMA may starve for data resulting in insufficient data in TX FIFO leading to Tx underflow. To avoid this, increase MTL_TxQ0_Operation_Mode[TTC] value as needed.

The table below provides the information on the specific configuration utilized for the S32K358, S32K356, S32K348, S32K338, S32K328, S32K388, and S32K389 devices.

**Table 619. Specific configuration information**

Application Interface

```text
                                               Application interface configuration   EQOS-AHB

                                               Data width   64

                                               Endian mode   Little Endian

                                               Address width   32

                                               CSR interface   APB3 interface
```

General feature

```text
                                               Mode of operation   10/100/1000

                                               Enable double VLAN processing   Yes

                                               Enable Que/channel based VLAN tag   Yes
                                               insertion on Tx

                                               Enable SA and VLAN insertion on Tx   Enabled by default
```

Buffer management

```text
                                               MTL Receive FIFO size in bytes   16384

                                               MTL Receive FIFO size in bytes   16384

                                               Enable debug memory access   Yes

                                               Use single port memory   Yes
```

PHY interface

```text
                                               Enable RGMII, RMII only   Enable RGMII, Enable RMII, MII default

                                               Enabled signal phy interface   No

                                               Enable MDIO interface   Yes
```

Filtering

```text
                                               Enable Additional 1-31 MAC   2
                                               address registers

                                               Enable Address Filter Hash Table   Yes
```

**Table 619. Specific configuration information (continued)**

```text
Hash Table Size   256
```

Enable VLAN Hash table based filtering Yes

```text
                                           Extended Rx VLAN Filter Enable   Yes

                                           Number of VLAN tag Filters   32
```

Enable Layer3 and Layer4 Packet Filter Yes

```text
                                           Number of layer3 and Layer 4   8
                                           packet filters

                                           Enable Flexible Programmable   Yes
                                           Receive Parser

                                           Maximum Packet Header Size   256
                                           for Parsing
```

Maximum Entries of Parser Look up table 64

```text
Packet duplication support   Yes
```

IEEE 1588 timestamp

```text
                                           Enable IEEE 1588 Time stamp support   Enabled by default

                                           IEEE 1588 System Time Support   Both option

                                           Add IEEE 1588 Higher word register   Yes

                                           Enable IEEE 1588 sub nanoseconds   Yes
                                           time stamp support

                                           Add IEEE 1588 Auxillary snapshot   No

                                           Enable Flexible Pulse Per   Yes
                                           Seconds Output

                                           Number of pulse per Second outputs   4

                                           Enable PTP Timestamp offload feature   No

                                           Enable One Step timestamp for PTP   No
                                           over UDP/IP feature

                                           Enable One Step timestamp feature   Yes
```

Multiple queue support

```text
                                           Number of transmit Queue   3

                                           Number of receive Queue   3

                                           Enable data center Bridging   Yes

                                           Enable Audio Video Bridging   Yes

                                           Enable support for AV in Tx queue 1   Yes

                                           Enable support for AV in Tx queue 2   Yes

                                           Enable support for AV in Tx queue 3   No

                                           Enable support for AV in Tx queue 4   No
```

**Table 619. Specific configuration information (continued)**

```text
Number of DMA Channel on the   3
receive side
```

Time sensitive networking

```text
                                             Enable Enhancement to   Yes
                                             Schedule traffic(EST)

                                             Width of Time Interval Field in the Gate   24
                                             Control List

                                             Depth of Gate Control List   256

                                             Enable Frame Pre-emption support   Yes
```

Time based scheduling

```text
Enable time based Scheduling   Yes
```

TCP/IP offloading features

```text
                                             Enable receive TCP/IP   Enabled by default
                                             Checksum Check

                                             Enable transmit TCP/IP   Enabled by default
                                             Checksum offload
```

Enable support for Tx COE in Tx queue 0 Yes

Enable support for Tx COE in Tx queue 1 Yes

Enable support for Tx COE in Tx queue 2 Yes

Enable support for Tx COE in Tx queue 3 No

Enable support for Tx COE in Tx queue 4 No

Enable TCP Segmentation offloading for No TCP/IP

```text
                                             Enable Split Header Feature   Yes

                                             Enable IPv4 ARP offload   Yes
```

RMON counters

```text
Enable MAC   Yes
Management Counters(MMC)
```

Enable the MAC Management Counters No for Receiver TCP/IP Checksum offload

Automotive safety feature

```text
Enable all automotive safety feature   Yes
```

NOTE Configure the ENET mode in DCM configuration and delay the software reset on IP for proper configuration of PHY mode for RGMII for GMAC_1 instance.

## 76.2 Introduction  <sub>(PDF p.3881)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

GMAC:
- Supports the 10/100/1000 Mbps application in compliance with IEEE802.3-2015 specifications
- Can support advanced applications such as time-sensitive networking and AVB
- Supports a MAC core that has prominent features such as a flexible receive parser, media clock recovery and generation, and safety

### 76.2.1 Features  <sub>(PDF p.3882)</sub>

GMAC supports these features in addition to the default feature defined in the IEEE802.3 specification:
- MII (10/100 Mbps), RMII (10/100 Mbps), and RGMII (1000 Mbps)
- Time-aware shaper (IEEE802.1bv), time synchronization (IEEE802.1AS-rev), and frame preemption (IEEE802.1Qbu) for time-sensitive networking
- Media clock recovery and generation for AVB
- AMBA 2.0 for AHB master and APB3 interface
- RMII specification version 1.2 from RMII consortium
- RGMII specification version 2.6 from HP/Marvell
- Separate interface for transmit, receive, and control paths
- Two-buffer ring
- Broadcast and multicast packet duplication
- Full-duplex flow control operations (IEEE 802.3x pause packet and priority flow control)
- Network statistics with MAC management (RMON) counters
- Flexibility to control the pulse per second (PPS) output signal
- MDIO clause 22 and clause 45 interface for configuration and management of the PHY device
- Preamble and SFD insertion and deletion

NOTE Only byte-aligned preamble is supported.

- Automatic CRC and pad generation/stripping option
- Option to disable CRC checking
- Programmable insert packet gap
- Source address insertion or replacement
- VLAN insertion, replacement, and deletion in transmitted packets with per-packet or static-global control, insertion, replacement, and deletion of up to two VLAN tags, insertion, replacement, and deletion of queue or channel-based VLAN tags
- IEEE802.1Q VLAN tag detection and an option to delete the tags in the receive packets
- Programmable safety watchdog timeout limits
- Flexible address filtering modes that allow: — Up to two additional 48-bit perfect DA filters with masks for each byte — Up to two 48-bit SA comparison checks with masks for each byte — 64-bit hash filter for multicast and unicast DA addresses — Option to pass all multi-cast addressed packets — Promiscuous mode to pass all packets without any filtering for network monitoring

— Passing of all incoming packets (according to filter) with a status report
- Additional packet filtering that is based on: — Virtual local area network (VLAN) tag—perfect match and hash-based filtering, which is based on either outer or inner VLAN tag, is possible — Layer 3 and layer 4—TCP or UDP over IPv4 or IPv6 — Extended VLAN tag—filtering based on four filter selections

### 76.2.2 Functional block diagram  <sub>(PDF p.3883)</sub>

This figure shows the GMAC block diagram. GMAC has four main blocks to perform all the functions.
- The AHB interface is connected to all DMA channels.
- The DMA arbiter helps in the arbitration of all paths (transmit and receive) in DMA channels.
- Each channel has a separate set of control and status registers (CSRs) for managing the transmit and receive functions, descriptor handling, and interrupt handling.

Transmit memory

```text
                                               Transmit   MTL transmit   RGMII/RMII
                                                                                        MAC
                                                 DMA   FIFO
                                                                                      transmit   interface
                                               channel   control
                           DMA arbiter

                                                                                                                            Select
                                               Receive   MTL receive
           AHB   MAC
                                                DMA   FIFO   GMII
         interface   receive
                                               channel   control

                                                CSR
                                                                  MTL   MAC
                                                DMA   Core
                                                                  CSR   CSR
                                               channel

           APB
         interace   DMA   MTL
```

AHB

Receive memory

**Figure 454. System-level block diagram**

## 76.3 Architecture  <sub>(PDF p.3883)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. The section describes GMAC interfaces, protocols, and functionality. These are its main blocks:
- AHB master and APB3 slave interface
- DMA controller

- MTL
- MAC
- Interrupts

### 76.3.1 AHB master and CSR slave (APB3) interface  <sub>(PDF p.3884)</sub>

The 32-bit APB3 slave interface:
- Provides access to DMA, MTL, and MAC control and status registers (CSRs)
- Supports the 32-bit write and read transfers to these CSRs
- Supports single- and all-burst transfers, and an OKAY response The DMA block uses the AHB master interface to interact with the external world. The AHB master interface:
- Controls data transfer
- Is AMBA 2.0-compliant with no restrictions
- Supports 64-bit data transfer
- Supports single and INCR transfers
- Supports burst-length modes such as Fixed, Unspecified, and Mixed

### 76.3.2 DMA inclusions  <sub>(PDF p.3884)</sub>

DMA controller:
- Includes independent transmit (Tx) and receive (Rx) engines, and a CSR space. The transmit engine transfers data from the system memory to the MTL interface, whereas the receive engine transfers data from the MTL interface to the system memory.
- Is designed for packet-oriented data transfers such as packets in Ethernet.
- Communicates with the host through CSR, descriptor lists, and data buffers. DMA descriptors DMA supports up to three transmit and three receive descriptor lists (or DMA channels). The base address of each list is written to the respective transmit and receive descriptor list address registers. A descriptor list is forward linked and the next descriptor is always considered at a fixed offset to the current one, and DMA_CH0_Control[DSL] controls the offset. The number of descriptors in the list is programmed using the respective DMA_CH0_TxDesc_Ring_Length and DMA_CH0_RxDesc_Ring_Length registers. After the DMA processes the last descriptor in the list, it automatically jumps to the descriptor in the list address register to create a descriptor ring. GMAC supports the ring structure for DMA descriptors. For more information, see Descriptors . The DMA engine uses descriptors to efficiently move data from source to destination with minimal host intervention, and the DMA controller can be programmed to interrupt the host in certain situations. These situations may include packet transmit and receive transfer completion and other normal or error conditions. The descriptor lists reside in the physical memory address space of the application. Each descriptor can point to a maximum of two buffers in the system memory, enabling two buffers to be used and physically addressed rather than contiguous buffers in the memory. Data buffers A data buffer resides in the application physical memory space and consists of an entire packet or part of a packet but cannot exceed a single packet. Buffers contain only data. The buffer status is maintained in the descriptor. Data chaining refers to packets that span multiple data buffers. However, a single descriptor cannot span multiple packets. The DMA skips to the data buffer of the next packet when an EOP is detected. The next few sections discuss DMA controller.

#### 76.3.2.1 DMA controller bus burst access  <sub>(PDF p.3885)</sub>

DMA engines attempt to transfer data in a burst of the maximum size programmed using DMA_CH0_Tx_Control[TxPBL] and DMA_CH0_Rx_Control[RxPBL] of the respective DMAs, which always access the receive and transmit descriptors in the maximum possible (limited by PBL or 16 * 8/bus width) burst length for 16 bytes to be read. The burst transfers that the DMA initiates can be split into multiple burst transfers according to the AHB requirements and settings specified in DMA System Bus Mode (DMA_SysBus_Mode). The transmit DMA initiates a data transfer only when sufficient space is available in the MTL transmit queue to accommodate either of these:
- Bytes corresponding to the configured burst (PBL * bus_width/8)
- Remaining bytes in the transmit buffer without EOP
- Number of bytes till EOP The receive DMA initiates a data transfer in these conditions:
- Sufficient data is available in the MTL receive queue to accommodate the configured burst
- EOP (when it is less than the configured burst length) is detected in the receive queue DMA indicates the start address and the number of transfers required to the AHB master interface. When the interface is configured for fixed-length burst, it transfers data by using the best combination of the INCR4, INCR8, or INCR16 and SINGLE transactions. If EOP is reached before the fixed burst ends on the AHB interface, DMA performs dummy transfers to complete the fixed burst. Otherwise, DMA_SysBus_Mode[FB] becomes 0. The DMA transfers the data using undefined length (INCR) and SINGLE transactions. When the AHB interface is configured for address-aligned beats, both DMA engines ensure that the first-burst transfer that AHB initiates is less than or equal to the size of the configured PBL value, and the subsequent beats start at an address aligned to this value. The DMA can only align the address for beats up to size 16 (for PBL > 16) for the AHB interface because it does not support more than INCR16.

#### 76.3.2.2 DMA application data buffer alignment  <sub>(PDF p.3885)</sub>

The transmit and receive data buffers do not have any restrictions on start address alignment. For example, in systems with 32-bit memory, the start address for buffers can be aligned to any of the four bytes. However, the DMA always initiates write transfers with an address aligned to the bus width and dummy data (old data) in the invalid byte lanes. The process of write transfer typically happens during the beginning or end of an Ethernet packet transfer. The software driver must discard the dummy bytes based on the start address of the buffer and size of the packet.

**Table 620. Data buffer alignment examples**

Examples

```text
Buffer read   If the transmit buffer address is FF2h (for a 32-bit data bus) and 15 bytes need to be transferred, the DMA reads
                   five full words from address FF0h. However, when DMA transfers data to the MTL transmit queue, the extra
                   bytes (the first two bytes) are dropped or ignored. Similarly, the last 3 bytes of the last transfer are also ignored.
                   The DMA always ensures that it transfers a full 32-bit data to the MTL transmit queue, unless it is the end of
                   the packet.

Buffer write   If the receive buffer address is FF2h (for a 64-bit data bus) and 16 bytes of a received packet need to be
                   transferred, the DMA writes 3 full words from address FF0h. However, the first 2 bytes of the first transfer and
                   the last 6 bytes of the third transfer have dummy data. The DMA considers the offset address only if it is the first
                   receive buffer of the packet. It ignores the offset address and performs full-word writes for the middle and last
                   receive buffers of the packet.
```

#### 76.3.2.3 DMA buffer size calculations  <sub>(PDF p.3886)</sub>

DMA does not update the size fields in the transmit and receive descriptors. It updates only the status fields (RDES and TDES) of the descriptors. The driver performs the size calculations. The transmit DMA transfers the exact number of bytes (as the buffer size field of TDES2 indicates) to MAC. If a descriptor is marked as first (TDES3[FD] = 1), the DMA marks the first transfer from the buffer as SOP, and if the descriptor is marked as last (TDES3[LD]), the DMA marks the last transfer from that data buffer as EOP to the MTL. The receive DMA transfers data to a buffer until the buffer is full or MTL sends the end of packet. When TDES3[FD] = 1, the amount of valid data in a buffer is accurately indicated by the buffer size fields in DMA Channel 0 Rx Control (DMA_CH0_Rx_Control) minus the data buffer pointer offset. The offset is 0 when the data buffer pointer is aligned to the data bus width. If a descriptor is marked as last, the buffer may not be full (as indicated by DMA_CH0_Rx_Control[RBSZ_13_y] and DMA_CH0_Rx_Control[RBSZ_x_0]). To compute the amount of valid data in this final buffer, the driver must read the packet length (PL fields of RDES3[14:0]) and subtract the sum of the buffer sizes of the preceding buffers in this packet. The receive DMA always transfers the start of the next packet with a new descriptor.

#### 76.3.2.4 DMA arbiter  <sub>(PDF p.3886)</sub>

The arbiter inside the DMA module performs the arbitration between the transmit and receive channel accesses to the AHB master interface. These two types of arbitrations are supported:
- Round-robin: If DMA_Mode[DA] = 0 and both transmit and receive DMAs simultaneously request access, the arbiter allocates the data bus in ratio sets defined in DMA_Mode[PR].
- Fixed-priority: If DMA_Mode[DA] = 1, receive DMA is always prioritized over transmit DMA for data access by default. If DMA_Mode[TXPR] = 1, transmit DMA is prioritized over receive DMA as explained in Table 637.

### 76.3.3 MTL  <sub>(PDF p.3886)</sub>

MTL provides the FIFO memory interface to buffer and regulate the packets between system memory and MAC. It also enables data to be transferred between the system clock and MAC clock domains. The MTL layer has two data paths: transmit path and receive path. MTL communicates with the host through ATI on the transmit path and through ARI on the receive path.

#### 76.3.3.1 Transmit path  <sub>(PDF p.3886)</sub>

The internal DMA:
- Handles all transactions for the transmit path through ATI.
- Pushes the Ethernet packet reads from system memory to the corresponding queue. The Ethernet packet, then, pops out and is transferred to MAC when the queue reaches its threshold (Threshold mode) or if the complete packet is in the queue (Store-and-Forward mode). When EOP is transferred, the status of the transmission is taken from MAC and transferred back to the internal DMA.

##### 76.3.3.1.1 Transmit control word  <sub>(PDF p.3886)</sub>

This control information related to packet transmission is provided as part of the control word through the ATI interface:
- Packet length (if DCB is enabled with WFQ scheduling algorithm)
- CRC pad control
- Source address insertion control
- VLAN insertion and replacement control and VLAN tag for outer and inner VLAN tags
- TCP/IP checksum insertion control
- One-step timestamping control correction
- Transmit timestamp enable

##### 76.3.3.1.2 Transmit operation  <sub>(PDF p.3887)</sub>

These two modes of operation trigger data read towards MAC:
- Threshold (or cut-through) mode: This is the default mode. In this mode, as soon as the number of bytes in the queue crosses the configured threshold level (or when the end of packet is written before the threshold is crossed), the data is ready to be popped out and forwarded to MAC. The threshold level is configured by using MTL_TxQ0_Operation_Mode[TTC].
- Store-and-Forward mode: In this mode, MTL pops the packet out to MAC only when one or more of the following conditions are true: — A complete packet is stored in the queue. — The transmit FIFO becomes almost full. — The ATI watermark becomes low. The watermark becomes low when the requested queue is not spacious enough to accommodate the requested burst length on ATI. Therefore, MTL, when operating in Store-and-Forward mode, allows packet transmission even if the packet length is bigger than the transmit queue size. You can flush the complete content of the transmit queue by writing 1 to MTL_TxQ0_Operation_Mode[FTQ] or MTL_TxQ1_Operation_Mode[FTQ], depending on the queue. Doing so initializes the queue pointers to the default state. The FTQ field returns to 0 by itself. If you write 1 to the FTQ field during a packet transfer from MTL to MAC, MTL stops further transfers because MTL considers the queue to be empty. Therefore, an underflow event occurs at the MAC transmitter.

##### 76.3.3.1.3 Initialization flow  <sub>(PDF p.3887)</sub>

After reset, MTL is ready to manage the data flow between DMA and MAC.
- With single-transmit queue configurations, there are no initialization requirements for enabling MTL.
- With multiple-transmit queue configurations, initialize the queue size for each of the queues by programming MTL_TxQ0_Operation_Mode[TQS] corresponding to a transmit queue. Also, initialize the MAC block. Internal DMA controllers must be individually enabled through their respective CSRs.

#### 76.3.3.2 Receive path  <sub>(PDF p.3887)</sub>

MAC sends packets to the MTL receive module and pushes them into the receive queue. MTL indicates the status (fill level) of the queue to the application or DMA when it crosses the configured receive threshold (MTL_RxQ0_Operation_Mode[RTC]), or when the MTL receive module receives the complete packet in Store-and-Forward mode. MTL also indicates the fill level of the queue so that DMA can initiate preconfigured burst transfers to the AHB interface.

##### 76.3.3.2.1 Receive operation  <sub>(PDF p.3887)</sub>

During a receive operation, MTL is MAC's slave. This is the general sequence of events:
1. When MAC receives a packet, it indicates the availability of receive data.
2. MAC indicates the SOP and EOP delimiters.
3. MTL accepts the data and pushes it into the corresponding receive queue.
4. When MAC transfers EOP to the MTL receive module, MAC also drives the status word that MTL pushes into the corresponding receive queue.
5. MTL takes the data out of the queue and sends it to DMA depending on these modes:
- Threshold mode
- Store-and-Forward mode The sections that follow discuss these modes.

###### 76.3.3.2.1.1 Threshold mode  <sub>(PDF p.3888)</sub>

In Threshold (default) mode, MTL reads the data and indicates its availability to the application or DMA when one of these occurs:
- Data bytes equal to the threshold amount are written to the receive queue (to MTL_RxQ0_Operation_Mode[RTC] and MTL_RxQ1_Operation_Mode[RTC]).
- A full packet of data is received into the queue.

###### 76.3.3.2.1.2 Store-and-Forward mode  <sub>(PDF p.3888)</sub>

In this mode (when MTL_RxQ0_Operation_Mode[RSF] = 1), the initial receive queue locations are reserved for the status words before writing the SOP. A packet is read out only after it is completely written into the receive queue. In this mode, all error packets are dropped (if configured through MTL_RxQ0_Operation_Mode[FEP]) in such a way that only valid packets are read and forwarded to the application.

##### 76.3.3.2.2 Multi-packet receive operation  <sub>(PDF p.3888)</sub>

In Threshold mode, the packet status is available immediately after the packet data. In Store-and-Forward mode, the packet data is available after the packet status. MTL is capable of storing any number of packets in the queue as long as it is not full. If MAC receives a packet when the corresponding receive queue is full, MTL ignores that packet and overflow pulse generates on the corresponding receive queue. In addition, MTL increments the overflow counter in MTL Rx Queue 0 Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt) for the corresponding queue.

##### 76.3.3.2.3 Error handling in receive operation  <sub>(PDF p.3888)</sub>

MTL performs these actions if the MTL receive queue is full before it receives the EOP data from MAC:
1. Declares an overflow
2. Drops the whole packet (including the status word)
3. Increments the overflow counter in DMA (MTL Rx Queue 0 Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt)) This is true even if MTL_RxQ0_Operation_Mode[FEP] is 1. If the start address of such a packet is already transferred to the read controller, the rest of the packet is dropped and a dummy EOP is written to the queue along with the status word with overflow status. The status indicates a partial packet because of overflow. In such packets, the Packet Length field is invalid. If the MTL receive queue is configured to operate in the Store-and-Forward mode and the length of the received packet is more than the queue size, overflow occurs and all such packets are dropped. The MTL receive control logic can filter errors and undersized packets, if enabled by using MTL_RxQ0_Operation_Mode[FEP] and MTL_RxQ0_Operation_Mode[FUP]. If the start address of one such packet is already transferred to the receive queue read controller, the packet is not filtered. The start address of the packet is transferred to the read controller after the packet crosses the receive threshold defined using MTL_RxQ0_Operation_Mode[RTC]. If the MTL receive queue is configured to operate in Store-and-Forward mode, all error packets can be filtered and dropped. For the application or DMA to flush the error packet being read from the queue, it must assert the flush signal. MTL then stops transferring data to the application (DMA). It internally reads the rest of the packet and drops it. MTL then starts transferring the next packet, if it's available.

### 76.3.4 MAC  <sub>(PDF p.3888)</sub>

MAC can support the MII and RMII PHY interface and it consists of:
- MTI
- MRI
- MCI

#### 76.3.4.1 MAC transmission  <sub>(PDF p.3889)</sub>

The MAC transmission process is as follows:
1. The transmission initiates when MTL pushes in data with the SOP signal asserted.
2. After the SOP signal is detected, MAC accepts the data and begins transmitting to RMII or MII.
3. After the EOP signal is transferred to MAC, it performs one of these steps:
- Completes normal packet transmission and sends the transmission status to MTL
- Sends retry requests if a normal collision (in Half-Duplex mode) occurs during transmission, and until one of the following is true: — Packet is successfully transmitted. — Maximum retry requests have expired. When this happens, MAC aborts the packet transmission with "excessive collision transmit" status. MAC accepts and drops all further data until it receives the next SOP. The MTL block must retransmit the same packet from SOP on observing a retry request (in the status) from MAC.
- If any one of the following happens, MAC aborts the packet transmission: — No carrier (Half-Duplex mode) — Loss of carrier (Half-Duplex mode) — Excessive deferral (Half-Duplex mode) — Late collisions (Half-Duplex mode) — Jabber — MAC accepts and drops all further data until it receives the next SOP
4. MAC issues an underflow status if MTL is not able to provide data continuously during transmission. Until the next SOP is received, MAC accepts and drops all further data.
5. During the normal transfer of a packet from MTL, if MAC receives an SOP without getting an EOP for the previous packet, it ignores the SOP and considers the new packet as a continuation of the previous packet.

#### 76.3.4.2 MAC reception  <sub>(PDF p.3889)</sub>

The receive operation initiates as follows:
1. MAC detects a state-of-frame data on RMII or MII.
2. MAC strips the preamble and SFD before processing an Ethernet packet.
3. The MAC AFM:
- Checks the header fields (SA and DA) of an incoming packet for filtering
- Verifies the CRC contained in the packet's FCS field
4. MAC's AFM checks the header fields (SA and DA) of an incoming packet for filtering.
5. FCS verifies the CRC of the received packet.
6. MAC stores the received packet in a shallow buffer until address filtering is performed.
7. AFM drops the packet if it fails the address filter.

### 76.3.5 Interrupts  <sub>(PDF p.3889)</sub>

GMAC supports interrupt coalescing, which reduces the number of interrupts generated by the module and reduces the CPU load. MAC Interrupt Status (MAC_Interrupt_Status) captures various interrupt events. If the interrupt enable field of an interrupt is 1, the corresponding interrupt generates based on the event status in the Status registers. The Interrupt mode (INTM) field decides

whether the interrupt signal is a level signal or pulse signal. See the following table and interrupt map file attached to this document for details.

**Table 621. Interrupt request**

```text
Interrupt request   Interrupt Enable / Mask Register   Interrupt Flag Register

Common interrupt   MAC Interrupt Enable (MAC_Interrupt_Enable)   MAC Interrupt
                                                                                           Status (MAC_Interrupt_Status)

                                  MMC Receive Interrupt   MMC Receive
                                  Mask (MMC_Rx_Interrupt_Mask)   Interrupt (MMC_Rx_Interrupt)

                                  MMC Transmit Interrupt   MMC Transmit
                                  Mask (MMC_Tx_Interrupt_Mask)   Interrupt (MMC_Tx_Interrupt)

                                  MMC FPE Transmit Interrupt   MMC Transmit FPE
                                  Mask (MMC_FPE_Tx_Interrupt_Mask)   Fragment Counter Interrupt
                                                                                           Status (MMC_FPE_Tx_Interrupt)

                                  MMC FPE Receive Interrupt   MMC Receive Packet Assembly
                                  Mask (MMC_FPE_Rx_Interrupt_Mask)   Error Counter Interrupt
                                                                                           Status (MMC_FPE_Rx_Interrupt)

                                  MTL Debus Control (MTL_DBG_CTL)   MTL Debus Status (MTL_DBG_STS)
```

MTL EST Interrupt Enable (MTL_EST_Intr_Enable) MTL EST Status (MTL_EST_Status)

```text
                                  MTL Rx Parser Interrupt Control   MTL Rx Parser Interrupt Control Status
                                  Status (MTL_RXP_Interrupt_Control_Status)   (MTL_RXP_Interrupt_Control_Status)

                                  MTL Queue 0 Interrupt Control   MTL Queue 0 Interrupt Control Status
                                  Status (MTL_Q0_Interrupt_Control_Status)   (MTL_Q0_Interrupt_Control_Status)

                                  MTL Queue 1 Interrupt Control   MTL Queue 1 Interrupt Control Status
                                  Status (MTL_Q1_Interrupt_Control_Status)   (MTL_Q1_Interrupt_Control_Status)

                                  MTL Queue 2 Interrupt Control   MTL Queue 2 Interrupt Control Status
                                  Status (MTL_Q2_Interrupt_Control_Status)   (MTL_Q2_Interrupt_Control_Status)

                                  DMA Channel 0 Interrupt Enable   DMA_CH0_Interrupt_Status
                                  (DMA_CH0_Interrupt_Enable) (transfer complete
                                  interrupts only)

                                  DMA Channel 1 Interrupt Enable   DMA_CH1_Interrupt_Status
                                  (DMA_CH1_Interrupt_Enable) (transfer complete
                                  interrupts only)

                                  DMA Channel 2 Interrupt Enable   DMA_CH2_Interrupt_Status
                                  (DMA_CH2_Interrupt_Enable) (transfer complete
                                  interrupts only)
```

DMA Interrupt Status (DMA_Interrupt_Status) (First level status. Indicates major block event source: DMA channel, MTL or MAC)

MTL Interrupt Status (MTL_Interrupt_Status)

**Table 621. Interrupt request (continued)**

```text
Interrupt request   Interrupt Enable / Mask Register   Interrupt Flag Register
```

(Status summary for MTL block interrupts: Rx Parser, EST, FIFO Debug, Queue 1/Queue 0)

```text
Tx interrupt 0/1/2   DMA Channel 0 Tx Control (DMA_CH0_Tx_Control) DMA Channel 0
                                                                              Status (DMA_CH0_Status)
                                DMA Channel 0 Interrupt
                                Enable (DMA_CH0_Interrupt_Enable)
```

DMA Channel 1 Tx Control (DMA_CH1_Tx_Control) DMA Channel 1 Status (DMA_CH1_Status) DMA Channel 1 Interrupt Enable (DMA_CH1_Interrupt_Enable)

DMA Channel 2 Tx Control (DMA_CH2_Tx_Control) DMA Channel 2 Status (DMA_CH2_Status) DMA Channel 2 Interrupt Enable (DMA_CH2_Interrupt_Enable)

```text
Rx interrupt 0/1/2   DMA Channel 0 Rx Control (DMA_CH0_Rx_Control) DMA Channel 0
                                                                              Status (DMA_CH0_Status)
                                DMA Channel 0 Interrupt
                                Enable (DMA_CH0_Interrupt_Enable)
```

DMA Channel 1 Rx Control (DMA_CH1_Rx_Control) DMA Channel 1 Status (DMA_CH1_Status) DMA Channel 1 Interrupt Enable (DMA_CH1_Interrupt_Enable)

DMA Channel 2 Rx Control (DMA_CH2_Rx_Control) DMA Channel 2 Status (DMA_CH2_Status) DMA Channel 2 Interrupt Enable (DMA_CH2_Interrupt_Enable)

```text
Safety interrupt   MTL ECC Interrupt   MTL ECC Interrupt
                                Enable (MTL_ECC_Interrupt_Enable)   Status (MTL_ECC_Interrupt_Status)
```

MTL Safety Interrupt Status (MTL_Safety_Interrupt_Status)

```text
MTL DPP Control (MTL_DPP_Control)   MAC DPP FSM Interrupt Status
                                                        (MAC_DPP_FSM_Interrupt_Status)
MAC FSM Control (MAC_FSM_Control)
```

These are the interrupt output signals that are synchronous to the CSR clock.
- Sbd_intr_o – common interrupt
- Sbd_perch_tx_intr_o[max_dma_ch] – interrupt per transmit channel
- Sbd_perch_rx_intr_o [max_dma_ch] – interrupt per receive channel

NOTE max_dma_ch = number of transmit/receive queues, which is 3

The sbd_intr_o common interrupt is a level signal. When it is asserted, a corresponding interrupt event source can be found in DMA Interrupt Status (DMA_Interrupt_Status), which is a read-only register that contains the event source fields corresponding to each DMA channel (transmit and receive queue pair), MAC transaction layer, and MAC blocks. You must then read the following registers and look for the fields that are 1:
- MAC Interrupt Status (MAC_Interrupt_Status)

- MTL Interrupt Status (MTL_Interrupt_Status)
- DMA Channel 0 Status (DMA_CH0_Status) The sbd_intr_o interrupt deasserts only when all the enabled interrupt events are clear in their respective status registers, and correspondingly, all the fields in DMA Interrupt Status (DMA_Interrupt_Status) are 0. DMA Channel 0 Status (DMA_CH0_Status) captures all the interrupt events of that transmit DMA and receive DMA channel pair. DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable) contains the corresponding enable fields for each of the interrupt events. These are the two groups of interrupts in the DMA channel:
- Normal—DMA_CH0_Status[NIS] indicates this interrupt, which is used for events that occur during the normal transfer of packets (TI, RI, TBU).
- Abnormal—DMA_CH0_Status[AIS] indicates this interrupt, which is used for error events. Interrupts are not queued. If the same interrupt event occurs again before the driver responds to the previous one, no additional interrupts generate. The common sbd_intr_o output signal asserts for the transfer complete interrupts only when the corresponding interrupts are enabled in DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable). GMAC also supports these per-channel transfer-complete interrupt signals:
- sbd_perch_tx_intr_o[max_dma_ch] (transmit per channel interrupts)
- sbd_perch_rx_intr_o[max_dma_ch] (receive per channel interrupts) The behavior of the RI/TI/sbd_perch_tx_intr_o[]/sbd_perch_rx_intr_o[] changes depends on the configuration specified in DMA_Mode[INTM]. This table explains the transfer complete interrupt behavior.

**Table 622. Transfer complete interrupt behavior**

```text
Interrupt   Behavior of the TI/RI
                Behavior of sbd_perch_tx_intr_o[] and sbd_perch_rx_intr_o[]
mode   interrupts and sbd_intr_o

INTM = 1   DMA_CH0_Status[RI] and
                                                                                                  DMA_CH0_Status[TI] are
                In this mode, these signals indicate the values of the   configured as explained.
                corresponding DMA_CH0_Status[RI] and DMA_CH0_Status[TI] fields when
                DMA_CH0_Status[RI] and DMA_CH0_Status[TI] are 1, respectively.   For any RI/TI events:
                Therefore, they are level signals that you clear by writing 1 to these fields.   • The sbd_intr_o signal
                The signals do not assert when DMA_CH0_Status[RI] or DMA_CH0_Status[TI]   does not assert.
                is 0.
                                                                                                 • DMA_CH0_Status[NIS]
                                                                                                   remains 0.

INTM = 2   In this mode, RI/TI are queued and indicate the values of the corresponding   DMA_CH0_Status[RI]
                DMA_CH0_Status[RI] and DMA_CH0_Status[TI] fields when any of these   and DMA_CH0_Status[TI]
                fields is 1. RI and TI are level signals that you clear by writing 1 to these   become 1 whenever the
                fields. However, the fields become 1 again if another TI/RI event is detected   transfer complete event is
                before DMA_CH0_Status[RI] and DMA_CH0_Status[TI] become 1 for the   detected and are reset
                previous event.   whenever the software driver
                                                                                                  changes them to 0 by
                                                                                                  writing 1. However, if another
                                                                                                  transfer complete event is
                                                                                                  detected before the software
                                                                                                  changes it to 0 (services it),
                                                                                                  GMAC automatically writes
                                                                                                  1 to these fields again. The
```

**Table 622. Transfer complete interrupt behavior (continued)**

generation of the sbd_intr_o signal; however, is not based on DMA_CH0_Status[RI] or DMA_CH0_Status[TI].

## 76.4 Signal descriptions  <sub>(PDF p.3893)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

### 76.4.1 Module signals  <sub>(PDF p.3893)</sub>

This table provides port/signal names and their descriptions. See the IOMUX file attached to this document for details.

**Table 623. Module signals**

```text
Port Name   I/O Description

CLK_TX_I   I   MAC Transmitter Clock.
                                                    The external PHY or PLL provides this transmission clock. This is 312.5 MHz
                                                    in 2.5 Gbps mode, 125 MHz in 1 Gbps mode, 25 MHz in 100 Mbps mode,
                                                    2.5 MHz in 10 Mbps mode. All transmission signals generated by the MAC
                                                    are synchronous to this clock. This clock is required for all PHY interfaces.

CLK_RX_I   I   MAC Receiver Clock.
                                                    The external PHY provides this receive clock for RGMII, GMII, MII, and RMII
                                                    interfaces. This clock is 312.5 MHz in 2.5 Gbps mode, 125 MHz in 1 Gbps
                                                    mode, 25 MHz in 100 Mbps mode, 2.5 MHz in 10 Mbps mode. All RGMII,
                                                    GMII, and MII receive signals received by the MAC are synchronous to this
                                                    clock. This clock input is required for all PHY interfaces.

CLK_RMII_I   I   RMII Clock.
                                                    This is the 50-MHz clock used by the RMII interface. When the RMII
                                                    interface is selected, the CLK_RX_I clock should be 25 or 2.5 MHz and it
                                                    should be derived from this clock.

CLK_PTP_REF_I   I   PTP Reference Clock.
                                                    This reference clock, provided by an external oscillator or a timing source, is
                                                    used for the timestamp logic.

PTP_PPS_O[3:0]   O   Pulse Per Second.
                                                    This signal is high based on the PPS mode selected in the
                                                    MAC_PPS_Control register. When PPS is programmed in Media Clock
                                                    recovery Mode, this port indicates the recovered clock. See the device
                                                    IOMUX sheet for details on the number of these signals available.

MCG_PST_TRIG_I[3:0]   I   Media Clock Generation Trigger Input
                                                    Trigger Input to the DUT to capture presentation time. Based on
                                                    presentation control value of MAC_PPS_Control register, this signal can be
                                                    pulse or level signal. Width of this IO changes with the configured number
```

**Table 623. Module signals (continued)**

```text
Port Name   I/O Description
```

of PPS instances. See the device IOMUX sheet for details on the number of these signals available.

```text
PHY_INTF_SEL_I[2:0]   I   PHY Interface Select.
                                                  This signal selects the PHY interface of the MAC:
                                                    • 000: GMII or MII
                                                    • 001: RGMII
                                                    • 100: RMII
                                                  This signal is sampled only during reset assertion, and it is ignored after that.
                                                  The reset is generated internally in the IP, and it gets activated when either
                                                  the input reset (pwr_on_rst_n) or the software reset is asserted.

PHY_TXEN_O   O   PHY Transmit Data Enable.
                                                  The MAC drives this signal. This signal has multiple functions depending on
                                                  the selected PHY interface as described in the following list:
                                                    • GMII/MII: When high, indicates that valid data is being transmitted on
                                                      the PHY_TXD_O bus. Synchronous to: CLK_TX_I
                                                    • RMII: When high, indicates that valid data is being transmitted on the
                                                      PHY_TXD_O bus. Synchronous to: CLK_RMII_I
                                                    • RGMII: This signal is the control signal (rgmii_tctl) for the Transmit
                                                      data, and it is driven on both edges of the clock. Synchronous to:
                                                      CLK_TX_I, clk_tx_180_i

PHY_TXER_O   O   PHY Transmit Error.
                                                  The MAC drives this signal. It has multiple functions depending on the
                                                  selected PHY interface as described in the following list:
                                                    • GMII: When this signal is high, it indicates a Transmit error or carrier
                                                      extension on the PHY_TXD_O bus. Synchronous to:CLK_TX_I
                                                    • MII, RMII, RGMII: Not used and tied to low. According to the IEEE
                                                      standard, the TX_ER signal (PHY_TXER_O signal in the GMAC) is
                                                      optional in the MII mode. However, if you have enabled the Energy
                                                      Efficient Ethernet feature, the PHY_TXER_O signal is required.

PHY_TXD_O[7:0]   O   PHY Transmit Data.
                                                  This is a group of transmit data signals driven by the MAC. It has multiple
                                                  functions depending on the selected PHY interface as described in the
                                                  following list:
                                                    • GMII: All eight bits provide the GMII transmit data byte. The data is
                                                      valid only when the PHY_TXEN_O and PHY_TXER_O signals are high.
                                                      Synchronous to: CLK_TX_I
```

**Table 623. Module signals (continued)**

```text
Port Name   I/O Description
```

- MII: Bits[3:0] provide the MII transmit data nibble. The data is valid only when the PHY_TXEN_O and PHY_TXER_O signals are high. Synchronous to: CLK_TX_I
- RGMII: Bits[3:0] provide the RGMII transmit data. The data bus changes with both rising and falling edges of the transmit clock (CLK_TX_I). The data is valid only when the PHY_TXEN_O signal is high. Synchronous to: CLK_TX_I and clk_tx_180_i
- RMII: Bits[1:0] provide the RMII transmit data. The data is valid only when the PHY_TXEN_O signal is high. Synchronous to: CLK_RMII_I

```text
PHY_CRS_I   I   PHY CRS.
                                                  This signal is valid only in the GMII or MII mode. The PHY drives this signal
                                                  high when the Transmit or Receive medium is not idle. The PHY drives this
                                                  signal low when both Transmit and Receive mediums are idle. This signal is
                                                  not synchronous to any clock.

PHY_COL_I   I   PHY Collision.
                                                  This signal is valid only in the GMII or MII mode. The PHY drives this
                                                  signal high when a collision is detected on the medium. This signal is not
                                                  synchronous to any clock.

PHY_RXDV_I   I   PHY Receive Data Valid.
                                                  The PHY drives this signal. It has multiple functions depending on the
                                                  selected PHY interface as described in the following list:
                                                    • GMII or MII: Indicates that the data on the PHY_RXD_I bus is valid.
                                                      It remains high continuously from the first recovered byte or nibble of
                                                      the packet through the final recovered byte or nibble of the packet.
                                                      Synchronous to: CLK_RX_I
                                                    • RGMII: This is the Receive control signal that is used to qualify the data
                                                      received PHY_RXD_I. This signal is sampled both edges of the clock.
                                                      Synchronous to: CLK_RX_I, clk_rx_180_i
                                                    • RMII: Contains the crs and data valid information of the Receive
                                                      interface. Synchronous to: CLK_RMII_I

PHY_RXER_I   I   PHY Receive Error.
                                                  The PHY drives this signal. It has multiple functions depending on the
                                                  selected PHY interface as described in the following list:
                                                    • GMII or MII: Indicates an error or carrier extension (in GMII) in the
                                                      received packet the PHY_RXD_I bus. Synchronous to: CLK_RX_I
                                                    • RGMII, RMII: This signal is not used.

PHY_RXD_I[7:0]   I   PHY Receive Data.
```

**Table 623. Module signals (continued)**

```text
Port Name   I/O Description
```

This is a group of data signals received from the PHY. It has multiple functions depending on the selected PHY interface as described in the following list:
- GMII: All eight bits provide the GMII receive data byte. The data is valid only when the PHY_RXDV_I and PHY_RXER_I signals are high. Synchronous to: CLK_RX_I
- MII: Bits [3:0] provide the MII receive data nibble. The data is valid only when the PHY_RXDV_I and PHY_RXER_I signals are high. Synchronous to: CLK_RX_I
- RGMII: Bits [3:0] provide the RGMII receive data. The data bus is sampled with both rising and falling edges of the receive clock (CLK_RX_I). The data is valid only when the PHY_RXDV_I signal is high. Synchronous to: CLK_RX_I, clk_rx_180_i
- RMII: Bits [1:0] provide the RMII receive data. he data is valid only when the PHY_RXDV_I signal is high. Synchronous to: CLK_RMII_I

```text
GMII_MDC_O   O   Management Data Clock.
                                                        The MAC provides timing reference for the GMII_MDI_I and GMII_MDO_O
                                                        signals on GMII or MII through this aperiodic clock. This clock is generated
                                                        from the application clock through a clock divider controlled by CR field of
                                                        MAC_MDIO_Address register.

GMII_MDI_I   I   Management Data In.
                                                        The PHY generates this signal to transfer register data during a read
                                                        operation. This signal is driven synchronously with the GMII_MDC_O clock.

GMII_MDO_O   O   Management Data Out.
                                                        The MAC uses this signal to transfer control and data information to
                                                        the PHY.
```

## 76.5 Using PHY interfaces  <sub>(PDF p.3896)</sub>

This section is Synopsys Proprietary. Used with permission. This module support the following modes:
- RGMII 100/1000 Mbps inerface
- RMII 10/100 Mbps interface
- MII 10/100 Mbps interface Phy_intf_sel input signal decides which mode is selected. Samples the Phy_intf_sel signal at reset. See Signal descriptions for more information. MAC_Configuration[PS] and MAC_Configuration[FES] selects the mode's speed. The module supports the IEEE802.3-2015 specification for MII, RMII specification version 1.2 from RMII consortium, and RGMII specification version 2.6 from HP/Marvell.

NOTE RMII reference clock (50 MHz) can be fed to IP from an external source or internally from PLL on SoC.

The module supports the access of the phy registers through SMA. It is a two wire Station management interface (MIM):
1. MDC
2. MDIO According to IEEE 802.3 specification, maximum operating frequency of MDC is 2.5 Mhz which system clock derives using a divider. MAC_MDIO_Address[CR] programs to generate different MDC clock frequency. SMA supports MDIO clause 45 and clause 22 frame structure per the IEEE802.3 specification. Writing 1 to MAC_MDIO_Address[C45E] enables the clause 45 frame structure. The MII interface reduces the accuracy of the 1588 timestamp if it is overclocked to run at 200 Mbps. This happens because the MAC logic uses the MII interface speed,to adjust or compensate for the timestamps taken at MII, as compared to the time generated in the PTP clock domain as specified in MAC_Configuration[FES].

## 76.7 Packet Filtering  <sub>(PDF p.3899)</sub>

This section and all its sub-sections are Synopsys proprietary. Used with permission.

MAC receiver contains various packet filtering scheme. Figure 455 shows the filtering sequence in their precedence order of received packet.

Receive packet

Ethernet SA or DA filter

Pass Fail Layer 2

VLAN filter

Pass Fail

_[figure labels omitted - see PDF]_

Discard Deliver to the host packet

**Figure 455. Packet filtering sequence**

If you do not enable any of the layer filters, then that filter is bypassed and the subsequent filter is applied. Discard the packet that fails any of the filters. However, you can forward the discarded packet to the host on the basis of the register control.

### 76.7.1 Source address or destination address filtering  <sub>(PDF p.3900)</sub>

The address filtering module of MAC checks the SA and DA fields of each incoming packet. Programming of different types of address filtering is described in the sections that follows.

#### 76.7.1.1 Unicast destination address filtering  <sub>(PDF p.3900)</sub>

MAC supports up to three MAC addresses for unicast perfect filtering. If perfect filtering is selected (MAC_Packet_Filter[HUC] resets), MAC compares all 48 bits of received unicast address with the programmed MAC address for any match. Default MacAddr0 is always enabled. MAC selects the MacAddr1 to MacAddr2 addresses with an individual enable field. Each byte of MacAddr1 to MacAddr2 can be masked when you compare them with corresponding received DA byte by writing 1 to the corresponding Mask byte control field in the register. This enables group address filtering for the DA.

In hash filtering mode (when you write 1 to HUC bit), MAC performs imperfect filtering by using a 64-bit hash table for unicast addresses . For hash filtering, MAC uses the upper 6 bits CRC of the received destination address to index the content of the hash table. A value of 00000 selects bit 0 of selected register, and a value of 11111 selects bit 63 of hash table register. If the value of the corresponding bit (indicated by the 6-bit CRC) is 1, the unicast packet is considered to have passed the hash filter, otherwise, the packet is considered to have failed the hash filter.

#### 76.7.1.2 Multicast destination address filtering  <sub>(PDF p.3901)</sub>

Enable MAC_Packet_Filter[PM] to pass all the multicast packets or disable to do multicast addresses filtering on the basis of MAC_Packet_Filter[HMC]. Compare the multicast address with the configured MAC destination address registers (1–2), also supports the group address filtering. In Hash filtering mode, MAC performs imperfect filtering using a 64-bit hash table. MAC uses the upper 6-bits CRC of received multicast address to index the content of the hash table. A value of 000000 selects bit 0 of selected register and a value of 111111 selects bit 63 of the hash table register. The multicast packet is considered to have passed the hash filter if the value of the corresponding bit is equal to 1. Otherwise, the packet is considered to have failed the hash filter.

#### 76.7.1.3 Hash or perfect address filtering  <sub>(PDF p.3901)</sub>

Configure MAC_Packet_Filter[HPF] to enable or disable the destination address filtering either by hash filter or perfect filter. Also configure MAC_Packet_Filter[HUC] and MAC_Packet_Filter[HMC] to select the hash filtering or perfect filtering for unicast or multicast packet.

#### 76.7.1.4 Broadcast address filtering  <sub>(PDF p.3901)</sub>

MAC does not filter any broadcast packets by default. You must write 1 to MAC_Packet_Filter[DBF] to reject the broadcast packets.

#### 76.7.1.5 Unicast source address filtering  <sub>(PDF p.3901)</sub>

MAC by default compares the source address field with the value configured in the source address registers. Configure bit 30 of MAC address register [1-2] to use it for source address instead of destination address comparison. MAC also supports group filtering with SA. You can filter a group of addresses by masking one or more bytes of the address. MAC drop the packets that fail the SA filter if you write 1 to MAC_Packet_Filter[SAF] field. Otherwise, the result of the SA filter is given as a status bit in the receive status word. When you write 1 to the SAF field, the SA filter and DA filter results ends to decide whether you can forward the packets. This means that the packet is dropped if either filter fails. The packet is forwarded to the application only if the packet passes both filters in-order.

#### 76.7.1.6 Inverse filtering  <sub>(PDF p.3901)</sub>

For DA and SA filtering, you can invert the filter-match result at the final output by writing 1 to the DAIF and SAIF fields of MAC_Packet_Filter register. The DAIF field is applicable for both the unicast and multicast DA packets. The unicast or multicast destination address filter result is inverted in this mode. Similarly, writing 1 to the SAIF field reverses the result of unicast SA filter. Table 627 and Table 628 summarize the DA and SA filtering on the basis of the type of packets received.

**Table 627. Destination address filtering**

```text
Packet type PR   HPF   HUC   DAIF   HMC   PM   DBF   DA filter operation

Broadcast   1   X   X   X   X   X   X   Pass

                0   X   X   X   X   X   0   Pass

                0   X   X   X   X   X   1   Fail
```

**Table 627. Destination address filtering (continued)**

```text
Unicast   1   X   X   X   X   X   X   All packets pass

                0   X   0   0   X   X   X   Pass on perfect or group filter match

                0   X   0   1   X   X   X   Fail on perfect or group filter match

                0   0   1   0   X   X   X   Pass on hash filter match

                0   0   1   1   X   X   X   Fail on hash filter match

                0   1   1   0   X   X   X   Pass on hash or perfect or group filter match

                0   1   1   1   X   X   X   Fail on hash or perfect or group filter match

Multicast   1   X   X   X   X   X   X   Pass all packets

                X   X   X   X   X   1   X   Pass all packets

                0   X   X   0   0   0   X   Pass on perfect or group filter match and drop pause
                                                                             packets if PCF = 0x

                0   0   X   0   1   0   X   Pass on hash filter match and drop pause packets if
                                                                             PCF = 0x

                0   1   X   0   1   0   X   Pass on hash or perfect or group filter match and drop
                                                                             pause packets if PCF = 0x

                0   X   X   1   0   0   X   Fail on perfect or group filter match and drop pause
                                                                             packets if PCF = 0x

                0   0   X   1   1   0   X   Fail on hash filter match and drop pause packets if
                                                                             PCF = 0x

                0   1   X   1   1   0   X   Fail on hash or perfect/group filter match and drop
                                                                             pause packets if PCF = 0x
```

**Table 628. Source address filtering**

```text
Packet
type   PR   SAIF   SAF   SA filter operation

Unicast   1   X   X   Pass all packets.

            0   0   0   Pass status on perfect or group filter match but do not drop packets that fail

            0   1   0   Fail status on perfect or group filter match but do not drop packet

            0   0   1   Pass status on perfect or group filter match and drop packets that fail

            0   1   1   Fail status on perfect or group filter match and drop packets that fail
```

NOTE When you write 1 to the MAC_Packet_Filter[RA] field, all packets are forwarded to the system along with the correct result of the address filtering in the Rx Status.

## 76.9 Multiple channels and queues support  <sub>(PDF p.3925)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. IP support three queues and channel on Tx and Rx paths. Figure 462 shows the architecture of IP with three queues and channel.

```text
                                                                External transmit memory
                                               TSO memory   Q0, Q1, Q2, ...Q7

                                            Transmit DMA CH 0
         AHB or AXI   TSO engine   Transmit   MTL   MAC
           master   COE   transmit   transmit
          interface   engine(s)   queue
                                            Receive DMA CH 0
                                                                                      scheduler
                                             DMA CH0 CSR
```

MTL transmit FIFO controller Transmit DMA CH 1 TSO engine Optional DMA Arbiter

```text
         AHB, AXI,
        APB, or APB3   Receive DMA CH 1   PHY
            slave   interface
                                             DMA CH1 CSR   (RGMll, RMll
          interface
                                                                                                                                 or RevMll)
                                                    ·   MTL receive
                                                    ·   queue arbiter
                                                    ·   MAC
                                                                                                                receive
                                            Transmit DMA CH 7
                                               TSO engine   Select

                                                                     MTL receive FIFO controller
                                            Receive DMA CH 7   (G)MII
                                             DMA CH7 CSR

                                                                                                                 MAC
                                                                                                                 CSR
                                               DMA CSR   MTL CSR
```

EQOS-CORE EQOS-MTL EQOS-DMA

EQOS-AXI or EQOS-AHB

Externai receive memory Q0, Q1, Q2, ... Q7

**Figure 462. Module with multiple channels and queues block diagram**

The above block diagram, support only three queues. IP DMA arbiter support two types of arbitration scheme, fixed priority and weighted round-robin. The DMA arbiter performs the arbitration between the Tx and Rx paths of DMA channels to access descriptors and data buffers. DMA_Mode[DA] specifies the arbitration scheme (fixed or weighted round-robin) between the channel Tx and Rx DMA.

DMA_Mode[TXPR] sets the priority between the corresponding Tx DMA and Rx DMA. Writing 1 to DMA_Mode[PR] specifies the weighted priority between the Tx DMA and Rx DMA in round robin arbitration scheme. Table 637 provides an information about the priority scheme between Tx DMA and Rx DMA.

**Table 637. Priority scheme for Tx DMA and Rx DMA**

Bit 14 Bit 13 Bit 12 Bit 11 Bit 10 Priority schemes

```text
x   x   x   0   1   Rx always has priority over Tx

0   0   0   0   0   Tx and Rx have equal priority. Rx gets the access first on simultaneous requests

0   0   1   0   0   Rx has priority over Tx in ratio 2:1

0   1   0   0   0   Rx has priority over Tx in ratio 3:1

0   1   1   0   0   Rx has priority over Tx in ratio 4:1

1   0   0   0   0   Rx has priority over Tx in ratio 5:1

1   0   1   0   0   Rx has priority over Tx in ratio 6:1

1   1   0   0   0   Rx has priority over Tx in ratio 7:1

1   1   1   0   0   Rx has priority over Tx in ratio 8:1

x   x   x   1   1   Tx always has priority over Rx

0   0   0   1   0   Tx and Rx have equal priority. Tx gets the access first on simultaneous requests

0   0   1   1   0   Tx has priority over Rx in ratio 2:1

0   1   0   1   0   Tx has priority over Rx in ratio 3:1

0   1   1   1   0   Tx has priority over Rx in ratio 4:1

1   0   0   1   0   Tx has priority over Rx in ratio 5:1

1   0   1   1   0   Tx has priority over Rx in ratio 6:1

1   1   0   1   0   Tx has priority over Rx in ratio 7:1

1   1   1   1   0   Tx has priority over Rx in ratio 8:1
```

### 76.9.1 Multiple queues and channels support in the transmit path  <sub>(PDF p.3926)</sub>

IP support three transmit queues and three channels. Fixed priority scheme is the default priority scheme for the DMA channels and channel with highest priority always wins the arbitration when it requests for the bus. Channel 0 is always of lowest priority and channel 1 is always of highest priority. In weighted strict priority (WSP), the weight corresponds to the number of burst transfers given to a channel in one arbitration cycle. Reallocate the unused burst transfers of one or more channels on the basis of the priority. The channel with highest priority receives the unused burst transfer time before it is allocated to a channel with the next highest priority. You can process the next lower priority, when a channel uses the allocated burst transfers. After processing the allocated bandwidth of all the channels that have packets to transmit, allocate any unused burst transfer time to the channel of the highest priority (if required), and then next highest priority (if required), and so on.

In weighted round robin (WRR) priority scheme, program the weight through TCW field of DMA_CH#_Tx_Control register. IN WRR scheme, service all channels in round-robin order according to the weights settings. Table 638 shows that the TCW field of DMA_CH#_Tx_Control register provides the weight for each transmit channel.

**Table 638. Weight for DMA channels**

```text
TCW Field   Transmit Channel Weight

000   1

001   2

010   3

011   4

100   5

101   6

110   7

111   8
```

The configured weights correspond to the number of burst transfers given to a channel in one arbitration cycle. The unused or excess burst transfers are distributed equally to all channels. See Programming guidelines for multi-channel multi-queuing for more information.

### 76.9.2 Multiple queues and channels support in the receive path  <sub>(PDF p.3927)</sub>

IP support three receive channels and three queues. In the receive direction, the MTL Rx controller selects the Rx DMA for which it transfers or reads the data from the receive FIFO memory. This scheduling is based on the programming done in the respective MTL_RxQ[x]_Control register. Each Rx DMA indicates when it is ready to transfer data and the size of the burst-length (number of beats) that it will transfer. The scheduler checks whether sufficient data (of requested burst length) is available to transfer to these DMAs and then selects the receive DMA that is serviced using the programmed priorities. See Programming guidelines for multi-channel multi-queuing for more information.

### 76.9.3 Rx queue to DMA mapping  <sub>(PDF p.3927)</sub>

You can program MTL_RxQ_DMA_Map0 (for queues 0, 1, and 2) to route the packets in the MTL receive queues to any one of the multiple DMA channels. The following types of receive queue to DMA mapping is possible through programming.

#### 76.9.3.1 Static mapping  <sub>(PDF p.3927)</sub>

In this mode, you can connect all the packets of the receive queue to a specific DMA channel. For example, all the packets from the receive queue 0 program MTL_RxQ_DMA_Map0[Q0MDMACH] (bit[3:0]) and MTL_RxQ_DMA_Map0[Q0DDMACH] (bit[7] = 0) to route to a DMA channel. Similarly, packets from other receive queues program register fields corresponding to each queue to route to any DMA channel.

#### 76.9.3.2 Dynamic (per packet) mapping  <sub>(PDF p.3928)</sub>

In this mode, the destination DMA channel of a packet read from a Rx queue is not constant but it is decided independently for each packet. For example, if you write 1 to MTL_RxQ_DMA_Map0[Q1DDMACH], it indicates that the static mapping disables for receive queue 1 and ignores the value in MTL_RxQ_DMA_Map0[Q1MDMACH]. The MAC receiver decides the destination DMA channel for each packet, depending on the following in decreasing order of priority:
1. L3-L4 filter based DMA selection: The TCP/UDP and IP header fields of the received packet are matched against the corresponding values programmed and enabled for comparison in the MAC_L3_L4_Address_Control register. If the match is successful, the DMA channel number programmed in the DMCHN field of the MAC_L3_L4_Address_Control register is selected as the destination DMA channel number, if DMCHEN field of the same register is 1. If none of the L3-L4 registers give a comparison match, then the module proceeds to the next step below.
2. Extended VLAN based DMA selection: Extended routing is applicable only if the VLAN filter has passed. Routing is done only on the basis of the perfect filter result. Each perfect filter has a DMA channel enable and a DMA channel number field which you can program. Routing is applicable for a filter, only if the DMA channel enable field is 1. The frame routes to the smallest matching filter's DMA channel, if it is enabled. If the filter's DMA channel number is not enabled, the frame route to channel 0. For example, if a frame's VLAN tag matches filters 7, 3, and 1, then the MAC checks if DMA channel number of filter 1 is enabled through programming. If yes, the frame route to the programmed value; otherwise it route to DMA. When the inverse filter is enabled; is routed to the least mismatched filter's DMA channel number provided it is enabled. If the DMA Channel enable bit is not set, then the frame routes on the basis of the DA based addressing or to channel 0. If hash filter is also enabled, it is determines the filter result only. Routing will still depends on the enabled perfect filters. Routing based on the VLAN filter will not occur if none of the perfect filters are enabled or if all of them are bypassed. The frame will route via DA based addressing or to channel 0. If all the perfect filters fails and the hash filter has passed, then the VLAN filter result is a pass but routing will be based on DA based addressing or to channel 0. Similar behavior is seen when you enables inverse filtering as well.
3. Ethernet DA-based DMA selection: The DA address of the received packet is compared against the programmed DA values in MAC address registers. If the address matches any of the programmed values, the corresponding DCS field (when enabled) determines the destination DMA channel number. If none of the above operations make a successful match or decision, then the packet routes to the DMA channel 0 by default.

##### 76.9.3.2.1 Broadcast/multicast packet duplication  <sub>(PDF p.3928)</sub>

This feature provides a mechanism to send the received broadcast or multicast packets to multiple DMA channels. MAC_Address0_High[DCS] and other optional MAC_Address(#i)_High (i=1 to 2) registers determines the DMA channel number to which the received packet (that matches the MAC address present in that register) must route. DMA channel routing mechanisms such as extended VLAN, or L3-L4 based routing does not support the packet duplication. The packet duplication feature is supported only on the highest MTL queue configured. Therefore, you must program MAC_RxQ_Ctrl1[MCBCQ] to the highest RxQ present in the configuration for the packet duplication for broadcast or multicast packets.

### 76.9.4 Selection of tag priorities assigned to receive queues  <sub>(PDF p.3928)</sub>

Program the PSRQ field in the corresponding MAC_RxQ_Ctrl2 to assign the VLAN tag priorities to receive queues. The bit corresponding to the VLAN tag priority can be set in the PSRQ field for assigning that priority to the receive queue. For example, if you want to assign VLAN tag priority of 3 to receive queue 0, write 1 to bit [3] in PSRQ field of MAC_RxQ_Ctrl2. The VLAN tag priority assigned to particular receive queue must be unique, that is, you cannot assign more than one receive queue to the same VLAN tag priority. However, more than one VLAN tag priorities can be assigned to same receive queue. The settings in the PSRQ field is used for VLAN tagged receive packet routing to receive queues as well as for PFC based transit flow control. The received VLAN tagged receive packet route to receive queue that has the VLAN tag priority match. In PFC based transit flow control, PSRQ field corresponding to a particular receive queue enables VLAN tag priorities in the PFC packet transmitted when corresponding receive queue reach the threshold level.

### 76.9.5 Receive side routing from MAC to queues  <sub>(PDF p.3929)</sub>

IP supports receive side routing from MAC to queues. MAC route the receive packets to the receive queues on the basis of the these packet types in that order
- Unicast/Multicast destination address packets that fail the destination address filter
- Multicast/Broadcast destination address packets that pass the destination address filter
- VLAN tag priority field in VLAN tagged AV data packets
- AV control packets
- VLAN tagged IEEE 1588 PTP over Ethernet packets
- Untagged IEEE1588 PTP over Ethernet packets
- VLAN tag priority field in VLAN tagged packets
- Untagged packets You can route the outer C-VLAN tagged AV data receive packets on the basis of the priorities assigned to receive queues through PSRQ field in the corresponding MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 and the corresponding receive queue is enabled for AV through RXQ#EN field in MAC_RxQ_Ctrl0. These packets may be single VLAN tagged with C-VLAN type or double VLAN tagged with outer VLAN tag of C-VLAN type when double VLAN feature enables (MAC_VLAN_Tag_Ctrl[EDVLP] = 1) with an inner C-VLAN tagged or inner S-VLAN tagged when SVLAN processing is enabled (MAC_VLAN_Tag_Ctrl[ESVL] = 1). This type of Rx packet routing is available when you select the AV feature and multiple receive queues in the configuration. You can route the AV control receive packets on the basis of the receive queue number specified in MAC_RxQ_Ctrl1[AVCPQ] and the corresponding receive queue is enabled for AV through RXQ#EN field in MAC_RxQ_Ctrl0. These packets may be single VLAN tagged with C-VLAN type or double VLAN tagged with outer VLAN tag of C-VLAN type when double VLAN feature is enabled (MAC_VLAN_Tag_Ctrl[EDVLP] = 1) with inner C-VLAN tagged or inner S-VLAN tagged when SVLAN processing is enabled (MAC_VLAN_Tag_Ctrl[ESVL] = 1). This type of receive packet routing is available when you select the AV feature and multiple receive queues in the configuration. You can route the VLAN tagged receive packets on the basis of the priorities assigned to receive queues through PSRQ field in corresponding MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 and RXQ#EN field in MAC_RxQ_Ctrl0 enables the corresponding receive queue for DCB/generic. This type of receive packet routing is available when you select the multiple receive queues in the configuration. You can route the untagged IEEE 1588 PTP over Ethernet receive packets on the basis of the receive queue number specified in MAC_RxQ_Ctrl1[PTPQ] and the corresponding receive queue is enabled through RXQ#EN field in MAC_RxQ_Ctrl0. Also, you can route the VLAN tagged IEEE 1588 PTP over Ethernet receive packets on the basis of the priorities assigned to receive queues through PSRQ field in corresponding MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 or the receive queue number specified in the MAC_RxQ_Ctrl1[PTPQ] and RXQ#EN field in MAC_RxQ_Ctrl0 register enables the corresponding Rx queue. Programming MAC_RxQ_Ctrl1[TPQC] determines this. This type of receive packet routing is available when IEEE 1588 timestamp feature supports and the multiple receive queues are selected in the configuration. The VLAN tagged IEEE 1588 PTP over Ethernet receive packets are detected only when you disables 802.1AS mode (MAC_Timestamp_Control[AV8021ASMEN] = 0), otherwise this type of receive packets are routed as generic VLAN tagged Rx packets. You can route the multicast or broadcast destination address receive packets that passes the destination address filter on the basis of the receive queue number specified in MAC_RxQ_Ctrl1[MCBCQ]the MCBCQ field of MAC_RxQ_Ctrl1 register when enabled through MAC_RxQ_Ctrl1[MCBCQEN] and the corresponding receive queue is enabled through RXQ#EN field in MAC_RxQ_Ctrl0. This type of Rx packet routing is available when you select the multiple receive queues in the configuration. You can route the untagged receive packets on the basis of the receive queue number specified in MAC_RxQ_Ctrl1[UPQ] and RXQ#EN field in MAC_RxQ_Ctrl0 enables the corresponding receive queue. This type of receive packet routing is available when you select the multiple receive queues in the configuration. The unicast destination address receive packets that fail the destination address filter can be routed based on the receive queue number specified in MAC_RxQ_Ctrl4[UFFQ] when enabled through MAC_RxQ_Ctrl4[UFFQE]UFFQE, MAC_Packet_Filter[RA] = 1 and the corresponding receive queue is enabled through RXQ#EN field in MAC_RxQ_Ctrl0. This type of receive packet routing is available when you select the multiple receive queues in the configuration.

You can route the multicast destination address receive packets that fails the destination address filter on the basis of the receive queue number specified in MAC_RxQ_Ctrl4[MFFQ] when MAC_RxQ_Ctrl4[MFFQE] enables it. MAC_Packet_Filter[RA] = 1 and RXQ#EN field in MAC_RxQ_Ctrl0 enables the corresponding receive queue. This type of receive packet routing is available when you select the multiple receive queues in the configuration. The receive packet will route through the receive queue 0, if it is not classified in any of the defined packet type for routing.

### 76.9.6 Receive side arbitration between DMA and MTL  <sub>(PDF p.3930)</sub>

IP controller supports receive side arbitration between DMA and MTL. After the current packet processing completes, the DMA channel controller fetches the next descriptor and after the descriptor fetching completes, the DMA channel controller evaluates the amount of data to transfer to the Rx buffer on the basis of the programmed PBL and receive buffer length. Accordingly, it requests the MTL to transfer the data. After servicing the current request, the MTL receive queue arbitration scheme selects receive queue on the basis of the arbitration scheme (MTL_Operation_Mode[RAA]) and the weights programmed in queue <n> receive control register. The arbitration is done among queues for which DMA is ready to service. After the receive queue is selected, PBL amount of data is read out from that queue and route to the receive DMA channel on the basis of the receive channel selection criteria. The arbitration occur after every PBL data transfer completes and descriptors are ready for processing from at least one DMA channel.

### 76.9.7 Transit side arbitration between DMA and MTL  <sub>(PDF p.3930)</sub>

IP supports transit side arbitration between DMA and MTL. Transit DMA channels and transit queues are always mapped directly because the number of transit DMA channels are always equal to the number of transit queues in MTL. For instance, each transit DMA pushes data into its respective transit queue assigned to it. The data inside each transit queue is stored in packets. Therefore, if two DMAs are allowed to transfer data into the same queue, when a transit DMA starts a packet transfer, the other DMA cannot transfer data unless the previous packet is completely pushed-in. This means that the second DMA remains idle until the first packet is transferred. Hence, each DMA is always connected directly to its corresponding transit queue.

### 76.9.10 Queue modes  <sub>(PDF p.3931)</sub>

Transit and receive queues both handles the AV traffic. Queueing is based on WRR (Weighted round robin) or WSP (Weighted strict priority) algorithm for generic traffic. It is based on CBS (Credit Base Shaper) and SP (Strict Priority) algorithm for AV traffic. The receive queue is configured for generic or AV based routing, which depends on the RXQ#EN field of corresponding queue. Queueing is done on the basis of the VLAN tag priority. The VLAN tag priority must match the PSRQ field of MAC_RxQ_Ctrl2. The receive packets can route to a particular DMA channel on the basis of the DCS field of perfectly-matched MAC address register. By default, the untagged packets in a generic traffic route to the receive queue specified in MAC_RxQ_Ctrl1[UPQ]. Queue 0 is the default value of MAC_RxQ_Ctrl1[UPQ]. You can override the default value with any other value, for the MAC_RxQ_Ctrl1[UPQ]. The AV control packets (tagged or untagged) route on the basis of MAC_RxQ_Ctrl1[AVCPQ]. The PTP over Ethernet packets route on the basis of MAC_RxQ_Ctrl1[PTPQ].

### 76.9.11 Queue priorities  <sub>(PDF p.3931)</sub>

You can program the priority of an receive queue in the corresponding field of MAC_RxQ_Ctrl2. Also, you must program the AV queue (high priority) as an higher priority than the best-effort queue (low priority).

## 76.10 TCP/IP Offloading Features  <sub>(PDF p.3953)</sub>

This section and all other sections, along with respective sub-sections are Synopsys Proprietary. Used with permission.

### 76.10.1 Transmit Checksum Offload Engine  <sub>(PDF p.3953)</sub>

The MAC has a Checksum Offload Engine (COE) to support checksum calculation and insertion in the Transmit path, using which, the software can offload the task of checksum insertion to the hardware. In the transmit path MAC calculates the checksum and inserts it in the Tx packet. This feature helps in reducing the load on the software and can improve the overall throughput of the system. This feature is supported for only Q0 queue. The checksum offload engine module supports two types of checksum calculation and insertion. The checksum engine can be controlled for each packet by setting the CIC bits (TDES3 Bits[17:16]).

Note: The checksum for TCP, UDP, or ICMP is calculated over a complete packet, and then inserted into its corresponding header field. Because of this requirement, when this function is enabled, the Tx FIFO automatically operates in the store-and-forward mode even if IP is configured for Threshold (cut-through) mode.

#### 76.10.1.1 IP Header Checksum Engine  <sub>(PDF p.3954)</sub>

In IPv4 datagrams, the integrity of the header fields is indicated by the 16-bit Header Checksum field (the eleventh and twelfth bytes of the IPv4 datagram). The COE detects an IPv4 datagram when the Type field of Ethernet packet has the value 0x0800 and the Version field of IP datagram has the value 0x4. The checksum field of the input packet is ignored during calculation and replaced with the calculated value.

NOTE IPv6 headers do not have a checksum field. Therefore, the COE does not modify the IPv6 header fields.

The result of this IP header checksum calculation is indicated by the IP Header Error status bit in the Transmit status (Bit 0 in Table 19-12 on page 1330). This status bit is set whenever the values of the Ethernet Type field and the Version field of IP header are not consistent, or when the Ethernet packet does not have enough data, as indicated by the IP header Length field. In other words, this bit is set when an IP header error is asserted under the following circumstances:
- For IPv4 datagrams: — The received Ethernet type is 0x0800, but the Version field of IP header is not equal to 0x4. — The IPv4 Header Length field indicates a value less than 0x5 (20 bytes). — The total packet length is less than the value given in the IPv4 Header Length field.
- For IPv6 datagrams: — The Ethernet type is 0x86dd but the IP header Version field is not equal to 0x6. — The packet ends before the IPv6 header (40 bytes) or extension header (as given in the corresponding Header Length field in an extension header) is completely received.

#### 76.10.1.2 TCP/UDP/ICMP Checksum Engine  <sub>(PDF p.3954)</sub>

The TCP/UDP/ICMP Checksum Engine processes the IPv4 or IPv6 header (including extension headers) and determines whether the encapsulated payload is TCP, UDP, or ICMP. The checksum is calculated for the TCP, UDP, or ICMP payload and inserted into its corresponding field in the header. The Tx COE can work in the following two modes:
- The TCP, UDP, or ICMPv6 pseudo-header is not included in the checksum calculation and is assumed to be present in the Checksum field of the input packet. This engine includes the Checksum field in the checksum calculation, and then replaces the Checksum field with the final calculated checksum.
- The engine ignores the Checksum field, includes the TCP, UDP, or ICMPv6 pseudo-header data into the checksum calculation, and overwrites the checksum field with the final calculated value.

NOTE For ICMP-over-IPv4 packets, the Checksum field in the ICMP packet must always be 16'h0000 in both modes, because pseudo-headers are not defined for such packets. If it does not equal 16’h0000, an incorrect checksum may be inserted into the packet.

The result of this operation is indicated by the Payload Checksum Error status bit in the Transmit Status vector (Bit 12 in Table 19-3 on page 1324). This engine sets the Payload Checksum Error status bit when it detects that the packet has been forwarded to the MAC Transmitter engine in the store-and-forward mode without the end of packet (EOP) being written to the FIFO, or when the packet ends before the number of bytes indicated by the Payload Length field in the IP Header is received. When the packet is longer than the indicated payload length, the COE ignores them as stuff bytes, and no error is reported. When this engine detects the first type of error, it does not modify the TCP, UDP, or ICMP header. For the second error type, it still inserts the calculated checksum into the corresponding header field. Following table describes the functions supported by Transmit Checksum Offload engine based on the packet type. When the MAC does not insert the checksum, it is indicated as "No" in the table.

NOTE You should not enable checksum insertion for IPv4 or IPv6 packets that are greater than the frame size constraint specified in Description of Transmit Checksum Offload Engine because it may result in incorrect checksum insertion or unexpected behavior.

**Table 653. Transmit Checksum Offload Engine Functions for Different Packet Types**

```text
                                                                       Hardware IP   Hardware TCP/
Packet Type   headerchecksum insertion   UDPchecksum insertion

Non-IPv4 or IPv6 packet   No   No

IPv4 packet is greater than 1,522 bytes (2,000 bytes when   Yes   Yes
IEEE 802.3ad Support for 2K Packets is enabled in MAC) but
less than or equal to the frame size constraint specified in
Transmit Checksum Offload Engine.

IPv6 packet is greater than 1,522 bytes (2,000 bytes when   Not Applicable   Yes
IEEE 802.3ad Support for 2K Packets is enabled in MAC) but
less than or equal to the frame size constraint specified in
Transmit Checksum Offload Engine.

IPv4 with TCP, UDP, or ICMP   Yes   Yes

IPv4 packet has IP options (IP header is longer than 20 bytes) Yes   Yes

Packet is an IPv4 fragment   Yes   No

IPv6 packet with the following next header fields in main or   • Not Applicable   • Yes
extension headers:
                                                                         • Not Applicable   • No
  • Hop-by-hop options (in IPv6 main header)
                                                                         • Not Applicable   • Yes
  • Hop-by-hop options (in IPv6 extension header)
                                                                         • Not Applicable   • No
  • Destinations options
                                                                         • Not Applicable   • No
  • Routing (with segment left 0)
                                                                         • Not Applicable   • Yes
  • Routing (with segment left > 0)
                                                                         • Not Applicable   • No
  • TCP, UDP, or ICMP
                                                                         • Not Applicable   • No
  • Authentication
  • Any other next header field in main or extension headers

IPv4 packet has TCP header with Options fields   Yes   Yes

IPv4 Tunnels:   • Yes (IPv4 tunnel header)   • No
  • IPv4 packet in an IPv4 tunnel   • Yes (IPv4 tunnel header)   • No
  • IPv6 packet in an IPv4 tunnel

IPv6 Tunnels:   • Not applicable   • No
  • IPv4 packet in an IPv6 tunnel   • Not applicable   • No
  • IPv6 packet in an IPv6 tunnel
```

**Table 653. Transmit Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                     Hardware IP   Hardware TCP/
Packet Type   headerchecksum insertion   UDPchecksum insertion

IPv4 packet has 802.3ac tag (with C-VLAN Tag or S-VLAN Tag Yes   Yes
when enabled).

IPv6 packet has 802.3ac tag (with C-VLAN Tag or S-VLAN Tag Not applicable   Yes
when enabled).

IPv4 frames with security features (such as encapsulated   Yes   No
security payload)

IPv6 frames with security features (such as encapsulated   Not applicable   No
security payload)
```

### 76.10.2 Receive Checksum Offload Engine  <sub>(PDF p.3956)</sub>

IP provides the Checksum Offload Engine that is used to detect any error in an IPv4 or IPv6 packet in the receive path. The MAC verifies the checksum field of the received packet with the internally calculated checksum and provides the status. The Receive Checksum Offload engine is used to detect errors in IP packets by calculating the header checksum and further matching it with the received header checksum. This engine also identifies a TCP, UDP, or ICMP payload in received IP packets and calculates the checksum of such payloads appropriately. Here, both IPv4 and IPv6 packet in the received Ethernet packets are detected and processed for data integrity. The MAC receiver identifies IPv4 or IPv6 packets by checking for value 0x0800 or 0x86DD, respectively, in the Type field of the received Ethernet packet. This identification is applicable to single VLAN-tagged packets. It is also applicable to double VLAN-tagged packets when the Enable Double VLAN Processing option is selected and the EDVLP bit of the MAC_VLAN_Tag register is set. The Rx COE calculates the IPv4 header checksums and checks that they match the received IPv4 header checksums. The result of this operation (pass or fail) is given to the RFC module for insertion into the receive status word. The IP Header Error bit is set for any mismatch between the indicated payload type (Ethernet Type field) and the IP header version, or when the received packet does not have enough bytes, as indicated by the Length field of the IPv4 header (or when fewer than 20 bytes are available in an IPv4 or IPv6 header). This engine also identifies a TCP, UDP, or ICMP payload in the received IP datagrams (IPv4 or IPv6) and calculates the checksum of such payloads properly, as defined in the TCP, UDP, or ICMP specifications. This engine includes the TCP, UDP, or ICMPv6 pseudo-header bytes for checksum calculation and checks whether the received checksum field matches the calculated value. The result of this operation is given as a Payload Checksum Error bit in the receive status word. This status bit is also set if the length of the TCP, UDP, or ICMP payload does not match the expected payload length given in the IP header. Following table describes the functions supported by the Rx COE based on the packet type. When the payload of an IP packet is not processed (indicated as "No" in the table), the information (whether the checksum engine is bypassed or not) is given in the receive status.

NOTE The MAC does not append any payload checksum bytes to the received Ethernet packets.

**Table 654. Receive Checksum Offload Engine Functions for Different Packet Types**

```text
                                                                                           Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking

Non-IPv4 or IPv6   No   No
```

**Table 654. Receive Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                                      Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking

IPv4 packet is greater than 1,522   Yes   Yes
bytes (2,000 bytes when IEEE
802.3ad Support for 2K Packets is
enabled in the MAC)

IPv6 packet is greater than 1,522   Not Applicable   Yes
bytes (2,000 bytes when IEEE
802.3ad Support for 2K Packets is
enabled in the MAC)

IPv4 with TCP, UDP, or ICMP   Yes   Yes

IPv4 header's protocol field contains   Yes   No
a protocol other than TCP, UDP,
or ICMP

IPv4 packet has IP options (IP header Yes   Yes
is longer than 20 bytes)

Packet is an IPv4 fragment   Yes   No

IPv6 packet with the following   • Not Applicable   • Yes
next header fields in main or
                                          • Not Applicable   • No
extension headers:
                                          • Not Applicable   • Yes
  • Hop-by-hop options (in IPv6
    main header)   • Not Applicable   • Yes

  • Hop-by-hop options (in IPv6   • Not Applicable   • No
    extension header)   • Not Applicable   • Yes
  • Destinations options   • Not Applicable   • No
  • Routing (with segment left 0)
  • Routing (with segment left > 0)
  • TCP, UDP, or ICMP
  • Any other next header field in
    main or extension headers

IPv4 packet has TCP header with   Yes   Yes
Options fields

IPv4 Tunnels:   • Yes (IPv4 tunnel header)   • No
  • IPv4 packet in an IPv4 tunnel   • Yes (IPv4 tunnel header)   • No
  • IPv6 packet in an IPv4 tunnel

IPv4 Tunnels:   • Not Applicable   • No
                                          • Not Applicable   • No
```

**Table 654. Receive Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                                          Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking
```

- IPv4 packet in an IPv6 tunnel
- IPv6 packet in an IPv6 tunnel

```text
IPv4 packet has 802.3ac tag (with   Yes   Yes
C-VLAN Tag or S-VLAN Tag
when enabled)

IPv6 packet has 802.3ac tag (with   Not Applicable   Yes
C-VLAN Tag or S-VLAN Tag
when enabled)

IPv4 frames with security   Yes   No
features (such as encapsulated
security payload)

IPv6 frames with security   Not Applicable   No
features (such as encapsulated
security payload)
```

Set the IPC bit of the MAC_Configuration register for enabling Receive Checksum offload.

### 76.10.3 Header payload split  <sub>(PDF p.3958)</sub>

MAC is capable of identifying the boundary between header and payload of the received packet and store them into separate buffers. The MAC supports multiple methods and packet types for header-payload splitting. This is controlled by the setting the SPLM field in MAC_Ext1_cfg register.

### 76.10.4 IPv4 ARP offload engine  <sub>(PDF p.3958)</sub>

MAC supports the Address Recognition Protocol (ARP) Offload for IPv4 packets. This feature allows the processing of the IPv4 ARP request packet in the receive path and generating corresponding ARP response packet in the transmit path. MAC generates the ARP reply packets for appropriate ARP request packets. The ARP packet for IPv4 is L2 layer packet with Length/Type of 0x0806.

NOTE When the received ARP request is less than 64 bytes packet length, MAC does not send a ARP response. It is treated as normal packet and forwarded to the application based on the MAC filter settings.

## 76.11 MAC Management Counters  <sub>(PDF p.3958)</sub>

This section is Synopsys Proprietary. Used with permission. IP supports storing the statistics about the received and transmitted packets in registers that are accessible through the application/software. The MMC module maintains a set of registers for gathering statistics on the received and transmitted packets. The MMC counters are free running. For MMC register details, see registers "MMC_Control" to "MMC_Rx_FPE_Fragment_Cntr" in GMAC register descriptions.

## 76.12 Flow Control  <sub>(PDF p.3958)</sub>

This section and its sub-sections are Synopsys Proprietary. Used with permission.

### 76.12.1 Transmit Flow Control  <sub>(PDF p.3959)</sub>

The Transmit Flow Control involves transmitting Pause packets in full-duplex mode and backpressure in half-duplex mode to control the flow of packets from the remote end.

#### 76.12.1.1 Flow control in Full duplex mode  <sub>(PDF p.3959)</sub>

IP supports the IEEE802.3x Pause Packets. Pause packet structure is shown in the following table.

**Table 655. Pause Packet Fields**

```text
Field   Description

DA   Contains the special multicast address

SA   Contains the MAC address 0

Type   Contains 8808

MAC Control opcode   Contains 0001 for IEEE 802.3x Pause Control packets; 0101 for PFC packets

PT   Contains Pause time specified in the PT field of the MAC_Q#_Tx_Flow_Ctrl register
```

#### 76.12.1.2 Pause Packet Control  <sub>(PDF p.3959)</sub>

When the FCB bit is set, the MAC generates and transmits a single Pause packet. If the FCB bit is set again after the Pause packet transmission is complete, the MAC sends another Pause packet irrespective of whether the pause time is complete or not. To extend the pause or terminate the pause prior to the time specified in the previously-transmitted Pause packet, the application should program the Pause Time register with appropriate value and then again set the FCB bit.

#### 76.12.1.3 Flow Control in Half-Duplex Mode  <sub>(PDF p.3959)</sub>

In half-duplex mode, the MAC uses the deferral mechanism for the flow control (backpressure). When the application requests to stop receiving packets, the MAC sends a JAM pattern of 32 bytes when it senses a packet reception, provided the transmit flow control is enabled. This results in a collision and the remote station backs off. If the application requests a packet to be transmitted, it is scheduled and transmitted even when the backpressure is activated. If the backpressure is kept activated for a long time (and more than 16 consecutive collision events occur), the remote stations abort the transmission because of excessive collisions. Following table describes the flow control in the Tx path for Queue 0 based on the setting of the following bits:
- EHFC bit of MTL_RxQ0_Operation_Mode register
- TFE bit of MAC_Q0_Tx_Flow_Ctrl register
- DM bit of MAC_Configuration register Flow control is similar for all queues.

**Table 656. Tx MAC Flow Control**

```text
EHF
C   TFE   DM   Description

x   0   x   The MAC transmitter does not perform the flow control or backpressure operation.

0   1   0   The MAC transmitter performs back-pressure when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                        sideband signal sbd_flowctrl_i is 1.
```

**Table 656. Tx MAC Flow Control (continued)**

```text
EHF
C   TFE   DM   Description

1   1   0   The MAC transmitter performs back-pressure when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                         sideband signal sbd_flowctrl_i is 1. In addition, the MAC Tx performs back-pressure when Rx Queue level
                         crosses the threshold set by Bits[10:8] of MTL_RxQ0_Operation_Mode register.

0   1   1   The MAC transmitter sends the Pause packet when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                         sideband signal sbd_flowctrl_i is 1.

1   1   1   The MAC transmitter sends the Pause packet when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                         sideband signal sbd_flowctrl_i is 1. In addition, the MAC Tx sends a Pause packet when Rx Queue level
                         crosses the threshold set by Bits[10:8] of MTL_RxQ0_Operation_Mode register.
```

#### 76.12.1.4 Enabling Transmit Flow Control  <sub>(PDF p.3960)</sub>

To independently enable Transmit Flow Control for each Tx queue, set the TFE bit in the MAC_Q#_Tx_Flow_Ctrl register.

### 76.12.2 Receive Flow Control  <sub>(PDF p.3960)</sub>

In the Receive path, the Flow Control is functional only in the full-duplex mode. If any Pause packet is received in the half-duplex mode, the packet is considered as a normal control packet.

NOTE Receive pause packets should have a frame size of 64 bytes.

The Receive Flow Control is implemented by the MAC based on the bit value of the respective register, and the destination address and different fields of the received packet. Following table describes the flow control in the Rx path based on the setting of the following bits:
- RFE bit of MAC_Rx_Flow_Ctrl register
- DM bit of MAC_Configuration register

**Table 657. Rx MAC Flow Control**

```text
RFE   DM   Description

0   x   The MAC receiver does not detect the received Pause packets.

1   0   The MAC receiver does not detect the received Pause packets but recognizes such packets as
                        Control packets.

1   1   The MAC receiver detects or processes the Pause packets and responds to such packets by stopping the
                        MAC transmitter.
```

#### 76.12.2.1 Enabling Receive Flow Control  <sub>(PDF p.3960)</sub>

To enable Pause Flow Control, set the RFE bit in the MAC_Rx_Flow_Ctrl register.

## 76.13 Loopback Mode  <sub>(PDF p.3960)</sub>

This section is Synopsys Proprietary. Used with permission. The MAC supports Loopback of transmitted packets to its receiver.

The following are some guidelines for using the loopback mode:
- Enable loopback only with the full-duplex mode. In half-duplex mode, the carrier sense signal (crs) or collision (col) signal inputs get sampled which may result into issues such as packet dropping.
- If the loopback mode is enabled without connecting a PHY chip (for example, in FPGA setup), you should externally generate the Tx and Rx clocks and provide these clocks to the MAC.
- Do not loop back big packets. Big packets (>1522 bytes) may get corrupted in the loopback FIFO. To enable this feature, program the LM bit of the MAC_Configuration register. You can enable loopback for all PHY interfaces. The data is always looped back through internal asynchronous FIFO on to the internal Receive MII or GMII interface, irrespective of which PHY interface is selected. The loopback data is also passed through the corresponding transmit PHY interface block, on to the Ethernet line.

## 76.15 Descriptors  <sub>(PDF p.3964)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

### 76.15.1 Overview  <sub>(PDF p.3965)</sub>

The DMA in the Ethernet subsystem transfers data based on a linked list of descriptors. The application creates the descriptors in the system memory. The module supports the following two types of descriptors:
- Normal Descriptor: Normal descriptors are used for packet data and to provide control information applicable to the packets to be transmitted.
- Context Descriptor: Context descriptors are used to provide control information applicable to the packet to be transmitted. Each normal descriptor contains two buffers and two address pointers. These buffers enable the adapter port to be compatible with various types of memory management schemes.

NOTE There is no limit for the number of descriptors that can be used for a single packet.

### 76.15.2 Descriptor Structure  <sub>(PDF p.3965)</sub>

The module supports the ring structure for DMA descriptor as shown in the following figure.

Ring structure

Buffer 1 Descriptor 0 Buffer 2

Buffer 1 Descriptor 1 Buffer 2

Buffer 1 Descriptor 2 Buffer 2

Buffer 1 Descriptor n Buffer 2

**Figure 477. Descriptor Ring Structure**

In Ring structure, descriptors are separated by the Word, DWord, or LWord number programmed in the DSL field of the DMA_CH#_Control register. The application needs to program the total ring length, that is, the total number of descriptors in ring span in the following registers of a DMA channel:
- Transmit Descriptor Ring Length Register (DMA_CH#_TxDesc_Ring_Length)
- Receive Descriptor Ring Length Register (DMA_CH#_RxDesc_Ring_Length) The Descriptor Tail Pointer Register contains the pointer to the descriptor address (N). The base address and the current descriptor pointer decide the address of the current descriptor that the DMA can process. The descriptors up to one location less than the one indicated by the descriptor tail pointer (N – 1) are owned by the DMA. The DMA continues to process the descriptors until the following condition occurs: Current Descriptor Pointer == Descriptor Tail Pointer; The DMA goes into the Suspend mode when this condition occurs. The application must perform a write to the Descriptor Tail pointer register and update the tail pointer so that the following condition is true:

Current Descriptor Pointer < Descriptor Tail Pointer; The DMA automatically wraps around the base address when the end of ring is reached, as shown in the following figure.

Descriptor base address

Current descriptor pointer

Wrap around the base address

(number of descriptors = 10) Descriptor ring length to start the ring

Last descriptor that DMA owns Descriptor tail pointer

```text
Application owns   DMA owns
```

**Figure 478. DMA Descriptor Ring**

For descriptors owned by the application, the OWN bit of DES3 is reset to 0. For descriptors owned by the DMA, the OWN bit is set to 1. If the application has only one descriptor in the beginning, the application sets the last descriptor address (tail pointer) to Descriptor Base Address + 1. The DMA processes the first descriptor and then waits for the application to advance the tail pointer.

### 76.15.3 Transmit Descriptor  <sub>(PDF p.3966)</sub>

The DMA in the module requires at least one descriptor for a transmit packet. In addition to two buffers, two byte-count buffers, and two address pointers, the transmit descriptor has control fields which can be used to control the MAC operation on per-transmit packet basis. The Transmit Normal descriptor has two formats: Read format and Write-Back format

NOTE TSO Split header is not supported.

Software must not write same tail pointer addresses when DMA is in Suspended state before setting new descriptor(s) for further processing.

#### 76.15.3.1 Transmit Normal Descriptor (Read Format)  <sub>(PDF p.3966)</sub>

Following figure shows the Read Format for a Transmit normal descriptor. Table: 'TDES0 Normal Descriptor (Read Format)' through Table: 'TDES3 Normal Descriptor (Read Format)' describe the read format for the Transmit Normal Descriptors: TDES0, TDES1, TDES2, and TDES3.

```text
                                     31   0

                             TDES0   Header or buffer 1 address [31:0]

                             TDES1   Buffer 2 address [31:0] or buffer 1 address [63:32]

                                              T
                                          I
                                              T
                             TDES2   O   Buffer 2 length [29:16]   VTIR   Header or buffer 1 length [13:0]
                                              S
                                          C
                                              E

                                          O   Control [30:16]   Frame length [14:0]
                             TDES3   W
                                          N   Control [30:18]   Payload length [17:0]
```

**Figure 479. Transmit Descriptor Read Format**

##### 76.15.3.1.1 TDES0 Normal Descriptor (Read Format)  <sub>(PDF p.3967)</sub>

**Table 658. TDES0 Normal Descriptor (Read Format)**

```text
Bit   Name   Description

31:0   BUF1AP   Buffer 1 Address Pointer or TSO Header Address Pointer
                      These bits indicate the physical address of Buffer 1. These bits indicate the TSO Header Address pointer
                      when the following bits are set:
                        • TSE bit of TDES3
                        • FD bit of TDES3
```

##### 76.15.3.1.2 TDES1 Normal Descriptor (Read Format)  <sub>(PDF p.3967)</sub>

**Table 659. TDES1 Normal Descriptor (Read Format)**

```text
Bit   Name   Description

31:0 BUF2AP   Buffer 2 or Buffer 1 Address Pointer
                     This bit indicates the physical address of Buffer 2 when a descriptor ring structure is used. There is no
                     limitation for the buffer address alignment.
                     In 40- or 48-bit addressing mode, these bits indicate the most-significant 8- or 16- bits of the Buffer 1
                     Address Pointer.
```

##### 76.15.3.1.3 TDES2 Normal Descriptor (Read Format)  <sub>(PDF p.3967)</sub>

**Table 660. TDES2 Normal Descriptor (Read Format)**

```text
31   30   29-16   15:14   13:0

IOC   TTSE/ TMWD   B2L   VTIR   HL or B1L
```

**Table 661. TDES2 Normal Descriptor (Read Format)**

```text
Bits   Name   Description

31   IOC   Interrupt on Completion
                     This bit controls the setting of TI and ETI status bits in the DMA_CH#_Status register. When ETIC = 1 and
                     TDES2[LD] = 0, this bit sets the ETI bit. When TDES3[LD] = 1, this bit sets the TI status bit.

30   TTSE/   Transmit Timestamp Enable or External TSO Memory Write Enable
         TMWD
                     This bit enables the IEEE1588 time stamping for Transmit packet referenced by the descriptor, if TSE bit is
                     not set.
                     If TSE bit is set and external TSO memory is enabled, setting this bit disables external TSO memory writing
                     for this packet.

29:16   B2L   Buffer 2 Length
                     The driver sets this field. When set, this field indicates Buffer 2 length.

15:14   VTIR   VLAN Tag Insertion or Replacement
                     These bits request the MAC to perform VLAN tagging or untagging before transmitting the packets. The
                     application must set the CRC Pad Control bits appropriately when VLAN Tag Insertion, Replacement, or
                     Deletion is enabled for the packet. The following list describes the values of these bits:
                          • 2'b00: Do not add a VLAN tag.
                          • 2'b01: Remove the VLAN tag from the packets before transmission. This option should be used only
                            with the VLAN packets.
                          • 2'b10: Insert a VLAN tag with the tag value programmed in the MAC_VLAN_Incl register or
                            context descriptor.
                          • 2'b11: Replace the VLAN tag in packets with the tag value programmed in the MAC_VLAN_Incl register
                            or context descriptor. This option should be used only with the VLAN packets.
                     These bits are valid when the Enable SA and VLAN Insertion on Tx option is selected while configuring
                     the core.

13:0   HL or   Header Length or Buffer 1 Length
         B1L
                     For Header length only bits [9:0] are taken. The size 13:0 is applicable only when interpreting buffer 1 length.
                     If the TCP Segmentation Offload feature is enabled through the TSE bit of TDES3, this field is equal to
                     the header length. When the TSE bit is set in TDES3, the header length includes the length in bytes from
                     Ethernet Source address till the end of the TCP header. The maximum header length supported for TSO
                     feature is 1023 bytes. The maximum header length supported for TSO feature is 1023 bytes.
                     If the TCP Segmentation Offload feature is not enabled, this field is equal to Buffer 1 length.
```

##### 76.15.3.1.4 TDES3 Normal Descriptor (Read Format)  <sub>(PDF p.3968)</sub>

**Table 662. TDES2 Normal Descriptor (Read Format)**

```text
31   30   29   28   27:26   25:23   22:19   18   17:16   15   14:0

OWN   CTXT   FD   LD   CPC   SAIC   SLOTNUM or THL   TSE   CIC/TPL   TPL   FL/TPL
```

**Table 663. TDES3 Normal Descriptor (Read Format)**

```text
Bits   Name   Description

31   OWN   Own Bit
                     When this bit is set, it indicates that the DMA owns the descriptor. When this bit is reset, it indicates that
                     the application owns the descriptor. The DMA clears this bit after it completes the transfer of data given
                     in the associated buffer(s).

30   CTXT   Context Type
                     This bit should be set to 1'b0 for normal descriptor.

29   FD   First Descriptor
                     When this bit is set, it indicates that the buffer contains the first segment of a packet.

28   LD   Last Descriptor
                     When this bit is set, it indicates that the buffer contains the last segment of the packet. When this bit is
                     set, the B1L or B2L field should have a non-zero value.

27:26   CPC   CRC Pad Control
                     This field controls the CRC and Pad Insertion for Tx packet. This field is valid only when the first descriptor
                     bit (TDES3[29]) is set. The following list describes the values of Bits[27:26]:
                       • 2'b00: CRC and Pad Insertion
                     The MAC appends the cyclic redundancy check (CRC) at the end of the transmitted packet of length
                     greater than or equal to 60 bytes. The MAC automatically appends padding and CRC to a packet with
                     length less than 60 bytes.
                       • 2'b01: CRC Insertion (Disable Pad Insertion)
                     The MAC appends the CRC at the end of the transmitted packet but it does not append padding. The
                     application should ensure that the padding bytes are present in the packet being transferred from the
                     Transmit Buffer, that is, the packet being transferred from the Transmit Buffer is of length greater than or
                     equal to 60 bytes.
                       • 2'b10: Disable CRC Insertion
                     The MAC does not append the CRC at the end of the transmitted packet. The application should ensure
                     that the padding and CRC bytes are present in the packet being transferred from the Transmit Buffer.
                       • 2'b11: CRC Replacement
                     The MAC replaces the last four bytes of the transmitted packet with recalculated CRC bytes. The
                     application should ensure that the padding and CRC bytes are present in the packet being transferred
                     from the Transmit Buffer.
                     This field is valid only for the first descriptor.
                     Note: When the TSE bit is set, the MAC ignores this field because the CRC and pad insertion is always
                     done for segmentation.

25:23   SAIC   SA Insertion Control
                     These bits request the MAC to add or replace the Source Address field in the Ethernet packet with
                     the value given in the MAC Address 0 register. The application must set the CRC Pad Control bits
                     appropriately when SA Insertion Control is enabled for the packet.
```

**Table 663. TDES3 Normal Descriptor (Read Format) (continued)**

```text
Bits   Name   Description
```

Bit 25 specifies the MAC Address Register (1 or 0) value that is used for Source Address insertion or replacement. The following list describes the values of Bits[24:23]:
- 2'b00: Do not include the source address
- 2'b01: Include or insert the source address. For reliable transmission, the application must provide frames without source addresses.
- 2'b10: Replace the source address. For reliable transmission, the application must provide frames with source addresses.
- 2'b11: Reserved These bits are valid in the EQOS-DMA, EQOS-AXI, and EQOS-AHB configurations when the Enable SA and VLAN Insertion on Tx option is selected while configuring the core and when the First Segment control bit (TDES3 [29]) is set. This field is valid only for the first descriptor.

```text
22:19   SLOTNUM   SLOTNUM: Slot Number Control Bits in AV Mode
         or THL
                     These bits indicate the slot interval in which the data should be fetched from the corresponding buffers
                     addressed by TDES0 or TDES1.
                     When the Transmit descriptor is fetched, the DMA compares the slot number value in this field with the
                     slot interval maintained in the RSN field DMA_CH#_Slot_Function_Control_Status. It fetches the data
                     from the buffers only if a value matches. These bits are valid only for the AV channels.
                     THL: TCP/UDP Header Length
                     If the TSE bit is set, this field contains the length of the TCP/UDP header. The minimum value of this field
                     must be 5 for TCP header. The value must be equal to 2 for UDP header.
                     This field is valid only for the first descriptor.

18   TSE   TSO Split header is not supported. The value of this bit is always zero.

17:16   CIC/TPL   Checksum Insertion Control or TCP Payload Length
                     These bits control the checksum calculation and insertion. The following list describes the bit encoding:
                       • 2'b00: Checksum Insertion Disabled.
                       • 2'b01: Only IP header checksum calculation and insertion are enabled.
                       • 2'b10: IP header checksum and payload checksum calculation and insertion are enabled, but
                         pseudo-header checksum is not calculated in hardware.
                       • 2'b11: IP Header checksum and payload checksum calculation and insertion are enabled, and
                         pseudo-header checksum is calculated in hardware.
                     This field is valid when the Enable Transmit TCP/IP Checksum Offload option is selected and the TSE
                     bit is reset.
                     When the TSE bit is set, this field contains the upper bits [17:16] of the TCP Payload (or IP Payload for
                     UDP fragmentation). This allows the TCP/UDP packet length field to be spanned across TDES3[17:0] to
                     provide 256 KB packet length support.
```

**Table 663. TDES3 Normal Descriptor (Read Format) (continued)**

```text
Bits   Name   Description
```

This field is valid only for the first descriptor.

```text
15   TPL   Reserved or TCP Payload Length
                        When the TSE bit is reset, this bit is reserved. When the TSE bit is set, this is Bit 15 of the TCP payload
                        length [17:0].
                        This field is valid only when the Enable TCP Segmentation Offloading for TCP/IP Packets option is
                        selected while configuring the core.

14:0   FL/TPL   Frame Length or TCP Payload Length
                        This field is equal to the length of the packet to be transmitted in bytes. When the TSE bit is not set, this
                        field is equal to the total length of the packet to be transmitted:
                        Ethernet Header Length + TCP /IP Header Length – Preamble Length – SFD Length + Ethernet
                        Payload Length
                        When the TSE bit is set, this field is equal to the lower 15 bits of the TCP payload length in case of
                        segmentation and IP payload in case of UDP fragmentation.
                        In case of segmentation, this length does not include Ethernet header or TCP/UDP/IP header length. In
                        case of fragmentation, this length does not include Ethernet header and IP header.
                        When DWRR/WFQ algorithm is NOT enabled, value written into this field is not used when TSE = 0.
```

##### 76.15.3.1.5 Transmit normal descriptor (write-back format)  <sub>(PDF p.3971)</sub>

The transmit descriptor write-back format includes timestamp low, timestamp high, OWN, and Status bits. The write-back format is applicable only for the last descriptor of the corresponding packet. Write 1 to the LD bit (TDES3[28]) in the descriptor where DMA writes back the status and timestamp information for the corresponding transmit packet. Figure 480 shows the transmit descriptor write-back format.

```text
                                           31   0

                                   TDES0   Timestamp low

                                   TDES1   Timestamp high

                                   TDES2   Reserved

                                                O
                                   TDES3   W   Status [30:0]
                                                N
```

**Figure 480. Transmit descriptor write-back format**

TDES0 normal descriptor (write-back format) Table 664 shows that this format is only applicable to the last descriptor of a packet.

**Table 664. TDES0 normal descriptor (write-back format)TDES0 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:0 TTSL   Transmit Packet Timestamp Low
                    DMA updates this field with least significant 32 bits of the timestamp captured for the corresponding transmit
                    packet. DMA writes the timestamp only if TTSE bit of TDES2 is 1 in the first descriptor of the packet. This field
                    has the timestamp only if you write 1 to the Last Segment bit (LS) in the descriptor and the Timestamp status
                    (TTSS) bit.
```

TDES1 normal descriptor (write-back format) Table 665 shows that this format is only applicable to the last descriptor of a packet.

**Table 665. TDES1 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:0 TTSH   Transmit Packet Timestamp High
                DMA updates this field with the most significant 32 bits of the timestamp captured for a corresponding transmit
                packet. DMA writes the timestamp only if the TTSE bit of TDES2 is 1 in the first descriptor of the packet. This
                field has the timestamp only if you write 1 to the Last Segment bit (LS) in the descriptor and Timestamp status
                (TTSS) bit.
```

TDES2 Normal Descriptor (Write-Back Format) This format is applicable only to the last descriptor of a packet.

**Table 666. TDES2 normal descriptor (write-back format)**

```text
Bit   Description

31:0   Reserved
```

TDES3 Normal Descriptor (Write-Back Format) This format is applicable only to the last descriptor of a packet.

**Table 667. TDES3 normal descriptor (write-back format)**

```text
31   30   29   28   27:18   17   16   15   14   13   12   11   10   9   8   7:4 3   2   1   0

OWN CTXT   FD LD Rsvd   TTSS   EUE   ES JT   FF   PCE   LoC NC   LC EC CC ED UF DB   IHE
```

**Table 668. TDES3 normal descriptor (write-back format)**

```text
Bit   Name   Description

31   OWN   Own Bit
                         When this field is 1, it indicates that the module DMA owns the descriptor. DMA write 0 to this field when
                         it completes the packet transmission. After the write-back is complete, this field is set to 'b0.

30   CTXT   Context Type
```

**Table 668. TDES3 normal descriptor (write-back format) (continued)**

```text
Bit   Name   Description
```

This field must be set to 'b0 for normal descriptor.

```text
29   FD   First Descriptor
                     This field indicates that the buffer contains the first segment of a packet.

28   LD   Last Descriptor
                     This field is set to 'b1 for last descriptor of a packet. DMA writes the status fields only in the last descriptor
                     of the packet.

27:24   Rsvd   Reserved

23   DE   Descriptor Error
                     When this field is 1, it indicates that the descriptor content is incorrect. DMA writes 1 to this field during
                     write-back when the descriptor is closed.
                     Descriptor errors can be:
                       • Incorrect sequence from the context descriptor. For example, a location after the first descriptor for
                         a packet.
                       • All 1s
                       • CTXT is 1 along with LD or FD bits as 1.
```

NOTE When a descriptor error occurs due to all ones or CTXT, LD, and FD bits are 1, the transmit DMA closes the transmit descriptor with DE and LD bits set to 1. When you write 1 to IOC bit in TDES2 of corresponding first descriptor, the transmit DMA write 1 to TI bit in the DMA_CH#_Status register

NOTE Based on CTXT, LD, and FD bits of the transmit descriptor, the subsequent descriptor might consider as the first descriptor (even if FD bit is not 1) and partial packet is sent.

```text
22:18   Rsvd   Reserved

17   TTSS   Tx Timestamp Status
                     This field indicates that a timestamp has been captured for the corresponding transmit packet. When this
                     field is 1, it indicates that TDES0 and TDES1 have timestamp values that were captured for the transmit
                     packet. This field is valid only when the Last Segment control bit (TDES3 [28]) in a descriptor is 1. This
                     field is valid only when IEEE1588 timestamping feature is enabled; otherwise, it is reserved.

16   EUE   ECC Uncorrectable Error Status
                     Indicates the ECC uncorrectable error in the TSO memory.
```

NOTE An uncorrectable error in the transmit FIFO memory is reported with (Bit 13) FF = 1. This is because the module flushes all such packets.

**Table 668. TDES3 normal descriptor (write-back format) (continued)**

```text
Bit   Name   Description

15   ES   Error Summary
                     This field indicates the logical OR of the following bits:
                       • TDES3[0]: IP header error
                       • TDES3[14]: Jabber timeout
                       • TDES3[13]: Packet flush
                       • TDES3[12]: Payload checksum error
                       • TDES3[11]: Loss of carrier
                       • TDES3[10]: No carrier
                       • TDES3[9]: Late collision
                       • TDES3[8]: Excessive collision
                       • TDES3[3]: Excessive deferral
                       • TDES3[2]: Underflow error
                     This field is 1 when EUE (bit 16) = 1.

14   JT   Jabber Timeout
                     This field indicates that the MAC transmitter experiences a jabber time-out. This field is 1 only when
                     MAC_Configuration[JD] is not 1.

13   FF   Packet Flushed
                     This field indicates that DMA or MTL flushes the packet because the CPU gives a software
                     flush command.

12   PCE   Payload Checksum Error
                     This field indicates that the checksum offload engine had a failure and does not insert any checksum
                     into the encapsulated TCP, UDP, or ICMP payload. This failure can either because of insufficient bytes,
                     as the payload length field of the IP header indicates or the MTL starting to forward the packet to
                     the MAC transmitter in Store-and-forward mode without calculating the checksum. This second error
                     condition only occurs when the transmit FIFO depth is less than the length of the Ethernet packet that is
                     transmitted to avoid deadlock. The MTL starts forwarding the packet when the FIFO is full, even in the
                     Store-and-forward mode.
                     This error can also occur when you detects a bus error during packet transfer.
                     When the full checksum offload engine is not enabled, this bit is reserved.

11   LoC   Loss of Carrier
                     This field indicates that a loss of carrier occurred during packet transmission (that is, the gmii_crs_i signal
                     was inactive for one or more transmit clock periods during packet transmission). This field is valid only for
                     the packets transmitted without collision and when MAC operates in the Half-duplex mode.

10   NC   No Carrier
                     This field indicates that the carrier sense signal from the PHY was not asserted during transmission.
```

**Table 668. TDES3 normal descriptor (write-back format) (continued)**

```text
Bit   Name   Description

9   LC   Late Collision
                      This bit indicates that packet transmission was aborted because a collision occurred after the collision
                      window (64 byte times including Preamble in MII mode and 512 byte times including Preamble and Carrier
                      Extension in GMII mode). This bit is not valid if Underflow Error is set.

8   EC   Excessive Collision
                      This field indicates that the transmission was aborted after 16 successive collisions when you transmits
                      the current packet. If MAC_Configuration[DR] = 1, this field is 1 after first collision and abort the
                      packet transmission.

7:4   CC   Collision Count
                      This 4-bit counter value indicates the number of collisions occurred before transmitting the packet. The
                      count is not valid when the EC bit = 1.

3   ED   Excessive Deferral
                      This field indicates that the transmission ends because of an excessive deferral of over 24,288 bit times
                      (155,680 bits times in 1000 Mbit/s mode or Jumbo packet enabled mode) if MAC_Configuration[DC] = 1.
                      When TBS is enabled in Full duplex mode and this field is 1, it indicates that the frame drops after the
                      expiry time is reached.

2   UF   Underflow Error
                      This field indicates that MAC aborts the packet because the data arrived late from the system memory.
                      The underflow error can occur because of either of the following conditions:
                        • DMA encounters an empty transmit buffer when it transmits the packet
                        • The application filled the MTL Tx FIFO slower than the MAC transmit rate
                      The transmission process enters the Suspended state and sets the underflow bit corresponding to a
                      queue in MTL_Interrupt_Status.

1   DB   Deferred Bit
                      This field indicates that MAC defers before transmitting because of presence of carrier. This field is valid
                      only in the Half-Duplex mode.

0   IHE   IP Header Error
                      When IP Header Error is 1, this field indicates that the checksum offload engine detects an IP header error.
                      This field is valid only when transit checksum offload is enabled. Otherwise, it is reserved. If COE detects
                      an IP header error, it inserts an IPv4 header checksum if the Ethernet type field indicates an IPv4 payload.
                      In Full-Duplex mode, when EST/Qbv is enabled and this field is 1, it indicates the frame drop status due
                      to the frame size error or schedule error.
```

#### 76.15.3.2 Transmit context descriptor  <sub>(PDF p.3975)</sub>

The transmit context descriptor can provide any time before a packet descriptor. The context is valid for the current packet and subsequent packets. The context descriptor provide the timestamps for one-step timestamp correction and VLAN tag ID for VLAN insertion feature. Write back is done on a context descriptor only to write 0 to OWN bit.

NOTE DMA internally store the VLAN tag IDs and MSS values which the application provides in a context descriptor with their corresponding valid bits set. DMA always passes the last valid VLAN tag to the MTL, when the outer or inner VLAN tag is provided with the valid bit set. The application cannot invalidate the valid VLAN tag which DMA stores. The VLAN tag is inserted or replaced based on the control inputs provided for the packet.

The inner VLAN tag control input is used only for the next packet that immediately follows the context descriptor. The application must provide a context descriptor before the normal descriptor of each packet for which DMA must use the inner VLAN tag control input.

Figure 481 shows the transmit context descriptor format.

```text
                                          31   0

                                  TDES0   Timestamp low [31:0]

                                  TDES1   Timestamp high [31:0]

                                  TDES2   Inner VLAN tag [31:16]   Reserved   Maximum segment

                                               O
                                  TDES3   W   Control [30:16]   VLAN tag [15:0]
                                               N
```

**Figure 481. Transmit context descriptor format**

##### 76.15.3.2.1 TDES0 context descriptor  <sub>(PDF p.3976)</sub>

Table 669 describes the TDES0 context descriptor format.

**Table 669. TDES0 context descriptor**

```text
Bit   Name   Description

31:0 TTSL   Transmit Packet Timestamp Low
                    For one-step correction, the driver can provide the lower 32 bits of timestamp in this descriptor word. DMA
                    uses this value as the low word for doing one-step timestamp correction. This field is valid only if the OSTC
                    and TCMSSV bits of TDES3 context descriptor are 1.
```

##### 76.15.3.2.2 TDES1 context descriptor  <sub>(PDF p.3976)</sub>

Table 670 describes the TDES1 context descriptor format.

**Table 670. TDES1 context descriptor**

```text
Bit   Name   Description

31:0 TTSH   Transmit Packet Timestamp High
                   For one-step correction, the driver can provide the upper 32 bits of timestamp in this descriptor. DMA uses this
                   value as the high word for doing one-step timestamp correction. This field is valid only if the OSTC and TCMSSV
                   bits of TDES3 context descriptor are 1.
```

##### 76.15.3.2.3 TDES2 context descriptor  <sub>(PDF p.3977)</sub>

Table 671 shows the TDES2 context descriptor format.

**Table 671. TDES2 context descriptor**

```text
Bit   Name   Description

31:16   IVT   Inner VLAN Tag
                     When the IVLTV bit of TDES3 context descriptor is 1 and the TCMSSV and OSTC bits of TDES3 context
                     descriptor becomes 0, it indicates that the TDES2[31:16] contains the inner VLAN tag to insert in the
                     subsequent transmit packets.

15:14   Rsvd   Reserved

13:0   MSS   TSO split header is not supported. The value of this bit is always zero.
```

##### 76.15.3.2.4 TDES3 context descriptor  <sub>(PDF p.3977)</sub>

**Table 672. TDES3 context descriptor**

```text
31   30   29:28   27   26   25:24   23   22:18   17   16   15:0

OWN   CTXT   Rsvd   OSTC   TCMSSV   Rsvd   CDE   Rsvd   IVLTV   VLTV   VT
```

Table 673 shows the TDES3 context descriptor format.

**Table 673. TDES3 context descriptor**

```text
Bit   Name   Description

31   OWN   Own Bit
                   When this field is 1, it indicates that the module DMA owns the descriptor. When this field becomes 0, it indicates
                   that the application owns the descriptor. DMA writes 0 to this field immediately after the read.

30   CTXT   Context Type
                   This field must set to 1'b1 for context descriptor.

29:28 Rsvd   Reserved

27   OSTC   One-Step Timestamp Correction Enable
                   When this field is 1, it indicates that DMA performs a one-step timestamp correction with reference to the
                   timestamp values provided in TDES0 and TDES1.

26   TCMS   One-Step Timestamp Correction Input or MSS Valid
        SV
                   When this field and the OSTC field are 1, it indicates that the timestamp correction input provided in TDES0 and
                   TDES1 is valid.
                   When the OSTC field becomes 0 and this field and the TSE bit of TDES3 are 1 in subsequent normal descriptor,
                   it indicates that the MSS input in TDES2 is valid.

25:24 Rsvd   Reserved
```

**Table 673. TDES3 context descriptor (continued)**

```text
Bit   Name   Description

23   DE   Descriptor Error
                   When this field is 1, it indicates that the descriptor content is incorrect. DMA writes 1 to this field during
                   write-back when it closes the context descriptor.
                   Descriptor errors can be:
                     • Incorrect sequence from the context descriptor. For example, a location before the first descriptor for
                       a packet.
                     • All ones.
                     • CD, LD, and FD bits = 1.
```

NOTE When a descriptor error occurs due to all ones or CTXT, LD, and FD bits are 1, the transmit DMA closes the transmit descriptor with DE and LD bits are 1. When you write 1 to IOC bit in TDES2 of corresponding first descriptor, the transmit DMA writes 1 to TI bit in the DMA_CH#_Status register

NOTE On the basis of CTXT, LD, and FD bits of the transmit descriptor, the subsequent descriptor might considered as the first descriptor (even if FD bit is not 1) and partial packet is sent.

NOTE This error is categorized as an abnormal event. Recovery from this event is possible by issuing a software reset only. DMA stopping, reconfiguring, and restarting recovery mechanism is not supported.

```text
22:20 Rsvd   Reserved

19:18 IVTIR   Inner VLAN Tag Insert or Replace
                   When this field is 1, it requests MAC to perform inner VLAN tagging or un-tagging before transmitting the
                   packets. If the packet is modified for VLAN tags, MAC automatically recalculates and replaces the CRC bytes.
                   The following list describes the values of these bits:
                     • 2'b00: Do not add the inner VLAN tag.
                     • 2'b01: Remove the inner VLAN tag from the packets before transmission. You must use this option only
                       with the VLAN frames.
                     • 2'b10: Insert an inner VLAN tag with the tag value programmed in MAC_Inner_VLAN_Incl or
                       context descriptor.
                     • 2'b11: Replace the inner VLAN tag in packets with the tag value programmed in MAC_Inner_VLAN_Incl or
                       context descriptor. You must use this option only with the VLAN frames..
                   These fields are valid when you select the enable SA and VLAN insertion on transit and enable double VLAN
                   processing options.

17   IVLTV   Inner VLAN Tag Valid
                   When this field is 1, it indicates that IVT field of TDES2 is valid.
```

**Table 673. TDES3 context descriptor (continued)**

```text
Bit   Name   Description

16   VLTV   VLAN Tag Valid
                   When this field is 1, it indicates that VT field of TDES3 is valid.

15:0   VT   VLAN Tag
                   Contains the VLAN tag to insert or replace in the packet. This field is used as VLAN tag only when
                   MAC_VLAN_Incl[VLTI] becomes 0.
```

### 76.15.4 Receive descriptor  <sub>(PDF p.3979)</sub>

DMA in the module reads a descriptor only if the tail pointer is different from the base pointer or current pointer. It is recommended to have a descriptor ring with a length that accommodates at least two complete packets which MAC receives. Otherwise, the performance of DMA is impacted because of the unavailability of the descriptors. In such situations, the RxFIFO in MTL becomes full and starts dropping packets. The following receive descriptors are present:
- Normal descriptors
- Context descriptors You can prepare all the receive descriptors and give to DMA as normal descriptors with the content as shown in receive normal descriptor (read format). DMA reads this descriptor and the receive DMA closes the descriptor with the corresponding packet status after transferring a received packet (or part of) to the buffers indicated by the descriptor. The receive normal descriptor (write-back format) describes the format of this status. For some packets, only the normal descriptor bits cannot write the complete status. For such packets, the receive DMA writes the extended status to the next descriptor (without processing or using the buffers or pointers embedded in that descriptor). Receive context descriptor describes the descriptor write back format and content.

#### 76.15.4.1 Receive normal descriptor (read format)  <sub>(PDF p.3979)</sub>

The read format for a receive normal descriptor is made up of the following:
- A header or buffer 1 address
- Reserved field
- Payload or buffer 2 or next descriptor address
- A 30-bit reserved field
- OWN bit
- An interrupt field Following figure shows the read format for a receive normal descriptor.

```text
                                             31   0

                                     RDES0   Header or buffer 1 address

                                     RDES1   Reserved

                                     RDES2   Payload, buffer 2, or next descriptor address

                                                      l
                                                  O
                                                      N
                                     RDES3   W   Reserved [29:0]
                                                      T
                                                  N
                                                      E
```

**Figure 482. Receive normal descriptor read format**

NOTE In the receive descriptor (read format), if the buffer address field is all zeros, the module does not transfer data to that buffer and skips to the next buffer or next descriptor.

##### 76.15.4.1.1 RDES0 normal descriptor (read format)  <sub>(PDF p.3980)</sub>

Table 674 shows the RDES0 normal descriptor read format.

**Table 674. RDES0 normal descriptor (read format)**

```text
Bit   Name   Description

31:0 BUF1AP   Header or Buffer 1 Address Pointer
                    When the SPH field of control register of a channel becomes 0, these field indicates the physical address of
                    buffer 1. When the SPH field is 1, these field indicates the physical address of header buffer where the receive
                    DMA writes the L2/L3/L4 header bytes of the received packet.
                    The application can program a byte-aligned address for this buffer which means that the LS bits of this field
                    can be non-zero. However, DMA performs a write operation with RDES0[1:0] (or RDES0[2:0]/[3:0] in case of
                    64-/128-bit configuration) as zero, when the start of packet is transferred. However, the packet data shifts per
                    the actual offset which the buffer address pointer provides.
                    If the address pointer points to a buffer where the middle or last part of the packet is stored, DMA ignores the
                    offset address and writes to the full location which the data-width indicates .
```

##### 76.15.4.1.2 RDES1 normal descriptor (read format)  <sub>(PDF p.3980)</sub>

Table 675 shows the RDES1 normal descriptor read format.

**Table 675. RDES1 normal descriptor (read format)**

```text
Bit   Name   Description

31:0 Reserved   Contains the most-significant 32 bits of the buffer 1 address pointer in 64-bit Addressing mode. Otherwise,
     or   this field is reserved.
     BUF1AP
```

##### 76.15.4.1.3 RDES2 normal descriptor (read format)  <sub>(PDF p.3980)</sub>

Table 676 shows the RDES2 normal descriptor read format.

**Table 676. RDES2 normal descriptor (read format)**

```text
Bit   Name   Description

31:0 BUF2AP   Buffer 2 Address Pointer
                   Indicates the physical address of buffer 2.
                   When the SPH bit of the DMA_CH#_Control register = 1, it indicates that the buffer address pointer must be
                   bus width-aligned, that is, RDES2[3:0, 2:0, or 1:0] = 0 corresponding to 128, 64, or 32 bus width. LSBs are
                   ignored internally.
                   When the SPH bit of the DMA_CH#_Control register becomes 0, it indicates that there is no limitations on the
                   RDES2 value. However, the RxDMA uses the LS fields of the pointer address only when it transfers the start
                   bytes of a packet. If the BUF2AP provides the address of a buffer in which the middle or last part of a packet
                   is stored, DMA ignores BUF2AP[3:0 or 2:0 or 1:0] (corresponding to 128- or 64- or 32-bit data-bus) and writes
                   to the complete location.
```

##### 76.15.4.1.4 RDES3 normal descriptor (read format)  <sub>(PDF p.3981)</sub>

Following table describes the RDES3 normal descriptor read format.

```text
31   30   19-26   25   24   23:0

OWN   IOC   Rsvd   BUF2V   BUF1V   Rsvd
```

**Table 677. RDES3 normal descriptor (read format)**

```text
Bit   Name   Description

31   OWN   Own Bit
                     When this field is 1, it indicates that the module DMA owns the descriptor. When this field becomes 0,
                     it indicates that the application owns the descriptor. DMA write 0 this field when either of the following
                     conditions is true:
                       • DMA completes the packet reception.
                       • The buffers associated with the descriptor are full.

30   IOC   Interrupt Enabled on Completion
                     When this field is 1, it indicates that an interrupt is issued to the application when DMA closes this descriptor.

29:26 Rsvd   Reserved

25   BUF2V   Buffer 2 Address Valid
                     When this field is 1, it indicates to the DMA that the buffer 2 address specified in RDES2 is valid.
                     The application must write 1 to this field so that DMA can use the address, to which the buffer 2 address in
                     RDES2 points to write received packet data.

24   BUF1V   Buffer 1 Address Valid
                     When this field is 1, it indicates to the DMA that the buffer 1 address specified in RDES1 is valid.
```

**Table 677. RDES3 normal descriptor (read format) (continued)**

```text
Bit   Name   Description
```

The application must write 1 to this field, if DMA uses the address to which the buffer 1 address in RDES1 points to write the received packet data.

```text
23:0   Rsvd   Reserved
```

##### 76.15.4.1.5 Receive normal descriptor (write-back format)  <sub>(PDF p.3982)</sub>

Following figure shows the write-back format for a receive normal descriptor.

```text
                                 31   0

                         RDES0   Inner VLAN tag [31:16]   Outer VLAN tag [15:0]

                         RDES1   OAM code or MAC control   Extended status

                                                                                                 ARP
                                                                                  V   Reserved   Header length
                         RDES2   MAC filter of flexible receive parser   status
                                                                                  F   [14:12]   [9:0]
                                                                                               [11:10]

                                           C
                                      O
                                           T   F   L   E
                         RDES3   W   Status [27:15]   Packet length [14:0]
                                           X   D   D   S
                                      N
                                           T
```

**Figure 483. Receive normal descriptor (write-back format)**

NOTE When you enables the flexible receive parser, RDES2[31:16] indicates the parser status, and not the MAC filter status. The MAC filter status is not available when flexible receive parser is enabled.

###### 76.15.4.1.5.1 RDES0 normal descriptor (write-back format)  <sub>(PDF p.3982)</sub>

Table 678 shows the write-back format for the RDES0 normal descriptor.

**Table 678. RDES0 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:16 IVT   Inner VLAN Tag
                   Contains the inner VLAN tag of the received packet if the RS0V bit of RDES3 = 1.
                   This field is valid only when you enables the double VLAN tag processing and VLAN tag stripping.

15:0   OVT   Outer VLAN Tag
                   Contains the outer VLAN tag of the received packet if the RS0V bit of RDES3 = 1.
```

###### 76.15.4.1.5.2 RDES1 normal descriptor (write-back format)  <sub>(PDF p.3982)</sub>

The status fields in the write-back format are valid only for the last descriptor (RDES3[28] = 1). Following table provide the details of the write-back format for RDES1 normal descriptor.

```text
31:16   15   14   13   12   11:8   7   6   5   4   3   2:0

OPC   TD   TSA   PV   PFT   PMT   IPCE   IPCB   IPV6   IPV4   IPHE   PT
```

**Table 679. RDES1 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:16 OPC   Indicates any one of the following:
                     • OAM sub-type code: If bits [18:16] of RDES3 as described in RDES3 normal descriptor (read format)
                       are 111b, this field contains the OAM sub-type and code fields.
                     • MAC control packet opcode: Bits 15:8 of RDES3 as described in RDES3 normal descriptor (read
                       format) contain the subtype and bits 7:0 contain the code.

15   TD   Timestamp Dropped
                   Indicates that the timestamp was captured for this packet but it dropped in the MTL Rx FIFO because
                   of overflow.
                   This field is available only when you select the timestamp feature. Otherwise, this field is reserved.

14   TSA   Timestamp Available
                   Indicates that the timestamp value is available in a context descriptor word 2 (RDES2) and word 1(RDES1)
                   when timestamp is present. This is valid only when the last descriptor field (RDES3 [28]) = 1
                   You can write the context descriptor in the next descriptor just after the last normal descriptor for a packet.

13   PV   PTP Version
                   Indicates that the received PTP message has the IEEE 1588 version 2 format. When this field becomes 0, it
                   indicates the IEEE 1588 version 1 format.
                   This field is available only when you select the timestamp feature. Otherwise, this field is reserved.

12   PFT   PTP Packet Type
                   Indicates that the PTP message is sent directly over Ethernet. This field is available only when you select the
                   timestamp feature. Otherwise, this field is reserved.

11:8   PMT   PTP Message Type
                   Encodes to give the type of the message received:
                     • 0000: No PTP message received
                     • 0001: SYNC (all clock types)
                     • 0010: Follow_Up (all clock types)
                     • 0011: Delay_Req (all clock types)
                     • 0100: Delay_Resp (all clock types)
                     • 0101: Pdelay_Req (in peer-to-peer transparent clock)
                     • 0110: Pdelay_Resp (in peer-to-peer transparent clock)
                     • 0111: Pdelay_Resp_Follow_Up (in peer-to-peer transparent clock)
```

**Table 679. RDES1 normal descriptor (write-back format) (continued)**

```text
Bit   Name   Description
```

- 1000: Announce
- 1001: Management
- 1010: Signaling
- 1011–1110: Reserved
- 1111: PTP packet with reserved message type These fields are available only when you select the timestamp feature.

```text
7   IPCE   IP Payload Error
                   When this field is 1, it indicates either of the following:
                     • The 16-bit IP payload checksum (that is, the TCP, UDP, or ICMP checksum) which MAC calculates does
                       not match the corresponding checksum field in the received segment.
                     • The TCP, UDP, or ICMP segment length does not match the payload length value in the IP header field.
                     • The TCP, UDP, or ICMP segment length is less than minimum allowed segment length for TCP, UDP,
                       or ICMP.
                   Bit 15 (ES) of RDES3 is not set when this field is 1.

6   IPCB   IP Checksum Bypassed
                   Indicates that the checksum offload engine is bypassed. This field is available when you select the enable
                   receive TCP/IP checksum check feature.

5   IPV6   IPv6 header Present
                   Indicates that an IPV6 header is detected. When you select the enable split header feature option and the
                   SPH bit of control register of a channel is 1, the IPV6 header is available in the header buffer area to which
                   RDES0 points.

4   IPV4   IPV4 Header Present
                   Indicates that an IPV4 header is detected. When the SPH bit of RDES3 is 1, the IPV4 header is available in the
                   header buffer area to which RDES0 points.

3   IPHE   IP Header Error
                   When this field is 1, it indicates either of the following:
                     • The 16-bit IPv4 header checksum which MAC calculates does not match the received checksum bytes.
                     • The IP datagram version is not consistent with the Ethernet type value.
                     • Ethernet packet does not have the expected number of IP header bytes.
                   This field is valid when either bit 5 or bit 4 is 1. This field is available when you select the enable receive TCP/IP
                   checksum check feature.

2:0   PT   Payload Type
                   Indicates the type of payload encapsulated in the IP datagram that the receive checksum offload engine
                   (COE) process.
```

**Table 679. RDES1 normal descriptor (write-back format) (continued)**

```text
Bit   Name   Description
```

- 3'b000: Unknown type or IP/AV payload not processed
- 3'b001: UDP
- 3'b010: TCP
- 3'b011: ICMP
- 3'b110: AV tagged data packet
- 3'b111: AV tagged control packet
- 3'b101: AV untagged control packet
- 3'b100: IGMP, if IPV4 header present field = 1, else DCB (LLDP) control packet If the COE does not process the payload of an IP datagram because there is an IP header error or fragmented IP, it sets these fields to 3'b000.

###### 76.15.4.1.5.3 RDES2 normal descriptor (Write-back format)  <sub>(PDF p.3985)</sub>

```text
31:29   28   27   26:19   18   17   16   15   14   13:11   10   9:0

L3L4FM   L4FM   L3FM   MADRM   HF   DAF   SAF   OTS   ITS   Rsvd   ARPNR   HL
```

**Table 680. RDES2 normal descriptor (Write-back format)**

```text
Bit   Name   Description

31:29   L3L4FM   Layer 3 and Layer 4 Filter Number Matched
                          Indicates the number of the layer 3 and layer 4 filter that matches the received packet:
                            • 000: Filter 0
                            • 001: Filter 1
                            • 010: Filter 2
                            • 011: Filter 3
                            • 100: Filter 4
                            • 101: Filter 5
                            • 110: Filter 6
                            • 111: Filter 7
                          This field is valid only when bit 28 or bit 27 = 1. When more than one filter matches, these fields provide
                          the number of lowest filter.
```

NOTE This status is not available when Flexible RX Parser is enabled.

```text
28   L4FM   Layer 4 Filter Match
```

**Table 680. RDES2 normal descriptor (Write-back format) (continued)**

```text
Bit   Name   Description
```

When this field is 1, it indicates that the received packet matches one of the enabled layer 4 port number fields. This status is given only when one of these conditions is true:
- Layer 3 fields are not enabled and all enabled layer 4 fields match
- All enabled layer 3 and layer 4 filter fields match When more than one filter matches, this bit gives the layer 4 filter status of filter indicated by Bits[31:29].

NOTE This status is not available when the flexible receive parser is enabled.

```text
27   L3FM   Layer 3 Filter Match
                      When this field is 1, it indicates that the received packet matches one of the enabled layer 3 IP address
                      fields. This status is given only when one of these conditions is true:
                        • All enabled layer 3 fields match and bypasses all enabled layer 4 fields.
                        • All enabled filter fields match.
                      When more than one filter matches, this field gives the layer 3 filter status of filter which
                      bits[31:29] indicate.
```

NOTE This status is not available when the flexible receive parser is enabled.

```text
26:19   MADRM   MAC Address Match or Hash Value
                      When HF becomes 0, it indicates that this field contains the MAC address register number that matches
                      the received packet destination address. This field is valid only if the DAF field becomes 0.
                      When HF = 1, it indicates that this field contains the hash value that MAC computes. A packet passes the
                      hash filter when the field corresponding to the hash value is 1 in the hash filter register.
```

NOTE This status is not available when the flexible receive parser is enabled.

```text
18   HF   Hash Filter Status
                      When this field is 1, it indicates that the packet passes the MAC address hash filter. Bits[26:19] indicate
                      the hash value.
```

NOTE This status is not available when the flexible receive parser is enabled.

```text
17   DAF/RXPI   Destination Address Filter Fail
                      When flexible receive parser is disabled, and this field is 1, it indicates that the packet fails the DA
                      filter in MAC.
                      When flexible receive parser is enabled, and this field is 1, it indicates that the packet parsing is
                      incomplete (RXPI) due to ECC error.
```

**Table 680. RDES2 normal descriptor (Write-back format) (continued)**

```text
Bit   Name   Description
```

NOTE When this field is 1, RDES3 ES field is also 1.

```text
16   SAF/RXPD   SA Address Filter Fail
                        When flexible receive parser is disabled, and this field is 1, it indicates that the packet fails the SA filter
                        in MAC.
                        When flexible receive parser is enabled and this field is 1, it indicates that the parser drops the
                        RXPD packet.
```

NOTE When this field is 1, RDES3 ES field is also 1.

```text
15   OTS   VLAN Filter Status
                        When this field is 1, it indicates that the received packet VLAN tag passes the VLAN filter.
                        This field redefines as an outer VLAN tag filter status (OTS). This field is valid for both single and double
                        VLAN tagged frames.

14   ITS   Inner VLAN Tag Filter Status (ITS)
                        This field is valid only for double VLAN tagged frames, when double VLAN processing is enabled.
                        See Filter status for more information.

13:11   Rsvd   Reserved

10   ARPNR   ARP Reply Not Generated
                        When this field is 1, it indicates that MAC did not generate the ARP reply for the ARP request packet it
                        receives.. This field is 1 when MAC is busy transmitting ARP reply to earlier ARP request (only one ARP
                        request is processed at a time).
                        This field is reserved when you do not select the enable IPv4 ARP offload option.

9:0   HL   L3/L4 Header Length
                        Contains the length of the packet header which MAC splits at L3 or L4 header boundary which the MAC
                        receiver identifies. This field is valid only when the first descriptor bit = 1 (FD = 1).
                        You can write the header data to the buffer 1 address of corresponding descriptor. If the header length
                        is zero, this field is not valid. It implies that MAC does not identify and split the header.
                        This field is valid when you select the enable split header feature option.
```

###### 76.15.4.1.5.4 RDES3 normal descriptor (Write-back format)  <sub>(PDF p.3987)</sub>

Following table describes the write-back format for the RDES3 normal descriptor.

```text
31   30   29   28   27   26   25   24   23   22   21   20   19   18:16   15   14:0

OWN   CTXT   FD   LD   RS2V   RS1V   RS0V   CE   GP   RWT   OE   RE   DE   LT   ES   PL
```

**Table 681. RDES3 normal descriptor (Write-back format)**

```text
Bit   Name   Description

31   OWN   Own Bit
                   When this field is 1, it indicates that the module DMA owns the descriptor. If this field becomes 0, it indicates
                   that the application owns the descriptor. DMA writes 0 to this field when either of these conditions is true:
                     • DMA completes the packet reception.
                     • The buffers associated with the descriptor are full.

30   CTXT   Receive Context Descriptor
                   When this field is 1, it indicates that the current descriptor is a context type descriptor. DMA writes 1'b0 to this
                   field for a normal receive descriptor.
                   When CTXT and FD bits are used together, {CTXT, FD}
                     • 2’b00: Intermediate descriptor
                     • 2’b01: First descriptor
                     • 2’b10: Reserved
                     • 2’b11: Descriptor error (due to all 1s)
```

NOTE When descriptor error occurs, the receive DMA closes the receive descriptor indicating a descriptor error. This receive descriptor is skipped and the buffer addresses are not used to write the packet data. Receive DMA will write 1 to the CDE bit in DMA_CH#_Status register but not to the RI bit even when IOC = 1, as this is not marked as the last receive descriptor for the packet. The subsequent valid receive descriptor writes the packet data.

```text
29   FD   First Descriptor
                   When this field is 1, it indicates that this descriptor contains the first buffer of the packet. If the size of the first
                   buffer is 0, the second buffer contains the beginning of the packet and if the size of the second buffer is also
                   0, the next descriptor will contain the beginning of the packet.
                   See the CTXT bit description for more information on how to use the CTXT bit and FD bit together.

28   LD   Last Descriptor
                   When this field is 1, it indicates that this descriptor buffers points to the last buffers of the packet.

27   RS2V   Receive Status RDES2 Valid
                   When this field is 1, it indicates that the status in RDES2 is valid and DMA writes it. This field is valid only when
                   the LD bit of RDES3 = 1.

26   RS1V   Receive Status RDES1 Valid
                   When this field is 1, it indicates that the status in RDES1 is valid and DMA writes it. This field is valid only when
                   the LD bit of RDES3 = 1.

25   RS0V   Receive Status RDES0 Valid
                   When this field is 1, it indicates that the status in RDES0 is valid and DMA writes it. This field is valid only when
                   the LD bit of RDES3 = 1.
```

**Table 681. RDES3 normal descriptor (Write-back format) (continued)**

```text
Bit   Name   Description

24   CE   CRC Error
                   When this field is 1, it indicates that a cyclic redundancy check (CRC) error occurs on the received packet. This
                   field is valid only when the LD bit of RDES3 = 1.

23   GP   Giant Packet
                   When this field is 1, it indicates that the packet length exceeds the specified maximum Ethernet size of 1518,
                   1522, or 2000 bytes (9018 or 9022 bytes if jumbo packet enable = 1).
```

NOTE Giant packet indicates only the packet length. It does not cause any packet truncation.

```text
22   RWT   Receive Watchdog Timeout
                   When this field is 1, it indicates that the receive watchdog timer expires when it receives the current packet.
                   The current packet truncates after watchdog timeout.

21   OE   Overflow Error
                   When this field is 1, it indicates that the received packet is damaged because of buffer overflow in
                   receive FIFO.
```

NOTE This field is 1 only when DMA transfers a partial packet to the application. This happens only when the receive FIFO operates in the Threshold mode. In the Store-and-Forward mode, all the partial packets drops completely in the receive FIFO.

```text
20   RE   Receive Error
                   When this field is 1, it indicates that the gmii_rxer_i signal asserts when the gmii_rxdv_i signal asserts during
                   the packet reception. This error also includes carrier extension error in the GMII and Half-duplex mode. Error
                   can be of less or no extension, or error (rxd!= 0f) during extension.

19   DE   Dribble Bit Error
                   When this field is 1, it indicates that the received packet has a non-integer multiple of bytes (odd nibbles). This
                   field is valid only in the MII mode.

18:16 LT   Length/Type Field
                   Indicates if the packet received is a length packet or a type packet. The encoding of the 3 bits is as follows:
                     • 3'b000: The packet is a length packet.
                     • 3'b001: The packet is a type packet.
                     • 3'b011: The packet is a ARP request packet type
                     • 3'b100: The packet is a type packet with VLAN tag
                     • 3'b101: The packet is a type packet with double VLAN tag
                     • 3'b110: The packet is a MAC control packet type
                     • 3'b111: The packet is a OAM packet type
```

**Table 681. RDES3 normal descriptor (Write-back format) (continued)**

```text
Bit   Name   Description
```

- 3'b010: Reserved

```text
15   ES   Error Summary
                   When this field is 1, it indicates the logical OR of these bits, :
                     • RDES3[24]: CRC error
                     • RDES3[19]: Dribble error
                     • RDES3[20]: Receive error
                     • RDES3[22]: Watchdog timeout
                     • RDES3[21]: Overflow error
                     • RDES3[23]: Giant packet
                     • RDES2[17]: Destination address filter fail, when the flexible receive parser is enabled
                     • RDES2[16]: SA address filter fail, when flexible receive parser is enabled
                   This field is valid only when the LD bit of RDES3 = 1.

14:0   PL   Packet Length
                   Indicates the byte length of the received packet that was transferred to system memory (including CRC).
                   This field is valid when the LD bit of RDES3 = 1 and overflow error bits becomes 0. The packet length also
                   includes the two bytes that appends to the Ethernet packet when IP checksum calculation is enabled and the
                   received packet is not a MAC control packet.
                   This field is valid when the LD bit of RDES3 = 1. When the last descriptor and error summary bits are not 1,
                   this field indicates the accumulated number of bytes that are transferred for the current packet.
```

##### 76.15.4.1.6 Receive context descriptor  <sub>(PDF p.3990)</sub>

This descriptor is read-only for the application. Only DMA can write to this descriptor. The context descriptor provides information about the extended status related to the last received packet. Bit 30 of RDES3 indicates the context type descriptor.

```text
                                          31   0

                                  RDES0   Timestamp low [31:0]

                                  RDES1   Timestamp high [31:0]

                                  RDES2   Reserved

                                                   C
                                               O
                                                   T
                                  RDES3   W   Reserved [29:0]
                                                   X
                                               N
                                                   T
```

**Figure 484. Receive context descriptor format**

###### 76.15.4.1.6.1 RDES0 context descriptor  <sub>(PDF p.3991)</sub>

**Table 682. RDES0 context descriptor**

```text
Bit   Name   Description

31:0 RTSL   Receive Packet Timestamp Low
               DMA updates this field with least significant 32-bits of the timestamp captured for the corresponding receive
               packet. When this field and the RTSH field of RDES1 show all-ones value, you must consider the timestamp
               as corrupt.
```

###### 76.15.4.1.6.2 RDES1 context descriptor  <sub>(PDF p.3991)</sub>

**Table 683. RDES1 context descriptor**

```text
Bit   Field   Description

31:0 RTSH   Receive Packet Timestamp High
                   DMA updates this field with the most significant 32-bits of the timestamp captured for the corresponding receive
                   packet. When this field and the RTSL field of RDES0 show all-ones value, you must consider the timestamp
                   as corrupt.
```

###### 76.15.4.1.6.3 RDES2 context descriptor  <sub>(PDF p.3991)</sub>

**Table 684. RDES2 context descriptor**

```text
Bit   Description

31:0   Reserved
```

###### 76.15.4.1.6.4 RDES3 context descriptor  <sub>(PDF p.3991)</sub>

```text
31   30   29   28:0

OWN   CTXT   DE   Rsvd
```

**Table 685. RDES3 context descriptor**

```text
Bit   Name   Description

31   OWN   Own Bit
                    When this field is 1, it indicates that DMA owns the descriptor. When this field becomes 0, it indicates that the
                    application owns the descriptor. DMA clears this field when either of these conditions is true:
                      • DMA completes the packet reception.
                      • The buffers associated with the descriptor are full.

30   CTXT   Receive Context Descriptor
```

**Table 685. RDES3 context descriptor (continued)**

```text
Bit   Name   Description
```

When this field is 1, it indicates that the current descriptor is a context descriptor. DMA writes 1'b1 to this field for context descriptor. DMA writes 2’b11 to indicate a descriptor error due to all = 1. When CTXT and DE bits are used together {CTXT, DE}
- 2’b00: Reserved
- 2’b01: Reserved
- 2’b10: Context descriptor
- 2’b11: Descriptor error Note: When descriptor error occurs, the receive DMA closes the receive descriptor indicating descriptor error. This receive descriptor is skipped and the buffer addresses does not write the packet data. The receive DMA writes 1 to the CDE bit in DMA_CH#_Status register but not to the RI bit even when IOC = 1, because this is not marked as last receive descriptor for the packet. The subsequent valid receive descriptor writes the packet data.

```text
29   DE   Descriptor Error
                   See the CTXT bit description for more information about how to use the DE bit along with CTXT bit.

28:0   Rsvd   Reserved
```

## 76.16 Programming  <sub>(PDF p.3995)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. This section provides the instructions for initializing the DMA or MAC registers in the proper sequence.

### 76.16.1 Initializing DMA  <sub>(PDF p.3995)</sub>

Perform these steps to initialize DMA:
1. Provide a software reset. This resets all the MAC internal registers and logic (bit-0 of DMA_Mode).
2. Wait for the reset process (poll bit 0 of DMA_Mode which is only clears after the reset operation completes) to complete.
3. Program these fields to initialize DMA_SysBus_Mode:
   - a. DMA_SysBus_Mode[AAL]
   - b. Fixed burst or undefined burst
   - c. Burst mode values in case of AHB bus interface, OSR_LMT in case of AXI bus interface.
   - d. Select the maximum burst length possible on the AXI bus (bits [7:1]), if fixed length value is enabled.
4. Create a descriptor list for a transmit and receive. Also, ensure that DMA (write 1 to bit 31 of descriptor TDES3/RDES3) owns the descriptors. See Descriptors for more information about descriptors.
5. Program the transmit and receive ring length registers (DMA_CH(#i)_TxDesc_Ring_Length (for i = 0; i <= 1) and DMA_CH(#i)_RxDesc_Ring_Length (for i = 0; i <= 1)). The programmed ring length must be at least 4.

NOTE The descriptor address from the start to the end of the ring must not cross the 4 GB boundary.

6. Initialize the receive and transmit descriptor list address with the base address of the transmit and receive descriptor (DMA_CH(#i)_TxDesc_List_Address (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1), DMA_CH(#i)_RxDesc_List_Address (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1)). Also, program the transmit and receive tail pointer registers that indicates DMA about the available descriptors (DMA_CH(#i)_TxDesc_Tail_Pointer (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) and DMA_CH(#i)_RxDesc_Tail_Pointer (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1)).

NOTE For 40-bit or 48-bit addressing mode, program the higher address List registers (DMA_CH[n]_TxDesc_List_HAddress, DMA_CH[n]_RxDesc_List_HAddress).

The tailpointer registers must advance to the location immediately after the descriptors that are set so that DMA is aware that the additional descriptors are available.

7. Program the settings of these registers for the parameters like maximum burst-length (PBL) which DMA initiates, descriptor skip lengths, OSP in case of TxDMA, RBSZ in case of RxDMA, and so on:
- DMA_CH(#i)_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1)
- DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1)
- DMA_CH(#i)_RX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1)
8. Program the DMA_CH(#i)_Interrupt_Enable (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register to enable the interrupts.
9. Write 1 to SR (bit 0) of the DMA_CH(#i)_RX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1) and ST (bit 0) of the DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register to start the receive and transmit DMAs.
10. Repeat steps 4 to 9 for all the transit DMA and receive DMA channels selected in the hardware.

### 76.16.2 Initializing MTL registers  <sub>(PDF p.3996)</sub>

The transaction layer (MTL) registers must initialize to establish the transmit and receive operating modes and commands. Perform these steps to initialize the MTL registers:
1. Program MTL_Operation_Mode[SCHALG] and MTL_Operation_Mode[RAA] to initialize the MTL operation in case of multiple transit and receive queues.
2. Program the receive queue to DMA mapping in MTL_RxQ_DMA_Map0.
3. Program these fields to initialize the mode of operation in MTL_TxQ0_Operation_Mode.
   - a. MTL_TxQ0_Operation_Mode[TSF] or MTL_TxQ0_Operation_Mode[TTC] in case of Threshold mode.
   - b. MTL_TxQ0_Operation_Mode[TXQEN] to value 2'b10 to enable transmit queue0.
   - c. MTL_TxQ0_Operation_Mode[TQS]
4. Program these fields to initialize the mode of operation in MTL_RxQ0_Operation_Mode:
   - a. MTL_RxQ0_Operation_Mode[RSF] or MTL_RxQ0_Operation_Mode[RTC] in case of Threshold mode.
   - b. Flow control activation and de-activation thresholds for MTL receive FIFO (MTL_RxQ0_Operation_Mode[RFA] and MTL_RxQ0_Operation_Mode[RFD]).
   - c. Error Packet and undersized good Packet forwarding enable (MTL_RxQ0_Operation_Mode[FEP] and MTL_RxQ0_Operation_Mode[FUP]).
   - d. MTL_RxQ0_Operation_Mode[RQS]
5. Repeat previous two steps for all MTL transit and receive queues selected in the configuration.

### 76.16.3 Initializing MAC  <sub>(PDF p.3997)</sub>

The MAC configuration registers establish the operating mode of MAC. These registers must initialize before initializing DMA. You can perform these MAC initialization operations after DMA initialization. If the MAC initialization completes before DMA is configured, enable the MAC receiver (last step in the following sequence) only after the DMA is active. Otherwise, the received frames fill the receive FIFO and overflow.
1. Provide the MAC address registers: MAC_Address0_High and MAC_Address0_Low. If more than one MAC address is enabled, , program the MAC addresses appropriately.
2. Program these fields to set the appropriate filters for the incoming frames in MAC_Packet_Filter:
   - a. Receive all
   - b. Promiscuous mode
   - c. Hash or perfect filter
   - d. Unicast, multicast, broadcast, and control frames filter settings
3. Program these fields for proper flow control in MAC_Q0_Tx_Flow_Ctrl:
   - a. Pause time and other Pause frame control bits
   - b. Transmit flow control bits
   - c. Flow control busy
4. Program MAC_Interrupt_Enable as required, and if applicable, for your configuration.
5. Program the appropriate fields in MAC_Configuration. For example Inter-packet gap when transmission and jabber disable.
6. Write 1 to MAC_Configuration[RE] and MAC_Configuration[TE] to start the MAC transmitter and receiver.

### 76.16.4 Performing normal receive and transmit operation  <sub>(PDF p.3997)</sub>

During normal operation of the module, read the normal and transmit interrupts, poll the descriptors, suspend the DMA (if it does not own descriptors), and read the values of the current host transmitter or receiver descriptor pointers for debugging. For normal operation, perform these steps:
1. Read the interrupt status for normal transmit and receive interrupts. Then poll the descriptors, read the status of the descriptor which the host owns (either transmit or receive).
2. Set appropriate values for the descriptors, ensure that the DMA owns the transmit and receive descriptors to resume the data transmission and reception.
3. If DMA does not own the descriptors (or no descriptor is available), DMA enters into SUSPEND state. The transmission or reception can resume by freeing the descriptors and writing the descriptor tail pointer to Tx/Rx tail pointer register (DMA_CH[n]_TxDesc_Tail_Pointer and DMA_CH[n]_RxDesc_Tail_Pointer).
4. Read the current host transmitter or receiver descriptor address pointer values for the debug process (DMA_CH[n]_Current_App_TxDesc and DMA_CH[n]_Current_App_RxDesc register).
5. Read the current host transmit buffer address pointer and receive buffer address pointer values for the debug process (Register DMA_CH[n]_Current_App_TxBuffer and DMA_CH[n]_Cur-rent_App_RxBuffer).

### 76.16.5 Stopping and starting transmission  <sub>(PDF p.3997)</sub>

Perform these steps to pause the transmission for some time. The steps are provided for channel 0.
1. Write 0 to bit 0 (ST) of DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register to disable the transmit DMA (if applicable) .
2. Wait for any previous frame transmissions to complete. Read the appropriate fields of MTL_TxQ0_Debug (MTL_TxQ0_Debug[TRCSTS] is not 01 and MTL_TxQ0_Debug[TXQSTS] = 0) to check this.

3. Write 0 to MAC_Configuration[RE] and MAC_Configuration[TE] to disable the MAC transmitter and MAC receiver.
4. Disable the receive DMA (if applicable), after you ensure that the data in the receive FIFO transfers to the system memory (read the appropriate fields MTL_RxQ0_Debug[PRXQ] = 0 and MTL_RxQ0_Debug[RXQSTS] = 00).
5. Ensure that both the transit queue and receive queue are empty (MTL_TxQ0_Debug[TXQSTS] = 0 and MTL_RxQ0_Debug[RXQSTS] = 0).
6. Restart the operation by first starting the DMAs, and then enable the MAC transmitter and receiver.

NOTE
- Do not change the configuration (such as duplex mode, speed, port, or loop back) when the MAC is actively transmitting or receiving. You can change these parameters only when the MAC transmitter and receiver are not active.

- Similarly, do not change the DMA related configuration when transmit and receive DMA are active.

### 76.16.6 Programming guidelines for switching to new descriptor list in RxDMA  <sub>(PDF p.3998)</sub>

Switching to a new descriptor list is different in the receive DMA as compared to the transit DMA. It is permitted when the RxDMA is in SUSPEND state as described below:
- RxDMA prepares the descriptors in advance.
- If the RxDMA goes to SUSPEND state because the descriptors are not available, a major failure occurs (you are not able to free the filled-up descriptors or buffers). If this issue does not rectify immediately, frames will be lost because of an RxFIFO overflow. Therefore, you can create a new descriptor list and program the RxDMA to start using it immediately, without going into STOP state.

### 76.16.7 Programming guidelines for multi-channel multi-queuing  <sub>(PDF p.3998)</sub>

#### 76.16.7.1 Transmit  <sub>(PDF p.3998)</sub>

1. Program the transmit queue size in TQS field of MTL_TxQ[n]_Operation_Mode register. Based on the value programmed in TQS field, you can determine the queue size. In the transmit operation, the number of channels is equal to the number of the queues, because of this reason, the channel-to-queue mapping is fixed.
2. Enable the queue in TXQEN in the corresponding MTL_TxQ[n]_Operation_Mode register to use the queue. In DMA configurations, enable the ST field of DMA_CH[n]_Tx_Con-trol register and corresponding TXQEN in MTL_TxQ[n]_Operation Mode register.
3. Program the scheduling method in MTL_Operation_Mode[SCHALG].
4. Program MTL_TxQ[n]_Quantum_Weight register for DCB queue per the selected algorithm. In case of CBS algorithm in AVB queues program the MTL_TxQ[n]_ETS_Control, MTL_TxQ[n]_SendSlopeCredit, MTL_TxQ[n]_HiCredit, and MTL_TxQ[n]_LoCredit registers as required.
5. Program the MAC_TxQ_Prty_Map0 register to assign a fixed priority to the queue, if DCB is enabled and PFC function is required. You can use this assigned priority to determine if the corresponding queue must stop transmitting packet on the basis of the received PFC packet.

#### 76.16.7.2 Receive  <sub>(PDF p.3998)</sub>

1. Program the receive queue size in RQS field of MTL_RxQ[n]_Operation_Mode register. Determine the size of the queue, based on the value programmed in RQS field.
2. Enable the receive queues 0 to 7 in the fields RXQ0EN to RXQ7EN in MAC_RxQ_Ctrl0 for AV or DCB. In DMA configurations, SR bit of statically or dynamically map DMA_CH[n]_Rx_Control register and the corresponding RXQ[n]_EN in MAC_RxQ_Ctrl0 is enabled.

3. Based on these packet types MAC routes the receive packets to the receive queues :
   - a. AV PTP packets: Based on the programming of MAC_RxQ_Ctrl1[PTPQ].
   - b. AV untagged control packets: Based on the programming of MAC_RxQ_Ctrl1[AVCPQ].
   - c. Data center bridging (DCB) related link layer discovery protocol (LLDP) packets. Program DCBCPQ in MAC_RxQ_Ctrl1 to indicate MAC which queue should get the DCB packets.
   - d. VLAN tag priority field in VLAN tagged packets: Program PSRQ7-0 of the MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 register for routing the tagged packets based on the received packets USP (user priority) field to the receive queues 0 to 7.
   - e. Route the AV tagged control and data packets based on PSRQ field of MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 registers.

NOTE The priorities set in PSRQ7-0 must be unique.

4. If multiple receive DMA channels are enabled, you must perform the following programming for proper arbitration and mapping:
   - a. Program MTL_Operation_Mode[RAA] to select the arbitration algorithm to decide which RxQ is read out from the RxFIFO memory.
   - b. Program the MTL_RxQ[n]_Control register to decide the weights and the packet arbitration for each RxQ.
   - c. If you program the static mapping in MTL_RxQ_DMA_Map[n] register (RXQ[n]DADMACH becomes 0), fields RXQx2DMA and others are programmed to select the channel to map each queue.
   - d. Write 1 to RXQ[n]DADMACH field in MTL_RxQ_DMA_Map0 to select the dynamic mapping of packets in each receive queue.
   - e. In dynamic channel mapping, the value of DCS field in the lowest MAC address register decides the routing of a packet to a specific RxDMA channel.

##### 76.16.7.2.1 Programming guidelines for recovering from DMA channel failure  <sub>(PDF p.3999)</sub>

When the DMA channel issues a bus error, follow these steps to recover from the failure. Recovering from the receive DMA channel failure. Perform these steps if you get bus error in the receive DMA channel:
1. Write 1 to DMA_CH0_Rx_Control[RPF]. This flushes all the packets one after the other. This step is optional. However, writing 1 to this field prevents head-of-line blocking in the receive queues when packets sent to the RXDMA are stopped due to the bus error.
2. Re-program the specific registers of the DMA channel.
3. Start the DMA channel. Recovering from the transmit DMA channel failure.
1. Stop the specific DMA channel, even if it is in active state.
2. Flush the corresponding MTL queue.
3. Re-program the specific registers of the DMA channel.
4. Start the DMA channel.

NOTE Due to the known limitations in the design, reprogramming the DMA channel registers might not be always successful in recovering from a bus error. If the module is not fully functional after reprogramming the DMA, you can issue a soft reset to recover from the bus error.

### 76.16.8 Programming guidelines for GMII link state transitions  <sub>(PDF p.4000)</sub>

#### 76.16.8.1 Transmit and receive clocks running when link down  <sub>(PDF p.4000)</sub>

Perform these steps when the link is down but the transmit and receive clocks are running:

NOTE The steps are provided for channel 0.

1. Write 0 to bit 0 (ST) of DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register to disable the transmit DMA (if applicable).
2. Write 0 to MAC_Configuration[RE] to disable the MAC receiver.
3. Wait for any previous frame transmissions to complete. You can check this by reading the appropriate fields of MTL_TxQ0_Debug (MTL_TxQ0_Debug[TRCSTS] is not 01) or, flush the Tx FIFO for faster empty operation.
4. Write 0 to MAC_Configuration[TE] to disable the MAC transmitter.
5. Make sure that both the transit queue and receive queue are empty (MTL_TxQ0_Debug[TXQSTS] and MTL_RxQ0_Debug[RXQSTS] are 0).
6. Read the PHY registers to know the latest configuration and accordingly program the MAC registers, after the link is up.
7. Start the transit DMA to restart the operation, and then enable the MAC transmitter and receiver. You do not disable the receive DMA because the receiver is disabled and the FIFO does not get any data in the receive FIFO.

#### 76.16.8.2 Transmit and receive clocks stopped when link down  <sub>(PDF p.4000)</sub>

Perform these steps when the link is down and the transmit and receive clocks are stopped:

NOTE The steps are provided for channel 0.

1. Write 0 to MAC_Configuration[RE] and MAC_Configuration[TE] to disable the MAC transmitter and receiver. This does not take effect immediately as the clocks are absent.
2. Wait until the link is up and the clocks are restored.
3. Wait for the transfer of any partial frame, if any to complete at time of stopping of the transmit or receive clock. To check this, read MAC_Debug (should be all-zero). Some old packets may still remain in the TXFIFO because the MAC transmitter is stopped.
4. Read the PHY registers to know the latest operating mode and accordingly program the MAC registers.
5. Write 1 to MAC_Configuration[RE] and MAC_Configuration[TE] to restart the MAC transmitter and receiver.

## 76.17 GMAC register descriptions  <sub>(PDF p.4009)</sub>

### 76.17.1 GMAC memory map  <sub>(PDF p.4010)</sub>

**Base addresses**

- GMAC_0 base address: 4048_4000h
- GMAC_1 base address: 4048_8000h

"Detail" column: `main` = described in this file, `adv` = optional feature, described in the matching *_advanced.md file.

| Offset | Register | Width | Access | Reset | Detail |
|---|---|---|---|---|---|
| `0h` | MAC Configuration (MAC_Configuration) | 32 | RW | `0000_0000h` | main |
| `4h` | MAC Extended Configuration (MAC_Ext_Configuration) | 32 | RW | `0000_0000h` | main |
| `8h` | MAC Packet Filter (MAC_Packet_Filter) | 32 | RW | `0000_0000h` | main |
| `Ch` | MAC Watchdog Timeout (MAC_Watchdog_Timeout) | 32 | RW | `0000_0000h` | main |
| `10h` | MAC Hash Table First 32 Bits (MAC_Hash_Table_Reg0) | 32 | RW | `0000_0000h` | main |
| `14h` | MAC Hash Table Second 32 Bits (MAC_Hash_Table_Reg1) | 32 | RW | `0000_0000h` | main |
| `18h` | MAC Hash Table Third 32 Bits (MAC_Hash_Table_Reg2) | 32 | RW | `0000_0000h` | main |
| `1Ch` | MAC Hash Table Fourth 32 Bits (MAC_Hash_Table_Reg3) | 32 | RW | `0000_0000h` | main |
| `20h` | MAC Hash Table Fifth 32 Bits (MAC_Hash_Table_Reg4) | 32 | RW | `0000_0000h` | main |
| `24h` | MAC Hash Table Sixth 32 Bits (MAC_Hash_Table_Reg5) | 32 | RW | `0000_0000h` | main |
| `28h` | MAC Hash Table Seventh 32 Bits (MAC_Hash_Table_Reg6) | 32 | RW | `0000_0000h` | main |
| `2Ch` | MAC Hash Table Eighth 32 Bits (MAC_Hash_Table_Reg7) | 32 | RW | `0000_0000h` | main |
| `50h` | MAC VLAN Tag Control (MAC_VLAN_Tag_Ctrl) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Data (MAC_VLAN_Tag_Data) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 0 (MAC_VLAN_Tag_Filter0) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 1 (MAC_VLAN_Tag_Filter1) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 10 (MAC_VLAN_Tag_Filter10) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 11 (MAC_VLAN_Tag_Filter11) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 12 (MAC_VLAN_Tag_Filter12) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 13 (MAC_VLAN_Tag_Filter13) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 14 (MAC_VLAN_Tag_Filter14) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 15 (MAC_VLAN_Tag_Filter15) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 16 (MAC_VLAN_Tag_Filter16) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 17 (MAC_VLAN_Tag_Filter17) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 18 (MAC_VLAN_Tag_Filter18) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 19 (MAC_VLAN_Tag_Filter19) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 2 (MAC_VLAN_Tag_Filter2) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 20 (MAC_VLAN_Tag_Filter20) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 21 (MAC_VLAN_Tag_Filter21) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 22 (MAC_VLAN_Tag_Filter22) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 23 (MAC_VLAN_Tag_Filter23) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 24 (MAC_VLAN_Tag_Filter24) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 25 (MAC_VLAN_Tag_Filter25) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 26 (MAC_VLAN_Tag_Filter26) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 27 (MAC_VLAN_Tag_Filter27) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 28 (MAC_VLAN_Tag_Filter28) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 29 (MAC_VLAN_Tag_Filter29) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 3 (MAC_VLAN_Tag_Filter3) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 30 (MAC_VLAN_Tag_Filter30) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 31 (MAC_VLAN_Tag_Filter31) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 4 (MAC_VLAN_Tag_Filter4) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 5 (MAC_VLAN_Tag_Filter5) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 6 (MAC_VLAN_Tag_Filter6) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 7 (MAC_VLAN_Tag_Filter7) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 8 (MAC_VLAN_Tag_Filter8) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 9 (MAC_VLAN_Tag_Filter9) | 32 | RW | `0000_0000h` | adv |
| `58h` | MAC VLAN Hash Table (MAC_VLAN_Hash_Table) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion Or Replacement (MAC_VLAN_Incl) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 0 (MAC_VLAN_Incl0) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 1 (MAC_VLAN_Incl1) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 2 (MAC_VLAN_Incl2) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 3 (MAC_VLAN_Incl3) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 4 (MAC_VLAN_Incl4) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 5 (MAC_VLAN_Incl5) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 6 (MAC_VLAN_Incl6) | 32 | RW | `0000_0000h` | adv |
| `60h` | MAC VLAN Inclusion 7 (MAC_VLAN_Incl7) | 32 | RW | `0000_0000h` | adv |
| `64h` | Inner VLAN Tag Inclusion Or Replacement (MAC_Inner_VLAN_Incl) | 32 | RW | `0000_0000h` | adv |
| `70h` | MAC Q0 Tx Flow Control (MAC_Q0_Tx_Flow_Ctrl) | 32 | RW | `0000_0000h` | main |
| `74h` | MAC Q1 Tx Flow Control (MAC_Q1_Tx_Flow_Ctrl) | 32 | RW | `0000_0000h` | main |
| `78h` | MAC Q2 Tx Flow Control (MAC_Q2_Tx_Flow_Ctrl) | 32 | RW | `0000_0000h` | main |
| `90h` | MAC Receive Flow Control (MAC_Rx_Flow_Ctrl) | 32 | RW | `0000_0000h` | main |
| `94h` | MAC Rx Queue Control 4 (MAC_RxQ_Ctrl4) | 32 | RW | `0000_0000h` | main |
| `98h` | MAC Tx Queue Parity Map 0 (MAC_TxQ_Prty_Map0) | 32 | RW | `0000_0000h` | main |
| `A0h` | MAC Rx Queue Control 0 (MAC_RxQ_Ctrl0) | 32 | RW | `0000_0000h` | main |
| `A4h` | MAC Rx Queue Control 1 (MAC_RxQ_Ctrl1) | 32 | RW | `0000_0000h` | main |
| `A8h` | MAC Rx Queue Control 2 (MAC_RxQ_Ctrl2) | 32 | RW | `0000_0000h` | main |
| `B0h` | MAC Interrupt Status (MAC_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `B4h` | MAC Interrupt Enable (MAC_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `B8h` | MAC Rx Transmit Status (MAC_Rx_Tx_Status) | 32 | RW | `0000_0000h` | main |
| `F8h` | MAC Physical Interface Control Status (MAC_PHYIF_Control_Status) | 32 | RW | `0000_0000h` | main |
| `110h` | MAC Version (MAC_Version) | 32 | R | `0000_1052h` | main |
| `114h` | MAC Debug (MAC_Debug) | 32 | R | `0000_0000h` | main |
| `11Ch` | MAC Hardware Feature 0 (MAC_HW_Feature0) | 32 | R | `0E09_5337h` | main |
| `120h` | MAC Hardware Feature 1 (MAC_HW_Feature1) | 32 | R | `431B_29E7h` | main |
| `124h` | MAC Hardware Feature 2 (MAC_HW_Feature2) | 32 | R | `0408_2082h` | main |
| `128h` | MAC Hardware Feature 3 (MAC_HW_Feature3) | 32 | R | `2C37_1635h` | main |
| `140h` | MAC DPP FSM Interrupt Status (MAC_DPP_FSM_Interrupt_Status) | 32 | RW | `0000_0000h` | adv |
| `148h` | MAC FSM Control (MAC_FSM_Control) | 32 | RW | `0000_0000h` | adv |
| `14Ch` | MAC FSM ACT Timer (MAC_FSM_ACT_Timer) | 32 | RW | `0000_0000h` | adv |
| `150h` | SCS REG 1 (SCS_REG1) | 32 | RW | `0000_0000h` | adv |
| `200h` | MAC MDIO Address (MAC_MDIO_Address) | 32 | RW | `0000_0000h` | main |
| `204h` | MAC MDIO Data (MAC_MDIO_Data) | 32 | RW | `0000_0000h` | main |
| `210h` | MAC ARP Address (MAC_ARP_Address) | 32 | RW | `0000_0000h` | main |
| `230h` | MAC CSR Software Control (MAC_CSR_SW_Ctrl) | 32 | RW | `0000_0000h` | main |
| `234h` | MAC FPE Control STS (MAC_FPE_CTRL_STS) | 32 | RW | `0000_0000h` | adv |
| `238h` | MAC Extended Configuration 1 (MAC_Ext_Cfg1) | 32 | RW | `0002_0002h` | main |
| `240h` | MAC Presentation Time (MAC_Presn_Time_ns) | 32 | R | `0000_0000h` | adv |
| `244h` | MAC Presentation Time Update (MAC_Presn_Time_Updt) | 32 | RW | `0000_0000h` | adv |
| `300h` | MAC Address 0 High (MAC_Address0_High) | 32 | RW | `8000_FFFFh` | main |
| `304h` | MAC Address 0 Low (MAC_Address0_Low) | 32 | RW | `FFFF_FFFFh` | main |
| `308h` | MAC Address 1 High (MAC_Address1_High) | 32 | RW | `0000_FFFFh` | main |
| `30Ch` | MAC Address 1 Low (MAC_Address1_Low) | 32 | RW | `FFFF_FFFFh` | main |
| `310h` | MAC Address 2 High (MAC_Address2_High) | 32 | RW | `0000_FFFFh` | main |
| `314h` | MAC Address 2 Low (MAC_Address2_Low) | 32 | RW | `FFFF_FFFFh` | main |
| `700h` | MMC Control (MMC_Control) | 32 | RW | `0000_0000h` | main |
| `704h` | MMC Receive Interrupt (MMC_Rx_Interrupt) | 32 | R | `0000_0000h` | main |
| `708h` | MMC Transmit Interrupt (MMC_Tx_Interrupt) | 32 | R | `0000_0000h` | main |
| `70Ch` | MMC Receive Interrupt Mask (MMC_Rx_Interrupt_Mask) | 32 | RW | `0000_0000h` | main |
| `710h` | MMC Transmit Interrupt Mask (MMC_Tx_Interrupt_Mask) | 32 | RW | `0000_0000h` | main |
| `714h` | Transmit Octet Count Good Bad (Tx_Octet_Count_Good_Bad) | 32 | R | `0000_0000h` | main |
| `718h` | Transmit Packet Count Good Bad (Tx_Packet_Count_Good_Bad) | 32 | R | `0000_0000h` | main |
| `71Ch` | Transmit Broadcast Packets Good (Tx_Broadcast_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `720h` | Transmit Multicast Packets Good (Tx_Multicast_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `724h` | Transmit 64-Octet Packets Good Bad (Tx_64Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `728h` | Transmit 65 to 127 Octet Packets Good Bad (Tx_65To127Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `72Ch` | Transmit 128 to 255 Octet Packets Good Bad (Tx_128To255Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `730h` | Transmit 256 to 511 Octet Packets Good Bad (Tx_256To511Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `734h` | Transmit 512 to 1023 Octet Packets Good Bad (Tx_512To1023Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `738h` | Transmit 1024 to Max Octet Packets Good Bad (Tx_1024ToMaxOctets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `73Ch` | Transmit Unicast Packets Good Bad (Tx_Unicast_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `740h` | Transmit Multicast Packets Good Bad (Tx_Multicast_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `744h` | Transmit Broadcast Packets Good Bad (Tx_Broadcast_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `748h` | Transmit Underflow Error Packets (Tx_Underflow_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `74Ch` | Transmit Single Collision Good Packets (Tx_Single_Collision_Good_Packets) | 32 | R | `0000_0000h` | adv |
| `750h` | Transmit Multiple Collision Good Packets (Tx_Multiple_Collision_Good_Packets) | 32 | R | `0000_0000h` | adv |
| `754h` | Transmit Deferred Packets (Tx_Deferred_Packets) | 32 | R | `0000_0000h` | adv |
| `758h` | Transmit Late Collision Packets (Tx_Late_Collision_Packets) | 32 | R | `0000_0000h` | adv |
| `75Ch` | Transmit Excessive Collision Packets (Tx_Excessive_Collision_Packets) | 32 | R | `0000_0000h` | adv |
| `760h` | Transmit Carrier Error Packets (Tx_Carrier_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `764h` | Transmit Octet Count Good (Tx_Octet_Count_Good) | 32 | R | `0000_0000h` | main |
| `768h` | Transmit Packet Count Good (Tx_Packet_Count_Good) | 32 | R | `0000_0000h` | main |
| `76Ch` | Transmit Excessive Deferral Error (Tx_Excessive_Deferral_Error) | 32 | R | `0000_0000h` | main |
| `770h` | Transmit Pause Packets (Tx_Pause_Packets) | 32 | R | `0000_0000h` | adv |
| `774h` | Transmit VLAN Packets Good (Tx_VLAN_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `778h` | Transmit O Size Packets Good (Tx_OSize_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `780h` | Receive Packets Count Good Bad (Rx_Packets_Count_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `784h` | Receive Octet Count Good Bad (Rx_Octet_Count_Good_Bad) | 32 | R | `0000_0000h` | main |
| `788h` | Receive Octet Count Good (Rx_Octet_Count_Good) | 32 | R | `0000_0000h` | main |
| `78Ch` | Receive Broadcast Packets Good (Rx_Broadcast_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `790h` | Receive Multicast Packets Good (Rx_Multicast_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `794h` | Receive CRC Error Packets (Rx_CRC_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `798h` | Receive Alignment Error Packets (Rx_Alignment_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `79Ch` | Receive Runt Error Packets (Rx_Runt_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `7A0h` | Receive Jabber Error Packets (Rx_Jabber_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `7A4h` | Receive Undersize Packets Good (Rx_Undersize_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `7A8h` | Receive Oversize Packets Good (Rx_Oversize_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `7ACh` | Receive 64 Octets Packets Good Bad (Rx_64Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7B0h` | Receive 65 to 127 Octets Packets Good Bad (Rx_65To127Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7B4h` | Receive 128 to 255 Octets Packets Good Bad (Rx_128To255Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7B8h` | Receive 256 to 511 Octets Packets Good Bad (Rx_256To511Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7BCh` | Receive 512 to 1023 Octets Packets Good Bad (Rx_512To1023Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7C0h` | Receive 1024 to Max Octets Packets Good Bad (Rx_1024ToMaxOctets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7C4h` | Receive Unicast Packets Good (Rx_Unicast_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `7C8h` | Receive Length Error Packets (Rx_Length_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `7CCh` | Receive Out of Range Type Packet (Rx_Out_Of_Range_Type_Packets) | 32 | R | `0000_0000h` | adv |
| `7D0h` | Receive Pause Packets (Rx_Pause_Packets) | 32 | R | `0000_0000h` | adv |
| `7D4h` | Receive FIFO Overflow Packets (Rx_FIFO_Overflow_Packets) | 32 | R | `0000_0000h` | adv |
| `7D8h` | Receive VLAN Packets Good Bad (Rx_VLAN_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7DCh` | Receive Watchdog Error Packets (Rx_Watchdog_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `7E0h` | Receive Error Packets (Rx_Receive_Error_Packets) | 32 | R | `0000_0000h` | adv |
| `7E4h` | Receive Control Packets Good (Rx_Control_Packets_Good) | 32 | R | `0000_0000h` | adv |
| `8A0h` | MMC Transmit FPE Fragment Counter Interrupt Status (MMC_FPE_Tx_Interrupt) | 32 | R | `0000_0000h` | adv |
| `8A4h` | MMC FPE Transmit Interrupt Mask (MMC_FPE_Tx_Interrupt_Mask) | 32 | RW | `0000_0000h` | adv |
| `8A8h` | Transmit FPE Fragment Counter (MMC_Tx_FPE_Fragment_Cntr) | 32 | R | `0000_0000h` | adv |
| `8ACh` | Transmit Hold Request Counter (MMC_Tx_Hold_Req_Cntr) | 32 | R | `0000_0000h` | main |
| `8C0h` | MMC Receive Packet Assembly Error Counter Interrupt Status (MMC_FPE_Rx_Interrupt) | 32 | R | `0000_0000h` | adv |
| `8C4h` | MMC FPE Receive Interrupt Mask (MMC_FPE_Rx_Interrupt_Mask) | 32 | RW | `0000_0000h` | adv |
| `8C8h` | MMC Receive Packet Assembly Error Counter (MMC_Rx_Packet_Assembly_Err_Cntr) | 32 | R | `0000_0000h` | main |
| `8CCh` | MMC Receive Packet SMD Error Counter (MMC_Rx_Packet_SMD_Err_Cntr) | 32 | R | `0000_0000h` | main |
| `8D0h` | MMC Receive Packet Assembly OK Counter (MMC_Rx_Packet_Assembly_OK_Cntr) | 32 | R | `0000_0000h` | main |
| `8D4h` | MMC Receive FPE Fragment Counter (MMC_Rx_FPE_Fragment_Cntr) | 32 | R | `0000_0000h` | adv |
| `900h` | MAC Layer 3 Layer 4 Control 0 (MAC_L3_L4_Control0) | 32 | RW | `0000_0000h` | adv |
| `904h` | MAC Layer 4 Address 0 (MAC_Layer4_Address0) | 32 | RW | `0000_0000h` | adv |
| `910h` | MAC Layer 3 Address 0 Reg 0 (MAC_Layer3_Addr0_Reg0) | 32 | RW | `0000_0000h` | adv |
| `914h` | MAC Layer 3 Address 1 Reg 0 (MAC_Layer3_Addr1_Reg0) | 32 | RW | `0000_0000h` | adv |
| `918h` | MAC Layer 3 Address 2 Reg 0 (MAC_Layer3_Addr2_Reg0) | 32 | RW | `0000_0000h` | adv |
| `91Ch` | MAC Layer 3 Address 3 Reg 0 (MAC_Layer3_Addr3_Reg0) | 32 | RW | `0000_0000h` | adv |
| `930h` | MAC Layer 3 Layer 4 Control 1 (MAC_L3_L4_Control1) | 32 | RW | `0000_0000h` | adv |
| `934h` | MAC Layer 4 Address 1 (MAC_Layer4_Address1) | 32 | RW | `0000_0000h` | adv |
| `940h` | MAC Layer 3 Address 0 Reg 1 (MAC_Layer3_Addr0_Reg1) | 32 | RW | `0000_0000h` | adv |
| `944h` | MAC Layer 3 Address 1 Reg 1 (MAC_Layer3_Addr1_Reg1) | 32 | RW | `0000_0000h` | adv |
| `948h` | MAC Layer 3 Address 2 Reg 1 (MAC_Layer3_Addr2_Reg1) | 32 | RW | `0000_0000h` | adv |
| `94Ch` | MAC Layer 3 Address 3 Reg 1 (MAC_Layer3_Addr3_Reg1) | 32 | RW | `0000_0000h` | adv |
| `960h` | MAC Layer 3 Layer 4 Control 2 (MAC_L3_L4_Control2) | 32 | RW | `0000_0000h` | adv |
| `964h` | MAC Layer 4 Address 2 (MAC_Layer4_Address2) | 32 | RW | `0000_0000h` | adv |
| `970h` | MAC Layer 3 Address 0 Reg 2 (MAC_Layer3_Addr0_Reg2) | 32 | RW | `0000_0000h` | adv |
| `974h` | MAC Layer 3 Address 1 Reg 2 (MAC_Layer3_Addr1_Reg2) | 32 | RW | `0000_0000h` | adv |
| `978h` | MAC Layer 3 Address 2 Reg 2 (MAC_Layer3_Addr2_Reg2) | 32 | RW | `0000_0000h` | adv |
| `97Ch` | MAC Layer 3 Address 3 Reg 2 (MAC_Layer3_Addr3_Reg2) | 32 | RW | `0000_0000h` | adv |
| `990h` | MAC Layer 3 Layer 4 Control 3 (MAC_L3_L4_Control3) | 32 | RW | `0000_0000h` | adv |
| `994h` | MAC Layer 4 Address 3 (MAC_Layer4_Address3) | 32 | RW | `0000_0000h` | adv |
| `9A0h` | MAC Layer 3 Address 0 Reg 3 (MAC_Layer3_Addr0_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9A4h` | MAC Layer 3 Address 1 Reg 3 (MAC_Layer3_Addr1_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9A8h` | MAC Layer 3 Address 2 Reg 3 (MAC_Layer3_Addr2_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9ACh` | MAC Layer 3 Address 3 Reg 3 (MAC_Layer3_Addr3_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9C0h` | MAC Layer 3 Layer 4 Control 4 (MAC_L3_L4_Control4) | 32 | RW | `0000_0000h` | adv |
| `9C4h` | MAC Layer 4 Address 4 (MAC_Layer4_Address4) | 32 | RW | `0000_0000h` | adv |
| `9D0h` | MAC Layer 3 Address 0 Reg 4 (MAC_Layer3_Addr0_Reg4) | 32 | RW | `0000_0000h` | adv |
| `9D4h` | MAC Layer 3 Address 1 Reg 4 (MAC_Layer3_Addr1_Reg4) | 32 | RW | `0000_0000h` | adv |
| `9D8h` | MAC Layer 3 Address 2 Reg 4 (MAC_Layer3_Addr2_Reg4) | 32 | RW | `0000_0000h` | adv |
| `9DCh` | MAC Layer 3 Address 3 Reg 4 (MAC_Layer3_Addr3_Reg4) | 32 | RW | `0000_0000h` | adv |
| `9F0h` | MAC Layer 3 Layer 4 Control 5 (MAC_L3_L4_Control5) | 32 | RW | `0000_0000h` | adv |
| `9F4h` | MAC Layer 4 Address 5 (MAC_Layer4_Address5) | 32 | RW | `0000_0000h` | adv |
| `A00h` | MAC Layer 3 Address 0 Reg 5 (MAC_Layer3_Addr0_Reg5) | 32 | RW | `0000_0000h` | adv |
| `A04h` | MAC Layer 3 Address 1 Reg 5 (MAC_Layer3_Addr1_Reg5) | 32 | RW | `0000_0000h` | adv |
| `A08h` | MAC Layer 3 Address 2 Reg 5 (MAC_Layer3_Addr2_Reg5) | 32 | RW | `0000_0000h` | adv |
| `A0Ch` | MAC Layer 3 Address 3 Reg 5 (MAC_Layer3_Addr3_Reg5) | 32 | RW | `0000_0000h` | adv |
| `A20h` | MAC Layer 3 Layer 4 Control 6 (MAC_L3_L4_Control6) | 32 | RW | `0000_0000h` | adv |
| `A24h` | MAC Layer 4 Address 6 (MAC_Layer4_Address6) | 32 | RW | `0000_0000h` | adv |
| `A30h` | MAC Layer 3 Address 0 Reg 6 (MAC_Layer3_Addr0_Reg6) | 32 | RW | `0000_0000h` | adv |
| `A34h` | MAC Layer 3 Address 1 Reg 6 (MAC_Layer3_Addr1_Reg6) | 32 | RW | `0000_0000h` | adv |
| `A38h` | MAC Layer 3 Address 2 Reg 6 (MAC_Layer3_Addr2_Reg6) | 32 | RW | `0000_0000h` | adv |
| `A3Ch` | MAC Layer 3 Address 3 Reg 6 (MAC_Layer3_Addr3_Reg6) | 32 | RW | `0000_0000h` | adv |
| `A50h` | MAC Layer 3 Layer 4 Control 7 (MAC_L3_L4_Control7) | 32 | RW | `0000_0000h` | adv |
| `A54h` | MAC Layer 4 Address 7 (MAC_Layer4_Address7) | 32 | RW | `0000_0000h` | adv |
| `A60h` | MAC Layer 3 Address 0 Reg 7 (MAC_Layer3_Addr0_Reg7) | 32 | RW | `0000_0000h` | adv |
| `A64h` | MAC Layer 3 Address 1 Reg 7 (MAC_Layer3_Addr1_Reg7) | 32 | RW | `0000_0000h` | adv |
| `A68h` | MAC Layer 3 Address 2 Reg 7 (MAC_Layer3_Addr2_Reg7) | 32 | RW | `0000_0000h` | adv |
| `A6Ch` | MAC Layer 3 Address 3 Reg 7 (MAC_Layer3_Addr3_Reg7) | 32 | RW | `0000_0000h` | adv |
| `A70h` | MAC Indirect Access Control (MAC_Indir_Access_Ctrl) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC Indirect Access Data (MAC_Indir_Access_Data) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 0 (MAC_TMRQ_Regs0) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 1 (MAC_TMRQ_Regs1) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 2 (MAC_TMRQ_Regs2) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 3 (MAC_TMRQ_Regs3) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 4 (MAC_TMRQ_Regs4) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 5 (MAC_TMRQ_Regs5) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 6 (MAC_TMRQ_Regs6) | 32 | RW | `0000_0000h` | main |
| `A74h` | MAC TMR Queue Regs 7 (MAC_TMRQ_Regs7) | 32 | RW | `0000_0000h` | main |
| `B00h` | MAC Timestamp Control (MAC_Timestamp_Control) | 32 | RW | `0000_2000h` | adv |
| `B04h` | MAC Sub Second Increment (MAC_Sub_Second_Increment) | 32 | RW | `0000_0000h` | adv |
| `B08h` | MAC System Time In Seconds (MAC_System_Time_Seconds) | 32 | R | `0000_0000h` | adv |
| `B0Ch` | MAC System Time In Nanoseconds (MAC_System_Time_Nanoseconds) | 32 | R | `0000_0000h` | adv |
| `B10h` | MAC System Time Seconds Update (MAC_System_Time_Seconds_Update) | 32 | RW | `0000_0000h` | adv |
| `B14h` | MAC System Time Nanoseconds Update (MAC_System_Time_Nanoseconds_Update) | 32 | RW | `0000_0000h` | adv |
| `B18h` | MAC Timestamp Addend (MAC_Timestamp_Addend) | 32 | RW | `0000_0000h` | adv |
| `B1Ch` | MAC System Time Higher Word In Seconds (MAC_System_Time_Higher_Word_Seconds) | 32 | RW | `0000_0000h` | adv |
| `B20h` | MAC Timestamp Status (MAC_Timestamp_Status) | 32 | R | `0000_0000h` | adv |
| `B30h` | MAC Transmit Timestamp Status In Nanoseconds (MAC_Tx_Timestamp_Status_Nanoseconds) | 32 | R | `0000_0000h` | adv |
| `B34h` | MAC Transmit Timestamp Status In Seconds (MAC_Tx_Timestamp_Status_Seconds) | 32 | R | `0000_0000h` | adv |
| `B50h` | MAC Timestamp Ingress Asymmetry Correction (MAC_Timestamp_Ingress_Asym_Corr) | 32 | RW | `0000_0000h` | adv |
| `B54h` | MAC Timestamp Egress Asymmetry Correction (MAC_Timestamp_Egress_Asym_Corr) | 32 | RW | `0000_0000h` | adv |
| `B58h` | MAC Timestamp Ingress Correction In Nanoseconds (MAC_Timestamp_Ingress_Corr_Nanosecond) | 32 | RW | `0000_0000h` | adv |
| `B5Ch` | MAC Timestamp Egress Correction In Nanoseconds (MAC_Timestamp_Egress_Corr_Nanosecond) | 32 | RW | `0000_0000h` | adv |
| `B60h` | MAC Timestamp Ingress Correction In Subnanoseconds (MAC_Timestamp_Ingress_Corr_Subnanosec) | 32 | RW | `0000_0000h` | adv |
| `B64h` | MAC Timestamp Egress Correction In Subnanoseconds (MAC_Timestamp_Egress_Corr_Subnanosec) | 32 | RW | `0000_0000h` | adv |
| `B68h` | MAC Timestamp Ingress Latency (MAC_Timestamp_Ingress_Latency) | 32 | R | `0000_0000h` | adv |
| `B6Ch` | MAC Timestamp Egress Latency (MAC_Timestamp_Egress_Latency) | 32 | R | `0000_0000h` | adv |
| `B70h` | MAC PPS Control (MAC_PPS_Control) | 32 | RW | `0000_0000h` | adv |
| `B80h` | MAC PPS0 Target Time In Seconds (MAC_PPS0_Target_Time_Seconds) | 32 | RW | `0000_0000h` | adv |
| `B84h` | MAC PPS0 Target Time In Nanoseconds (MAC_PPS0_Target_Time_Nanoseconds) | 32 | RW | `0000_0000h` | adv |
| `B88h` | MAC PPS0 Interval (MAC_PPS0_Interval) | 32 | RW | `0000_0000h` | adv |
| `B8Ch` | MAC PPS0 Width (MAC_PPS0_Width) | 32 | RW | `0000_0000h` | adv |
| `B90h` | MAC PPS1 Target Time In Seconds (MAC_PPS1_Target_Time_Seconds) | 32 | RW | `0000_0000h` | adv |
| `B94h` | MAC PPS1 Target Time In Nanoseconds (MAC_PPS1_Target_Time_Nanoseconds) | 32 | RW | `0000_0000h` | adv |
| `B98h` | MAC PPS1 Interval (MAC_PPS1_Interval) | 32 | RW | `0000_0000h` | adv |
| `B9Ch` | MAC PPS1 Width (MAC_PPS1_Width) | 32 | RW | `0000_0000h` | adv |
| `BA0h` | MAC PPS2 Target Time In Seconds (MAC_PPS2_Target_Time_Seconds) | 32 | RW | `0000_0000h` | adv |
| `BA4h` | MAC PPS2 Target Time In Nanoseconds (MAC_PPS2_Target_Time_Nanoseconds) | 32 | RW | `0000_0000h` | adv |
| `BA8h` | MAC PPS2 Interval (MAC_PPS2_Interval) | 32 | RW | `0000_0000h` | adv |
| `BACh` | MAC PPS2 Width (MAC_PPS2_Width) | 32 | RW | `0000_0000h` | adv |
| `BB0h` | MAC PPS3 Target Time In Seconds (MAC_PPS3_Target_Time_Seconds) | 32 | RW | `0000_0000h` | adv |
| `BB4h` | MAC PPS3 Target Time In Nanoseconds (MAC_PPS3_Target_Time_Nanoseconds) | 32 | RW | `0000_0000h` | adv |
| `BB8h` | MAC PPS3 Interval (MAC_PPS3_Interval) | 32 | RW | `0000_0000h` | adv |
| `BBCh` | MAC PPS3 Width (MAC_PPS3_Width) | 32 | RW | `0000_0000h` | adv |
| `C00h` | MTL Operation Mode (MTL_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `C08h` | MTL Debus Control (MTL_DBG_CTL) | 32 | RW | `0000_0000h` | main |
| `C0Ch` | MTL Debus Status (MTL_DBG_STS) | 32 | RW | `0000_0018h` | main |
| `C10h` | MTL FIFO Debug Data (MTL_FIFO_Debug_Data) | 32 | RW | `0000_0000h` | main |
| `C20h` | MTL Interrupt Status (MTL_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `C30h` | MTL Receive Queue DMA Map 0 (MTL_RxQ_DMA_Map0) | 32 | RW | `0000_0000h` | main |
| `C40h` | MTL TBS Control (MTL_TBS_CTRL) | 32 | RW | `0000_0000h` | adv |
| `C50h` | MTL EST Control (MTL_EST_Control) | 32 | RW | `0000_0000h` | adv |
| `C54h` | MTL EST Extended Control (MTL_EST_Ext_Control) | 32 | RW | `0000_0000h` | adv |
| `C58h` | MTL EST Status (MTL_EST_Status) | 32 | RW | `0000_0000h` | adv |
| `C60h` | MTL EST Scheduling Error (MTL_EST_Sch_Error) | 32 | RW | `0000_0000h` | adv |
| `C64h` | MTL EST Frame Size Error (MTL_EST_Frm_Size_Error) | 32 | RW | `0000_0000h` | adv |
| `C68h` | MTL EST Frame Size Capture (MTL_EST_Frm_Size_Capture) | 32 | R | `0000_0000h` | adv |
| `C70h` | MTL EST Interrupt Enable (MTL_EST_Intr_Enable) | 32 | RW | `0000_0000h` | adv |
| `C80h` | MTL EST GCL Control (MTL_EST_GCL_Control) | 32 | RW | `0000_0000h` | adv |
| `C84h` | MTL EST GCL Data (MTL_EST_GCL_Data) | 32 | RW | `0000_0000h` | adv |
| `C90h` | MTL FPE Control Status (MTL_FPE_CTRL_STS) | 32 | RW | `0000_0000h` | adv |
| `C94h` | MTL FPE Advance (MTL_FPE_Advance) | 32 | RW | `0000_0000h` | adv |
| `CA0h` | MTL Rx Parser Control Status (MTL_RXP_Control_Status) | 32 | RW | `803F_003Fh` | adv |
| `CA4h` | MTL Rx Parser Interrupt Control Status (MTL_RXP_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | adv |
| `CA8h` | MTL Rx Parser Drop Count (MTL_RXP_Drop_Cnt) | 32 | R | `0000_0000h` | adv |
| `CACh` | MTL Rx Parser Error Count (MTL_RXP_Error_Cnt) | 32 | R | `0000_0000h` | adv |
| `CB0h` | MTL Rx Parser Indirect Access Control Status (MTL_RXP_Indirect_Acc_Control_Status) | 32 | RW | `0000_0000h` | adv |
| `CB4h` | MTL Rx Parser Indirect Access Data (MTL_RXP_Indirect_Acc_Data) | 32 | R | `0000_0000h` | adv |
| `CB8h` | MTL Rx Parser Bypass Count (MTL_RXP_Bypass_Cnt) | 32 | R | `0000_0000h` | adv |
| `CC0h` | MTL ECC Control (MTL_ECC_Control) | 32 | RW | `0000_000Fh` | adv |
| `CC4h` | MTL Safety Interrupt Status (MTL_Safety_Interrupt_Status) | 32 | R | `0000_0000h` | adv |
| `CC8h` | MTL ECC Interrupt Enable (MTL_ECC_Interrupt_Enable) | 32 | RW | `0000_1111h` | adv |
| `CCCh` | MTL ECC Interrupt Status (MTL_ECC_Interrupt_Status) | 32 | RW | `0000_0000h` | adv |
| `CD0h` | MTL ECC Error Status (MTL_ECC_Err_Sts_Rctl) | 32 | RW | `0000_0000h` | adv |
| `CD4h` | MTL ECC Error Address Status (MTL_ECC_Err_Addr_Status) | 32 | R | `0000_0000h` | adv |
| `CD8h` | MTL ECC Error Control Status (MTL_ECC_Err_Cntr_Status) | 32 | R | `0000_0000h` | adv |
| `CE0h` | MTL DPP Control (MTL_DPP_Control) | 32 | RW | `0000_0003h` | adv |
| `CE4h` | MTL DPP ECC Error Injection Channel (MTL_DPP_ECC_EIC) | 32 | RW | `0000_0000h` | adv |
| `D00h` | MTL Tx Queue 0 Operation Mode (MTL_TxQ0_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D04h` | MTL Tx Queue 0 Underflow (MTL_TxQ0_Underflow) | 32 | R | `0000_0000h` | main |
| `D08h` | MTL Tx Queue 0 Debug (MTL_TxQ0_Debug) | 32 | R | `0000_0000h` | main |
| `D14h` | MTL Tx Queue 0 ETS Staus (MTL_TxQ0_ETS_Status) | 32 | R | `0000_0000h` | adv |
| `D18h` | MTL Tx Queue 0 Quantum Weight (MTL_TxQ0_Quantum_Weight) | 32 | RW | `0000_0000h` | main |
| `D2Ch` | MTL Queue 0 Interrupt Control Status (MTL_Q0_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | main |
| `D30h` | MTL Rx Queue 0 Operation Mode (MTL_RxQ0_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D34h` | MTL Rx Queue 0 Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt) | 32 | R | `0000_0000h` | main |
| `D38h` | MTL Rx Queue 0 Debug (MTL_RxQ0_Debug) | 32 | R | `0000_0000h` | main |
| `D3Ch` | MTL Tx Queue 0 Control (MTL_RxQ0_Control) | 32 | RW | `0000_0000h` | main |
| `D40h` | MTL Tx Queue 1 Operation Mode (MTL_TxQ1_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D44h` | MTL Tx Queue 1 Underflow (MTL_TxQ1_Underflow) | 32 | R | `0000_0000h` | main |
| `D48h` | MTL Tx Queue 1 Debug (MTL_TxQ1_Debug) | 32 | R | `0000_0000h` | main |
| `D50h` | MTL Tx Queue 1 ETS Control (MTL_TxQ1_ETS_Control) | 32 | RW | `0000_0000h` | adv |
| `D54h` | MTL Tx Queue 1 ETS_Status (MTL_TxQ1_ETS_Status) | 32 | R | `0000_0000h` | adv |
| `D58h` | MTL Tx Queue 1 Quantum Weight (MTL_TxQ1_Quantum_Weight) | 32 | RW | `0000_0000h` | main |
| `D5Ch` | MTL Tx Queue 1 Sendslope Credit (MTL_TxQ1_SendSlopeCredit) | 32 | RW | `0000_0000h` | adv |
| `D60h` | MTL Tx Queue 1 Hi Credit (MTL_TxQ1_HiCredit) | 32 | RW | `0000_0000h` | adv |
| `D64h` | MTL Tx Queue 1 Lo Credit (MTL_TxQ1_LoCredit) | 32 | RW | `0000_0000h` | adv |
| `D6Ch` | MTL Queue 1 Interrupt Control Status (MTL_Q1_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | main |
| `D70h` | MTL Rx Queue 1 Operation Mode (MTL_RxQ1_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D74h` | MTL Rx Queue 1 Missed Packet Overflow Counter (MTL_RxQ1_Missed_Packet_Overflow_Cnt) | 32 | R | `0000_0000h` | main |
| `D78h` | MTL Rx Queue 1 Debug (MTL_RxQ1_Debug) | 32 | R | `0000_0000h` | main |
| `D7Ch` | MTL Rx Queue 1 Control (MTL_RxQ1_Control) | 32 | RW | `0000_0000h` | main |
| `D80h` | MTL Tx Queue 2 Operation Mode (MTL_TxQ2_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D84h` | MTL Tx Queue 2 Underflow (MTL_TxQ2_Underflow) | 32 | R | `0000_0000h` | main |
| `D88h` | MTL Tx Queue 2 Debug (MTL_TxQ2_Debug) | 32 | R | `0000_0000h` | main |
| `D90h` | MTL Tx Queue 2 ETS Control (MTL_TxQ2_ETS_Control) | 32 | RW | `0000_0000h` | adv |
| `D94h` | MTL Tx Queue 2 ETS Status (MTL_TxQ2_ETS_Status) | 32 | R | `0000_0000h` | adv |
| `D98h` | MTL Tx Queue 2 Quantum Weight (MTL_TxQ2_Quantum_Weight) | 32 | RW | `0000_0000h` | main |
| `D9Ch` | MTL Tx Queue 2 SendSlope Credit (MTL_TxQ2_SendSlopeCredit) | 32 | RW | `0000_0000h` | adv |
| `DA0h` | MTL Tx Queue 2 Hi Credit (MTL_TxQ2_HiCredit) | 32 | RW | `0000_0000h` | adv |
| `DA4h` | MTL Tx Queue 2 Lo Credit (MTL_TxQ2_LoCredit) | 32 | RW | `0000_0000h` | adv |
| `DACh` | MTL Queue 2 Interrupt Control Status (MTL_Q2_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | main |
| `DB0h` | MTL Rx Queue 2 Operation Mode (MTL_RxQ2_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `DB4h` | MTL Rx Queue 2 Missed Packet Overflow Counter (MTL_RxQ2_Missed_Packet_Overflow_Cnt) | 32 | R | `0000_0000h` | main |
| `DB8h` | MTL Rx Queue 2 Debug (MTL_RxQ2_Debug) | 32 | R | `0000_0000h` | main |
| `DBCh` | MTL Rx Queue 2 Control (MTL_RxQ2_Control) | 32 | RW | `0000_0000h` | main |
| `1000h` | DMA Mode (DMA_Mode) | 32 | RW | `0000_0000h` | main |
| `1004h` | DMA System Bus Mode (DMA_SysBus_Mode) | 32 | RW | `0000_0000h` | main |
| `1008h` | DMA Interrupt Status (DMA_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `100Ch` | DMA Debug Status 0 (DMA_Debug_Status0) | 32 | R | `0000_0000h` | main |
| `1050h` | DMA TBS Control 0 (DMA_TBS_CTRL0) | 32 | RW | `0000_0000h` | adv |
| `1054h` | DMA TBS Control 1 (DMA_TBS_CTRL1) | 32 | RW | `0000_0000h` | adv |
| `1058h` | DMA TBS Control 2 (DMA_TBS_CTRL2) | 32 | RW | `0000_0000h` | adv |
| `105Ch` | DMA TBS Control 3 (DMA_TBS_CTRL3) | 32 | RW | `0000_0000h` | adv |
| `1080h` | DMA Safety Interrupt Status (DMA_Safety_Interrupt_Status) | 32 | R | `0000_0000h` | adv |
| `1100h` | DMA Channel 0 Control (DMA_CH0_Control) | 32 | RW | `0000_0000h` | main |
| `1104h` | DMA Channel 0 Tx Control (DMA_CH0_Tx_Control) | 32 | RW | `0000_0000h` | main |
| `1108h` | DMA Channel 0 Rx Control (DMA_CH0_Rx_Control) | 32 | RW | `0000_0000h` | main |
| `1114h` | DMA Channel 0 Tx Descriptor List Address (DMA_CH0_TxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `111Ch` | DMA Channel 0 Rx Descriptor List Address (DMA_CH0_RxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `1120h` | DMA Channel 0 Tx Descriptor Tail Pointer (DMA_CH0_TxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `1128h` | DMA Channel 0 Rx Descriptor Tail Pointer (DMA_CH0_RxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `112Ch` | DMA Channel 0 Tx Descriptor Ring Length (DMA_CH0_TxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
| `1130h` | DMA Channel 0 Rx Control 2 (DMA_CH0_Rx_Control2) | 32 | RW | `0000_0000h` | main |
| `1134h` | DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `1138h` | DMA Channel 0 Rx Interrupt Watchdog Timer (DMA_CH0_Rx_Interrupt_Watchdog_Timer) | 32 | RW | `0000_0000h` | main |
| `113Ch` | DMA Channel 0 Slot Function Control Status (DMA_CH0_Slot_Function_Control_Status) | 32 | RW | `0000_07C0h` | main |
| `1144h` | DMA Channel 0 Current Application Transmit Descriptor (DMA_CH0_Current_App_TxDesc) | 32 | R | `0000_0000h` | main |
| `114Ch` | DMA Channel 0 Current Application Receive Descriptor (DMA_CH0_Current_App_RxDesc) | 32 | R | `0000_0000h` | main |
| `1154h` | DMA Channel 0 Current Application Transmit Buffer (DMA_CH0_Current_App_TxBuffer) | 32 | R | `0000_0000h` | main |
| `115Ch` | DMA Channel 0 Current Application Receive Buffer (DMA_CH0_Current_App_RxBuffer) | 32 | R | `0000_0000h` | main |
| `1160h` | DMA Channel 0 Status (DMA_CH0_Status) | 32 | RW | `0000_0000h` | main |
| `1164h` | DMA Channel 0 Miss Frame Counter (DMA_CH0_Miss_Frame_Cnt) | 32 | R | `0000_0000h` | main |
| `1168h` | DMA Channel 0 Rx Parser Accept Count (DMA_CH0_RXP_Accept_Cnt) | 32 | R | `0000_0000h` | adv |
| `116Ch` | DMA Channel 0 Rx ERI Count (DMA_CH0_RX_ERI_Cnt) | 32 | R | `0000_0000h` | main |
| `1180h` | DMA Channel 1 Control (DMA_CH1_Control) | 32 | RW | `0000_0000h` | main |
| `1184h` | DMA Channel 1 Tx Control (DMA_CH1_Tx_Control) | 32 | RW | `0000_0000h` | main |
| `1188h` | DMA Channel 1 Rx Control (DMA_CH1_Rx_Control) | 32 | RW | `0000_0000h` | main |
| `1194h` | DMA Channel 1 Tx Descriptor List Address (DMA_CH1_TxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `119Ch` | DMA Channel 1 Rx Descriptor List Address (DMA_CH1_RxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `11A0h` | DMA Channel 1 Tx Descriptor Tail Pointer (DMA_CH1_TxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `11A8h` | DMA Channel 1 Rx Descriptor Tail Pointer (DMA_CH1_RxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `11ACh` | DMA Channel 1 Tx Descriptor Ring Length (DMA_CH1_TxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
| `11B0h` | DMA Channel 1 Rx Control 2 (DMA_CH1_Rx_Control2) | 32 | RW | `0000_0000h` | main |
| `11B4h` | DMA Channel 1 Interrupt Enable (DMA_CH1_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `11B8h` | DMA Channel 1 Rx Interrupt Watchdog Timer (DMA_CH1_Rx_Interrupt_Watchdog_Timer) | 32 | RW | `0000_0000h` | main |
| `11BCh` | DMA Channel 1 Slot Function Control Status (DMA_CH1_Slot_Function_Control_Status) | 32 | RW | `0000_07C0h` | main |
| `11C4h` | DMA Channel 1 Current Application Transmit Descriptor (DMA_CH1_Current_App_TxDesc) | 32 | R | `0000_0000h` | main |
| `11CCh` | DMA Channel 1 Current Application Receive Descriptor (DMA_CH1_Current_App_RxDesc) | 32 | R | `0000_0000h` | main |
| `11D4h` | DMA Channel 1 Current Application Transmit Buffer (DMA_CH1_Current_App_TxBuffer) | 32 | R | `0000_0000h` | main |
| `11DCh` | DMA Channel 1 Current Application Receive Buffer (DMA_CH1_Current_App_RxBuffer) | 32 | R | `0000_0000h` | main |
| `11E0h` | DMA Channel 1 Status (DMA_CH1_Status) | 32 | RW | `0000_0000h` | main |
| `11E4h` | DMA Channel 1 Miss Frame Counter (DMA_CH1_Miss_Frame_Cnt) | 32 | R | `0000_0000h` | main |
| `11E8h` | DMA Channel 1 Rx Parser Accept Count (DMA_CH1_RXP_Accept_Cnt) | 32 | R | `0000_0000h` | adv |
| `11ECh` | DMA Channel 1 Rx ERI Count (DMA_CH1_RX_ERI_Cnt) | 32 | R | `0000_0000h` | main |
| `1200h` | DMA Channel 2 Control (DMA_CH2_Control) | 32 | RW | `0000_0000h` | main |
| `1204h` | DMA Channel 2 Tx Control (DMA_CH2_Tx_Control) | 32 | RW | `0000_0000h` | main |
| `1208h` | DMA Channel 2 Rx Control (DMA_CH2_Rx_Control) | 32 | RW | `0000_0000h` | main |
| `1214h` | DMA Channel 2 Tx Descriptor List Address (DMA_CH2_TxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `121Ch` | DMA Channel 2 Rx Descriptor List Address (DMA_CH2_RxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `1220h` | DMA Channel 2 Tx Descriptor Tail Pointer (DMA_CH2_TxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `1228h` | DMA Channel 2 Rx Descriptor Tail Pointer (DMA_CH2_RxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `122Ch` | DMA Channel 2 Tx Descriptor Ring Length (DMA_CH2_TxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
| `1230h` | DMA Channel 2 Rx Control 2 (DMA_CH2_Rx_Control2) | 32 | RW | `0000_0000h` | main |
| `1234h` | DMA Channel 2 Interrupt Enable (DMA_CH2_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `1238h` | DMA Channel 2 Rx Interrupt Watchdog Timer (DMA_CH2_Rx_Interrupt_Watchdog_Timer) | 32 | RW | `0000_0000h` | main |
| `123Ch` | DMA Channel 2 Slot Function Control Status (DMA_CH2_Slot_Function_Control_Status) | 32 | RW | `0000_07C0h` | main |
| `1244h` | DMA Channel 2 Current Application Transmit Descriptor (DMA_CH2_Current_App_TxDesc) | 32 | R | `0000_0000h` | main |
| `124Ch` | DMA Channel 2 Current Application Receive Descriptor (DMA_CH2_Current_App_RxDesc) | 32 | R | `0000_0000h` | main |
| `1254h` | DMA Channel 2 Current Application Transmit Buffer (DMA_CH2_Current_App_TxBuffer) | 32 | R | `0000_0000h` | main |
| `125Ch` | DMA Channel 2 Current Application Receive Buffer (DMA_CH2_Current_App_RxBuffer) | 32 | R | `0000_0000h` | main |
| `1260h` | DMA Channel 2 Status (DMA_CH2_Status) | 32 | RW | `0000_0000h` | main |
| `1264h` | DMA Channel 2 Miss Frame Count (DMA_CH2_Miss_Frame_Cnt) | 32 | R | `0000_0000h` | main |
| `1268h` | DMA Channel 2 Rx Parser Accept Count (DMA_CH2_RXP_Accept_Cnt) | 32 | R | `0000_0000h` | adv |
| `126Ch` | DMA Channel 2 Rx ERI Count (DMA_CH2_RX_ERI_Cnt) | 32 | R | `0000_0000h` | main |

#### MAC_Configuration - MAC Configuration  <sub>(§76.17.2, PDF p.4025)</sub>
- Offset: `0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC Configuration Register establishes the operating mode of the MAC.

- **[31] ARPEN** - ARP Offload Enable. When this bit is set, the MAC can recognize an incoming ARP request packet and schedules the ARP packet for transmission. It forwards the ARP packet to the application and also indicate the events in the RxStatus. When this bit is reset, the MAC receiver does not recognize any ARP packet and indicates them as Type frame in the RxStatus. This bit is available only when the Enable IPv4 ARP Offload is selected.
  - `0b` ARP Offload is disabled
  - `1b` ARP Offload is enabled
- **[30:28] SARC** - Source Address Insertion or Replacement Control. This field controls the source address insertion or replacement for all transmitted packets. Bit 30 specifies which MAC Address register (0 or 1) is used for source address insertion or replacement based on the values of Bits[29:28]: 2'b0x: - The mti_sa_ctrl_i and ati_sa_ctrl_i input signals control the SA field generation. 2'b10: - If Bit 30 is set to 0, the MAC inserts the content of the MAC Address 0 registers in the SA field of all transmitted packets. - If Bit 30 is set to 1 and the Enable MAC Address Register 1 option is selected while configuring the IP, the MAC inserts the content of the MAC Address 1 registers in the SA field of all transmitted packets. 2'b11: - If Bit 30 is set to 0, the MAC replaces the content of the MAC Address 0 registers in the SA field of all transmitted packets. - If Bit 30 is set to 1 and the MAC Address Register 1 is enabled, the MAC replaces the content of the MAC Address 1 registers in the SA field of all transmitted packets. Note: Changes to this field take effect only on the start of a packet. If you write to this register field when a packet is being transmitted, only the subsequent packet can use the updated value, that is, the current packet does not use the updated value.
  - `000b` mti_sa_ctrl_i and ati_sa_ctrl_i input signals control the SA field generation
  - `010b` Contents of MAC Addr-0 inserted in SA field
  - `011b` Contents of MAC Addr-0 replaces SA field
  - `110b` Contents of MAC Addr-1 inserted in SA field
  - `111b` Contents of MAC Addr-1 replaces SA field
- **[27] IPC** - Checksum Offload. When set, this bit enables the IPv4 header checksum checking and IPv4 or IPv6 TCP, UDP, or ICMP payload checksum checking. When this bit is reset, the COE function in the receiver is disabled. The Layer 3 and Layer 4 Packet Filter and Enable Split Header features automatically selects the IPC Full Checksum Offload Engine on the Receive side. When any of these features are enabled, you must set the IPC bit.
  - `0b` IP header/payload checksum checking is disabled
  - `1b` IP header/payload checksum checking is enabled
- **[26:24] IPG** - Inter-Packet Gap. These bits control the minimum IPG between packets during transmission. This range of minimum IPG is valid in full-duplex mode. In the half-duplex mode, the minimum IPG can be configured only for 64-bit times (IPG = 100). Lower values are not considered. When a JAM pattern is being transmitted because of backpressure activation, the MAC does not consider the minimum IPG. This function (IPG less than 96 bit times) is valid only when EIPGEN bit in MAC_Ext_Configuration register is reset. When EIPGEN is set, then the minimum IPG (greater than 96 bit times) is controlled as per the description given in EIPG field in MAC_Ext_Configuration register.
  - `000b` 96 bit times IPG
  - `001b` 88 bit times IPG
  - `010b` 80 bit times IPG
  - `011b` 72 bit times IPG
  - `100b` 64 bit times IPG
  - `101b` 56 bit times IPG
  - `110b` 48 bit times IPG
  - `111b` 40 bit times IPG
- **[23] GPSLCE** - Giant Packet Size Limit Control Enable. When this bit is set, the MAC considers the value in GPSL field in MAC_Ext_Configuration register to declare a received packet as Giant packet. This field must be programmed to more than 1,518 bytes. Otherwise, the MAC considers 1,518 bytes as giant packet limit. When this bit is reset, the MAC considers a received packet as Giant packet when its size is greater than 1,518 bytes (1522 bytes for tagged packet). The watchdog timeout limit, Jumbo Packet Enable and 2K Packet Enable have higher precedence over this bit, that is the MAC considers a received packet as Giant packet when its size is greater than 9,018 bytes (9,022 bytes for tagged packet) with Jumbo Packet Enabled and greater than 2,000 bytes with 2K Packet Enabled. The watchdog timeout, if enabled, terminates the received packet when watchdog limit is reached. Therefore, the programmed giant packet limit should be less than the watchdog limit to get the giant packet status.
  - `0b` Giant Packet Size Limit Control is disabled
  - `1b` Giant Packet Size Limit Control is enabled
- **[22] S2KP** - IEEE 802.3as Support for 2K Packets. When this bit is set, the MAC considers all packets with up to 2,000 bytes length as normal packets. When the JE bit is not set, the MAC considers all received packets of size more than 2K bytes as Giant packets. When this bit is reset and the JE bit is not set, the MAC considers all received packets of size more than 1,518 bytes (1,522 bytes for tagged) as giant packets. For more information about how the setting of this bit and the JE bit impact the Giant packet status, see the Table, Giant Packet Status based on S2KP and JE Bits. Note: When the JE bit is set, setting this bit has no effect on the giant packet status.
  - `0b` Support upto 2K packet is disabled
  - `1b` Support upto 2K packet is Enabled
- **[21] CST** - CRC stripping for Type packets. When this bit is set, the last four bytes (FCS) of all packets of Ether type (type field greater than 1,536) are stripped and dropped before forwarding the packet to the application. Note: For information about how the settings of the ACS bit and this bit impact the packet length, see the Table, Packet Length based on the CST and ACS Bits.
  - `0b` CRC stripping for Type packets is disabled
  - `1b` CRC stripping for Type packets is enabled
- **[20] ACS** - Automatic Pad or CRC Stripping. When this bit is set, the MAC strips the Pad or FCS field on the incoming packets only if the value of the length field is less than 1,536 bytes. All received packets with length field greater than or equal to 1,536 bytes are passed to the application without stripping the Pad or FCS field. When this bit is reset, the MAC passes all incoming packets to the application, without any modification. Note: For information
about how the settings of CST bit and this bit impact the packet length, see the Table, Packet Length based on the CST and ACS Bit .
  - `0b` Automatic Pad or CRC Stripping is disabled
  - `1b` Automatic Pad or CRC Stripping is enabled
- **[19] WD** - Watchdog Disable. When this bit is set, the MAC disables the watchdog timer on the receiver. The MAC can receive packets of up to 16,383 bytes. When this bit is reset, the MAC does not allow more than 2,048 bytes (10,240 if JE is set high) of the packet being received. The MAC cuts off any bytes received after 2,048 bytes.
  - `0b` Watchdog is enabled
  - `1b` Watchdog is disabled
- **[18] BE** - Packet Burst Enable. When this bit is set, the MAC allows packet bursting during transmission in the GMII half-duplex mode.
  - `0b` Packet Burst is disabled
  - `1b` Packet Burst is enabled
- **[17] JD** - Jabber Disable. When this bit is set, the MAC disables the jabber timer on the transmitter. The MAC can transfer packets of up to 16,383 bytes. When this bit is reset, if the application sends more than 2,048 bytes of data (10,240 if JE is set high) during transmission, the MAC does not send rest of the bytes in that packet.
  - `0b` Jabber is enabled
  - `1b` Jabber is disabled
- **[16] JE** - Jumbo Packet Enable. When this bit is set, the MAC allows jumbo packets of 9,018 bytes (9,022 bytes for VLAN tagged packets) without reporting a giant packet error in the Rx packet status.
  - `0b` Jumbo packet is disabled
  - `1b` Jumbo packet is enabled
- **[15] PS** - Port Select. This bit selects the Ethernet line speed. This bit, along with Bit 14, selects the exact line speed. In the 10/100 Mbps-only (always 1) or 1000 Mbps-only (always 0) configurations, this bit is read-only (RO) with appropriate value. In default 10/100/1000 Mbps configurations, this bit is read-write (R/W). The mac_speed_o[1] signal reflects the value of this bit.
  - `0b` For 1000 or 2500 Mbps operations
  - `1b` For 10 or 100 Mbps operations
- **[14] FES** - Speed. This bit selects the speed mode. The mac_speed_o[0] signal reflects the value of this bit.
  - `0b` 10 Mbps when PS bit is 1 and 1 Gbps when PS bit is 0
  - `1b` 100 Mbps when PS bit is 1 and 2.5 Gbps when PS bit is 0
- **[13] DM** - Duplex Mode. When this bit is set, the MAC operates in the full-duplex mode in which it can transmit and receive simultaneously. This bit is RO with default value of 1'b1 in the full-duplex-only configurations.
  - `0b` Half-duplex mode
  - `1b` Full-duplex mode
- **[12] LM** - Loopback Mode. When this bit is set, the MAC operates in the loopback mode at GMII or MII. The (G)MII Rx clock input (CLK_RX_I) is required for the loopback to work properly. This is because the Tx clock is not internally looped back.
  - `0b` Loopback is disabled
  - `1b` Loopback is enabled
- **[11] ECRSFD** - Enable Carrier Sense Before Transmission in Full-Duplex Mode. When this bit is set, the MAC transmitter checks the CRS signal before packet transmission in the full-duplex mode. The MAC starts the transmission only when the CRS signal is low. When this bit is reset, the MAC transmitter ignores the status of the CRS signal.
  - `0b` ECRSFD is disabled
  - `1b` ECRSFD is enabled
- **[10] DO** - Disable Receive Own. When this bit is set, the MAC disables the reception of packets when the gmii_txen_o is asserted in the half-duplex mode. When this bit is reset, the MAC receives all packets given by the PHY. This bit is not applicable in the full-duplex mode.
  - `0b` Enable Receive Own
  - `1b` Disable Receive Own
- **[9] DCRS** - Disable Carrier Sense During Transmission. When this bit is set, the MAC transmitter ignores the (G)MII CRS signal during packet transmission in the half-duplex mode. As a result, no errors are generated because of Loss of Carrier or No Carrier during transmission. When this bit is reset, the MAC transmitter generates errors because of Carrier Sense. The MAC can even abort the transmission.
  - `0b` Enable Carrier Sense During Transmission
  - `1b` Disable Carrier Sense During Transmission
- **[8] DR** - Disable Retry. When this bit is set, the MAC attempts only one transmission. When a collision occurs on the GMII or MII interface, the MAC ignores the current packet transmission and reports a Packet Abort with excessive
collision error in the Tx packet status. When this bit is reset, the MAC retries based on the settings of the BL field. This bit is applicable only in the half-duplex mode.
  - `0b` Enable Retry
  - `1b` Disable Retry
- **[6:5] BL** - Back-Off Limit. The back-off limit determines the random integer number (r) of slot time delays (4,096 bit times for 1000/2500 Mbps; 512 bit times for 10/100 Mbps) for which the MAC waits before rescheduling a transmission attempt during retries after a collision. n = retransmission attempt. The random integer r takes the value in the range 0 <= r < 2^k This bit is applicable only in the half-duplex mode.
  - `00b` k = min(n,10)
  - `01b` k = min(n,8)
  - `10b` k = min(n,4)
  - `11b` k = min(n,1)
- **[4] DC** - Deferral Check. When this bit is set, the deferral check function is enabled in the MAC. The MAC issues a Packet Abort status, along with the excessive deferral error bit set in the Tx packet status, when the Tx state machine is deferred for more than 24,288 bit times in 10 or 100 Mbps mode. If the MAC is configured for 1000/2500 Mbps operation, the threshold for deferral is 155,680 bits times. Deferral begins when the transmitter is ready to transmit, but it is prevented because of an active carrier sense signal (CRS) on GMII or MII. The defer time is not cumulative. For example, if the transmitter defers for 10,000 bit times because the CRS signal is active and the CRS signal becomes inactive, the transmitter transmits and collision happens. Because of collision, the transmitter needs to back off and then defer again after back off completion. In such a scenario, the deferral timer is reset to 0, and it is restarted. When this bit is reset, the deferral check function is disabled and the MAC defers until the CRS signal goes inactive. This bit is applicable only in the half-duplex mode.
  - `0b` Deferral check function is disabled
  - `1b` Deferral check function is enabled
- **[3:2] PRELEN** - Preamble Length for Transmit packets. These bits control the number of preamble bytes that are added to the beginning of every Tx packet. The preamble reduction occurs only when the MAC is operating in the full-duplex mode.
  - `00b` 7 bytes of preamble
  - `01b` 5 bytes of preamble
  - `10b` 3 bytes of preamble
  - `11b` Reserved
- **[1] TE** - Transmitter Enable. When this bit is set, the Tx state machine of the MAC is enabled for transmission on the GMII or MII interface. When this bit is reset, the MAC Tx state machine is disabled after it completes the transmission of the current packet. The Tx state machine does not transmit any more packets.
  - `0b` Transmitter is disabled
  - `1b` Transmitter is enabled
- **[0] RE** - Receiver Enable. When this bit is set, the Rx state machine of the MAC is enabled for receiving packets from the GMII or MII interface. When this bit is reset, the MAC Rx state machine is disabled after it completes the reception of the current packet. The Rx state machine does not receive any more packets from the GMII or MII interface.
  - `0b` Receiver is disabled
  - `1b` Receiver is enabled

#### MAC_Ext_Configuration - MAC Extended Configuration  <sub>(§76.17.3, PDF p.4031)</sub>
- Offset: `4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC Extended Configuration Register establishes the operating mode of the MAC.

- **[30] APDIM** - ARP Packet Drop if IP Address Mismatch. When this bit is set, Packet for which Target Protocol Address does not match IPv4 address is dropped in the MTL layer. When this bit is reset, when target Protocol Address does not match, packet is forwarded to MTL maintaining backward compatibility
  - `0b` mux select to drop the arp packet if target protocol address mismatches IPv4 address disabled
  - `1b` mux select to drop the arp packet if target protocol address mismatches IPv4 address enabled
- **[29:25] EIPG** - Extended Inter-Packet Gap. The value in this field is applicable when the EIPGEN bit is set. This field (as Most Significant bits), along with IPG field in MAC_Configuration register, gives the minimum IPG greater than 96 bit times in steps of 8 bit times: {EIPG, IPG} 8'h00 - 104 bit times 8'h01 - 112 bit times 8'h02 - 120 bit times ----------------------- 8'hFF - 2144 bit times
- **[24] EIPGEN** - Extended Inter-Packet Gap Enable. When this bit is set, the MAC interprets EIPG field and IPG field in MAC_Configuration register together as minimum IPG greater than 96 bit times in steps of 8 bit times. When this bit is reset, the MAC ignores EIPG field and interprets IPG field in MAC_Configuration register as minimum IPG less than or equal to 96 bit times in steps of 8 bit times. Note: Enable the extended Inter-Packet Gap feature only when operating in Full-Duplex mode. There might be undesirable effects on back-pressure function and frame transmission if it is enabled in Half-Duplex mode.
  - `0b` Extended Inter-Packet Gap is disabled
  - `1b` Extended Inter-Packet Gap is enabled
- **[22:20] HDSMS** - Maximum Size for Splitting the Header Data. These bits indicate the maximum header size allowed for splitting the header data in the received packet.
  - `000b` Maximum Size for Splitting the Header Data is 64 bytes
  - `001b` Maximum Size for Splitting the Header Data is 128 bytes
  - `010b` Maximum Size for Splitting the Header Data is 256 bytes
  - `011b` Maximum Size for Splitting the Header Data is 512 bytes
  - `100b` Maximum Size for Splitting the Header Data is 1024 bytes
  - `101b` Reserved
- **[19] PDC** - Packet Duplication Control. When this bit is set, the received packet with Multicast/Broadcast Destination address is routed to multiple Receive DMA Channels. The Receive DMA Channels is identified by the DCS field of MAC_Address(#i)_High register corresponding to the MAC Address register that matches the Multicast/ Broadcast Destination address in the received packet. The DCS field is interpreted to be a one-hot value, each bit corresponding to the Receive DMA Channel. When this bit is reset, the received packet is routed to single Receive DMA Channel. The Receive DMA Channel is identified by the DCS field of MAC_Address(#i)_High register corresponding to the MAC Address register that matches the Destination address in the received packet. The DCS field is interpreted as a binary value.
  - `0b` Packet Duplication Control is disabled
  - `1b` Packet Duplication Control is enabled
- **[18] USP** - Unicast Slow Protocol Packet Detect. When this bit is set, the MAC detects the Slow Protocol packets with unicast address of the station specified in the MAC_Address0_High and MAC_Address0_Low registers. The MAC also detects the Slow Protocol packets with the Slow Protocols multicast address (01-80-C2-00-00-02). When this bit is reset, the MAC detects only Slow Protocol packets with the Slow Protocol multicast address specified in the IEEE 802.3-2015, Section 5.
  - `0b` Unicast Slow Protocol Packet Detection is disabled
  - `1b` Unicast Slow Protocol Packet Detection is enabled
- **[17] SPEN** - Slow Protocol Detection Enable. When this bit is set, MAC processes the Slow Protocol packets (Ether Type 0x8809) and provides the Slow Protocol Sub-Type and Code fields in Rx status. When this bit is reset, the MAC forwards all error-free Slow Protocol packets to the application. The MAC considers such packets as normal Type packets.
  - `0b` Slow Protocol Detection is disabled
  - `1b` Slow Protocol Detection is enabled
- **[16] DCRCC** - Disable CRC Checking for Received Packets. When this bit is set, the MAC receiver does not check the CRC field in the received packets. When this bit is reset, the MAC receiver always checks the CRC field in the received packets.
  - `0b` CRC Checking is enabled
  - `1b` CRC Checking is disabled
- **[13:0] GPSL** - Giant Packet Size Limit. If the received packet size is greater than the value programmed in this field in units of bytes, the MAC declares the received packet as Giant packet. The value programmed in this field must be greater than or equal to 1,518 bytes. Any other programmed value is considered as 1,518 bytes. For VLAN tagged packets, the MAC adds 4 bytes to the programmed value. When the Enable Double VLAN Processing
option is selected, the MAC adds 8 bytes to the programmed value for double VLAN tagged packets. The value in this field is applicable when the GPSLCE bit is set in MAC_Configuration register.

#### MAC_Packet_Filter - MAC Packet Filter  <sub>(§76.17.4, PDF p.4034)</sub>
- Offset: `8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC Packet Filter register contains the filter controls for receiving packets. Some of the controls from this register go to the address check block of the MAC which performs the first level of address filtering. The second level of filtering is performed on the incoming packet based on other controls such as Pass Bad Packets and Pass Control Packets.

- **[31] RA** - Receive All. When this bit is set, the MAC Receiver module passes all received packets to the application, irrespective of whether they pass the address filter or not. The result of the SA or DA filtering is updated (pass or fail) in the corresponding bit in the Rx Status Word. When this bit is reset, the Receiver module passes only those packets to the application that pass the SA or DA address filter.
  - `0b` Receive All is disabled
  - `1b` Receive All is enabled
- **[21] DNTU** - Drop Non-TCP/UDP over IP Packets. When this bit is set, the MAC drops the non-TCP or UDP over IP packets. The MAC forward only those packets that are processed by the Layer 4 filter. When this bit is reset, the MAC forwards all non-TCP or UDP over IP packets.
  - `0b` Forward Non-TCP/UDP over IP Packets
  - `1b` Drop Non-TCP/UDP over IP Packets
- **[20] IPFE** - Layer 3 and Layer 4 Filter Enable. When this bit is set, the MAC drops packets that do not match the enabled Layer 3 and Layer 4 filters. If Layer 3 or Layer 4 filters are not enabled for matching, this bit does not have any effect. When this bit is reset, the MAC forwards all packets irrespective of the match status of the Layer 3 and Layer 4 fields.
  - `0b` Layer 3 and Layer 4 Filters are disabled
  - `1b` Layer 3 and Layer 4 Filters are enabled
- **[16] VTFE** - VLAN Tag Filter Enable. When this bit is set, the MAC drops the VLAN tagged packets that do not match the VLAN Tag. When this bit is reset, the MAC forwards all packets irrespective of the match status of the VLAN Tag.
  - `0b` VLAN Tag Filter is disabled
  - `1b` VLAN Tag Filter is enabled
- **[10] HPF** - Hash or Perfect Filter. When this bit is set, the address filter passes a packet if it matches either the perfect filtering or hash filtering as set by the HMC or HUC bit. When this bit is reset and the HUC or HMC bit is set, the packet is passed only if it matches the Hash filter.
  - `0b` Hash or Perfect Filter is disabled
  - `1b` Hash or Perfect Filter is enabled
- **[9] SAF** - Source Address Filter Enable. When this bit is set, the MAC compares the SA field of the received packets with the values programmed in the enabled SA registers. If the comparison fails, the MAC drops the packet. When this bit is reset, the MAC forwards the received packet to the application with updated SAF bit of the Rx Status depending on the SA address comparison. Note: According to the IEEE specification, Bit 47 of the SA is reserved. However, in DWC_ether_qos, the MAC compares all 48 bits. The software driver should take this into consideration while programming the MAC address registers for SA.
  - `0b` SA Filtering is disabled
  - `1b` SA Filtering is enabled
- **[8] SAIF** - SA Inverse Filtering. When this bit is set, the Address Check block operates in the inverse filtering mode for SA address comparison. If the SA of a packet matches the values programmed in the SA registers, it is marked as failing the SA Address filter. When this bit is reset, if the SA of a packet does not match the values programmed in the SA registers, it is marked as failing the SA Address filter.
  - `0b` SA Inverse Filtering is disabled
  - `1b` SA Inverse Filtering is enabled
- **[7:6] PCF** - Pass Control Packets. These bits control the forwarding of all control packets (including unicast and multicast Pause packets).
  - `00b` MAC filters all control packets from reaching the application
  - `01b` MAC forwards all control packets except Pause packets to the application even if they fail the Address filter
  - `10b` MAC forwards all control packets to the application even if they fail the Address filter
  - `11b` MAC forwards the control packets that pass the Address filter
- **[5] DBF** - Disable Broadcast Packets. When this bit is set, the AFM module blocks all the incoming broadcast packets. In addition, it overrides all other filter settings. When this bit is reset, the AFM module passes all received broadcast packets.
  - `0b` Enable Broadcast Packets
  - `1b` Disable Broadcast Packets
- **[4] PM** - Pass All Multicast. When this bit is set, it indicates that all the received packets with a multicast destination address (first bit in the destination address field is '1') are passed. When this bit is reset, filtering of multicast packet depends on HMC bit.
  - `0b` Pass All Multicast is disabled
  - `1b` Pass All Multicast is enabled
- **[3] DAIF** - DA Inverse Filtering. When this bit is set, the Address Check block operates in inverse filtering mode for the DA address comparison for both unicast and multicast packets. When this bit is reset, normal filtering of packets is performed.
  - `0b` DA Inverse Filtering is disabled
  - `1b` DA Inverse Filtering is enabled
- **[2] HMC** - Hash Multicast. When this bit is set, the MAC performs the destination address filtering of received multicast packets according to the hash table. When this bit is reset, the MAC performs the perfect destination address
filtering for multicast packets, that is, it compares the DA field with the values programmed in DA registers.
  - `0b` Hash Multicast is disabled
  - `1b` Hash Multicast is enabled
- **[1] HUC** - Hash Unicast. When this bit is set, the MAC performs the destination address filtering of unicast packets according to the hash table. When this bit is reset, the MAC performs a perfect destination address filtering for unicast packets, that is, it compares the DA field with the values programmed in DA registers.
  - `0b` Hash Unicast is disabled
  - `1b` Hash Unicast is enabled
- **[0] PR** - Promiscuous Mode. When this bit is set, the Address Filtering module passes all incoming packets irrespective of the destination or source address. The SA or DA Filter Fails status bits of the Rx Status Word are always cleared when PR is set.
  - `0b` Promiscuous Mode is disabled
  - `1b` Promiscuous Mode is enabled

#### MAC_Watchdog_Timeout - MAC Watchdog Timeout  <sub>(§76.17.5, PDF p.4037)</sub>
- Offset: `Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Watchdog_Timeou Ch ; t

The Watchdog Timeout register controls the watchdog timeout for received packets.

- **[8] PWE** - Programmable Watchdog Enable. When this bit is set and the WD bit of the MAC_Configuration register is reset, the WTO field is used as watchdog timeout for a received packet. When this bit is cleared, the watchdog timeout for a received packet is controlled by setting of WD and JE bits in MAC_Configuration register.
  - `0b` Programmable Watchdog is disabled
  - `1b` Programmable Watchdog is enabled
- **[3:0] WTO** - Watchdog Timeout. When the PWE bit is set and the WD bit of the MAC_Configuration register is reset, this field is used as watchdog timeout for a received packet. If the length of a received packet exceeds the value of this field, such packet is terminated and declared as an error packet. Note: When the PWE bit is set, the value in this field should be more than 1,522 (0x05F2). Otherwise, the IEEE 802.3-specified valid tagged packets are declared as error packets and then dropped.
  - `0000b` 2 KB
  - `0001b` 3 KB
  - `0010b` 4 KB
  - `0011b` 5 KB
  - `0100b` 6 KB
  - `0101b` 7 KB
  - `0110b` 8 KB
  - `0111b` 9 KB
  - `1000b` 10 KB
  - `1001b` 11 KB
  - `1010b` 12 KB
  - `1011b` 13 KB
  - `1100b` 14 KB
  - `1101b` 15 KB
  - `1110b` 16383 Bytes
  - `1111b` Reserved

- **MAC_Hash_Table_Reg0** @`10h` (§76.17.6, p.4039) MAC Hash Table First 32 Bits - [31:0] `HT31T0`: This field contains the first 32 Bits [31:0] of the Hash table.
- **MAC_Hash_Table_Reg1** @`14h` (§76.17.7, p.4040) MAC Hash Table Second 32 Bits - [31:0] `HT63T32`: This field contains the second 32 Bits [63:32] of the Hash table.
- **MAC_Hash_Table_Reg2** @`18h` (§76.17.8, p.4041) MAC Hash Table Third 32 Bits - [31:0] `HT95T64`: This field contains the third 32 Bits [95:64] of the Hash table.
- **MAC_Hash_Table_Reg3** @`1Ch` (§76.17.9, p.4042) MAC Hash Table Fourth 32 Bits - [31:0] `HT127T96`: This field contains the fourth 32 Bits [127:96] of the Hash table.
- **MAC_Hash_Table_Reg4** @`20h` (§76.17.10, p.4043) MAC Hash Table Fifth 32 Bits - [31:0] `HT159T128`: This field contains the fifth 32 Bits [159:128] of the Hash table.
- **MAC_Hash_Table_Reg5** @`24h` (§76.17.11, p.4044) MAC Hash Table Sixth 32 Bits - [31:0] `HT191T160`: This field contains the sixth 32 Bits [191:160] of the Hash table.
- **MAC_Hash_Table_Reg6** @`28h` (§76.17.12, p.4045) MAC Hash Table Seventh 32 Bits - [31:0] `HT223T192`: This field contains the seventh 32 Bits [223:192] of the Hash table.
- **MAC_Hash_Table_Reg7** @`2Ch` (§76.17.13, p.4047) MAC Hash Table Eighth 32 Bits - [31:0] `HT255T224`: This field contains the eighth 32 Bits [255:224] of the Hash table.
#### MAC_Q0_Tx_Flow_Ctrl - MAC Q0 Tx Flow Control  <sub>(§76.17.59, PDF p.4131)</sub>
- Offset: `70h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Flow Control register controls the generation and reception of the Control (Pause Command) packets by the Flow control module of the MAC. A Write to a register with the Busy bit set to 1 triggers the Flow Control block to generate a Pause packet. The fields of the control packet are selected as specified in the 802.3x specification, and the Pause Time value from this register is used in the Pause Time field of the control packet. The Busy bit remains set until the control packet is transferred onto the cable. The application must make sure that the Busy bit is cleared before writing to the register. When the PFCE bit in the MAC_Rx_Flow_Ctrl register is enabled, this register controls the generation of Priority Flow Control (PFC) frames with priorities mapped according to PSRQ0 in the MAC_RxQ_Ctrl2 register.

- **[31:16] PT** - Pause Time. This field holds the value to be used in the Pause Time field in the Tx control packet. If the Pause Time bits are configured to be double-synchronized to the (G)MII clock domain, consecutive writes to this register should be performed only after at least four clock cycles in the destination clock domain.
- **[7] DZPQ** - Disable Zero-Quanta Pause. When this bit is set, it disables the automatic generation of the zero-quanta Pause packets on de- assertion of the flow-control signal from the FIFO layer (MTL or external sideband flow control signal sbd_flowctrl_i or mti_flowctrl_i). When this bit is reset, normal operation with automatic zero-quanta Pause packet generation is enabled.
  - `0b` Zero-Quanta Pause packet generation is enabled
  - `1b` Zero-Quanta Pause packet generation is disabled
- **[6:4] PLT** - Pause Low Threshold. This field configures the threshold of the Pause timer at which the input flow control signal mti_flowctrl_i (or sbd_flowctrl_i) is checked for automatic retransmission of the Pause packet. The threshold values should be always less than the Pause Time configured in Bits[31:16]. For example, if PT = 100H (256 slot times), and PLT = 001, a second Pause packet is automatically transmitted if the mti_flowctrl_i signal is asserted at 228 (256-28) slot times after the first Pause packet is transmitted. The following list provides the threshold values for different values. The slot time is defined as the time taken to transmit 512 bits (64 bytes) on the GMII or MII interface. This (approximate) computation is based on the packet size (64, 1518, 2000, 9018, 16384, or 32768) + 2 Pause Packet Size + IPG in Slot Times.
  - `000b` Pause Time minus 4 Slot Times (PT -4 slot times)
  - `001b` Pause Time minus 28 Slot Times (PT -28 slot times)
  - `010b` Pause Time minus 36 Slot Times (PT -36 slot times)
  - `011b` Pause Time minus 144 Slot Times (PT -144 slot times)
  - `100b` Pause Time minus 256 Slot Times (PT -256 slot times)
  - `101b` Pause Time minus 512 Slot Times (PT -512 slot times)
  - `110b` Reserved
- **[1] TFE** - Transmit Flow Control Enable. Full-Duplex Mode: In the full-duplex mode, when this bit is set, the MAC enables the flow control operation to Tx Pause packets. When this bit is reset, the flow control operation in the MAC is disabled, and the MAC does not transmit any Pause packets. Half-Duplex Mode: In the half-duplex mode, when this bit is set, the MAC enables the backpressure operation. When this bit is reset, the backpressure feature is disabled.
  - `0b` Transmit Flow Control is disabled
  - `1b` Transmit Flow Control is enabled
- **[0] FCB_BPA** - Flow Control Busy or Backpressure Activate. This bit initiates a Pause packet in the full-duplex mode and activates the backpressure function in the half-duplex mode if the TFE bit is set. Full-Duplex Mode: In the full-duplex mode, this bit should be read as 1'b0 before writing to this register. To initiate a Pause packet, the application must set this bit to 1'b1. During Control packet transfer, this bit continues to be set to indicate that a packet transmission is in progress. When Pause packet transmission is complete, the MAC resets this bit to 1'b0. You should not write to this register until this bit is cleared. Half-Duplex Mode: When this bit is set (and TFE bit is set) in the half-duplex mode, the MAC asserts the backpressure. During backpressure, when the MAC receives a new packet, the transmitter starts sending a JAM pattern resulting in a collision. This control register bit is logically ORed with the mti_flowctrl_i input signal for the backpressure function. When the MAC is
configured for the full-duplex mode, the BPA is automatically disabled. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Flow Control Busy or Backpressure Activate is disabled
  - `1b` Flow Control Busy or Backpressure Activate is enabled

#### MAC_Q1_Tx_Flow_Ctrl - MAC Q1 Tx Flow Control  <sub>(§76.17.60, PDF p.4133)</sub>
- Offset: `74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the generation of PFC Control packets of priorities mapped as per the PSRQi field in the MAC_RxQ_Ctrl2/MAC_RxQ_Ctrl3 registers.

- **[31:16] PT** - Pause Time. This field holds the value to be used in the Pause Time field in the Tx control packet. If the Pause Time bits are configured to be double-synchronized to the (G)MII clock domain, consecutive writes to this register should be performed only after at least four clock cycles in the destination clock domain.
- **[7] DZPQ** - Disable Zero-Quanta Pause. When this bit is set, it disables the automatic generation of the zero-quanta Pause packets on de- assertion of the flow-control signal from the FIFO layer (MTL or external sideband flow control signal sbd_flowctrl_i or mti_flowctrl_i). When this bit is reset, normal operation with automatic zero-quanta Pause packet generation is enabled.
  - `0b` Zero-Quanta Pause packet generation is enabled
  - `1b` Zero-Quanta Pause packet generation is disabled
- **[6:4] PLT** - Pause Low Threshold. This field configures the threshold of the Pause timer at which the input flow control signal mti_flowctrl_i (or sbd_flowctrl_i) is checked for automatic retransmission of the Pause packet. The threshold values should be always less than the Pause Time configured in Bits[31:16]. For example, if PT = 100H (256 slot times), and PLT = 001, a second Pause packet is automatically transmitted if the mti_flowctrl_i signal is asserted at 228 (256-28) slot times after the first Pause packet is transmitted. The following list provides the threshold values for different values. The slot time is defined as the time taken to transmit 512 bits (64 bytes) on the GMII or MII interface. This (approximate) computation is based on the packet size (64, 1518, 2000, 9018, 16384, or 32768) + 2 Pause Packet Size + IPG in Slot Times.
  - `000b` Pause Time minus 4 Slot Times (PT -4 slot times)
  - `001b` Pause Time minus 28 Slot Times (PT -28 slot times)
  - `010b` Pause Time minus 36 Slot Times (PT -36 slot times)
  - `011b` Pause Time minus 144 Slot Times (PT -144 slot times)
  - `100b` Pause Time minus 256 Slot Times (PT -256 slot times)
  - `101b` Pause Time minus 512 Slot Times (PT -512 slot times)
  - `110b` Reserved
- **[1] TFE** - Transmit Flow Control Enable. When this bit is set in full-duplex mode, the MAC enables the flow control operation to Tx pause packets. When this bit is reset, the flow control operation in the MAC is disabled, and the MAC does not transmit any pause packets.
  - `0b` Transmit Flow Control is disabled
  - `1b` Transmit Flow Control is enabled
- **[0] FCB_BPA** - Flow Control Busy. This bit initiates a PFC packet if the TFE bit is set. To initiate a PFC packet, the application must set this bit to 1'b1. During Control packet transfer, this bit continues to be set to indicate that a packet transmission is in progress. When PFC packet transmission is complete, the MAC resets this bit to 1'b0.
You should not write to this register until this bit is cleared. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Flow Control Busy or Backpressure Activate is disabled
  - `1b` Flow Control Busy or Backpressure Activate is enabled

#### MAC_Q2_Tx_Flow_Ctrl - MAC Q2 Tx Flow Control  <sub>(§76.17.61, PDF p.4135)</sub>
- Offset: `78h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the generation of PFC Control packets of priorities mapped as per the PSRQi field in the MAC_RxQ_Ctrl2/MAC_RxQ_Ctrl3 registers.

- **[31:16] PT** - Pause Time. This field holds the value to be used in the Pause Time field in the Tx control packet. If the Pause Time bits are configured to be double-synchronized to the (G)MII clock domain, consecutive writes to this register should be performed only after at least four clock cycles in the destination clock domain.
- **[7] DZPQ** - Disable Zero-Quanta Pause. When this bit is set, it disables the automatic generation of the zero-quanta Pause packets on de- assertion of the flow-control signal from the FIFO layer (MTL or external sideband flow control signal sbd_flowctrl_i or mti_flowctrl_i). When this bit is reset, normal operation with automatic zero-quanta Pause packet generation is enabled.
  - `0b` Zero-Quanta Pause packet generation is enabled
  - `1b` Zero-Quanta Pause packet generation is disabled
- **[6:4] PLT** - Pause Low Threshold. This field configures the threshold of the Pause timer at which the input flow control signal mti_flowctrl_i (or sbd_flowctrl_i) is checked for automatic retransmission of the Pause packet. The threshold values should be always less than the Pause Time configured in Bits[31:16]. For example, if PT = 100H (256 slot times), and PLT = 001, a second Pause packet is automatically transmitted if the mti_flowctrl_i signal is asserted at 228 (256-28) slot times after the first Pause packet is transmitted. The following list provides the threshold values for different values. The slot time is defined as the time taken to transmit 512 bits (64 bytes) on the GMII or MII interface. This (approximate) computation is based on the packet size (64, 1518, 2000, 9018, 16384, or 32768) + 2 Pause Packet Size + IPG in Slot Times.
  - `000b` Pause Time minus 4 Slot Times (PT -4 slot times)
  - `001b` Pause Time minus 28 Slot Times (PT -28 slot times)
  - `010b` Pause Time minus 36 Slot Times (PT -36 slot times)
  - `011b` Pause Time minus 144 Slot Times (PT -144 slot times)
  - `100b` Pause Time minus 256 Slot Times (PT -256 slot times)
  - `101b` Pause Time minus 512 Slot Times (PT -512 slot times)
  - `110b` Reserved
- **[1] TFE** - Transmit Flow Control Enable. When this bit is set in full-duplex mode, the MAC enables the flow control operation to Tx pause packets. When this bit is reset, the flow control operation in the MAC is disabled, and the MAC does not transmit any pause packets.
  - `0b` Transmit Flow Control is disabled
  - `1b` Transmit Flow Control is enabled
- **[0] FCB_BPA** - Flow Control Busy. This bit initiates a PFC packet if the TFE bit is set. To initiate a PFC packet, the application must set this bit to 1'b1. During Control packet transfer, this bit continues to be set to indicate that a packet transmission is in progress. When PFC packet transmission is complete, the MAC resets this bit to 1'b0.
You should not write to this register until this bit is cleared. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Flow Control Busy or Backpressure Activate is disabled
  - `1b` Flow Control Busy or Backpressure Activate is enabled

#### MAC_Rx_Flow_Ctrl - MAC Receive Flow Control  <sub>(§76.17.62, PDF p.4137)</sub>
- Offset: `90h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Flow Control register controls the pausing of MAC Transmit based on the received Pause packet.

- **[8] PFCE** - Priority Based Flow Control Enable. When this bit is set, it enables generation and reception of priority-based flow control (PFC) packets. When this bit is reset, it enables generation and reception of 802.3x Pause control packets.
  - `0b` Priority Based Flow Control is disabled
  - `1b` Priority Based Flow Control is enabled
- **[1] UP** - Unicast Pause Packet Detect. A pause packet is processed when it has the unique multicast address specified in the IEEE 802.3. When this bit is set, the MAC can also detect Pause packets with unicast address of the station. This unicast address should be as specified in MAC_Address0_High and MAC_Address0_Low. When this bit is reset, the MAC only detects Pause packets with unique multicast address. Note: The MAC does not process a Pause packet if the multicast address is different from the unique multicast address. This is also applicable to the received PFC packet when the Priority Flow Control (PFC) is enabled. The unique multicast address (0x01_80_C2_00_00_01) is as specified in IEEE 802.1 Qbb-2011.
  - `0b` Unicast Pause Packet Detect disabled
  - `1b` Unicast Pause Packet Detect enabled
- **[0] RFE** - Receive Flow Control Enable. When this bit is set and the MAC is operating in full-duplex mode, the MAC decodes the received Pause packet and disables its transmitter for a specified (Pause) time. When this bit is reset or the MAC is operating in half-duplex mode, the decode function of the Pause packet is disabled. When PFC is enabled, flow control is enabled for PFC packets. The MAC decodes the received PFC packet and disables the Transmit queue, with matching priorities, for a duration of received Pause time.
  - `0b` Receive Flow Control is disabled
  - `1b` Receive Flow Control is enabled

#### MAC_RxQ_Ctrl4 - MAC Rx Queue Control 4  <sub>(§76.17.63, PDF p.4138)</sub>
- Offset: `94h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Queue Control 4 register controls the routing of unicast and multicast packets that fail the Destination or Source address filter to the Rx queues.

- **[18:17] VFFQ** - VLAN Tag Filter Fail Packets Queue. This field holds the Rx queue number to which the tagged packets failing the Destination or Source Address filter (and UFFQE/MFFQE not enabled) or failing the VLAN tag filter must be routed to. This field is valid only when the VFFQE bit is set.
- **[16] VFFQE** - VLAN Tag Filter Fail Packets Queuing Enable. When this bit is set, the tagged packets which fail the Destination or Source address filter or fail the VLAN tag filter, are routed to the Rx Queue Number programmed in the VFFQ. When this bit is reset, the tagged packets which fail the Destination or Source address filter or fail the VLAN tag filter are routed based on other routing options. This bit is valid only when the RA bit of the MAC_Packet_Filter register is set.
  - `0b` VLAN tag Filter Fail Packets Queuing is disabled
  - `1b` VLAN tag Filter Fail Packets Queuing is enabled
- **[10:9] MFFQ** - Multicast Address Filter Fail Packets Queue.. This field holds the Rx queue number to which the Multicast packets failing the Destination or Source Address filter are routed to. This field is valid only when the MFFQE bit is set.
- **[8] MFFQE** - Multicast Address Filter Fail Packets Queuing Enable.. When this bit is set, the Multicast packets which fail the Destination or Source address filter is routed to the Rx Queue Number programmed in the MFFQ. When this bit is reset, the Multicast packets which fail the Destination or Source address filter is routed based on other routing options. This bit is valid only when the RA bit of the MAC_Packet_Filter register is set.
  - `0b` Multicast Address Filter Fail Packets Queuing is disabled
  - `1b` Multicast Address Filter Fail Packets Queuing is enabled
- **[2:1] UFFQ** - Unicast Address Filter Fail Packets Queue.. This field holds the Rx queue number to which the Unicast packets failing the Destination or Source Address filter are routed to. This field is valid only when the UFFQE bit is set.
- **[0] UFFQE** - Unicast Address Filter Fail Packets Queuing Enable.. When this bit is set, the Unicast packets which fail the Destination or Source address filter is routed to the Rx Queue Number programmed in the UFFQ. When this bit is reset, the Unicast packets which fail the Destination or Source address filter is routed based on other routing options. This bit is valid only when the RA bit of the MAC_Packet_Filter register is set.
  - `0b` Unicast Address Filter Fail Packets Queuing is disabled
  - `1b` Unicast Address Filter Fail Packets Queuing is enabled

#### MAC_TxQ_Prty_Map0 - MAC Tx Queue Parity Map 0  <sub>(§76.17.64, PDF p.4140)</sub>
- Offset: `98h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Transmit Queue Priority Mapping 0 register contains the priority values assigned to Tx Queue 0 through Tx Queue 3.

- **[23:16] PSTQ2** - Priorities Selected in Transmit Queue 2. This bit is similar to the PSTQ0 bit.
- **[15:8] PSTQ1** - Priorities Selected in Transmit Queue 1. This bit is similar to the PSTQ0 bit.
- **[7:0] PSTQ0** - Priorities Selected in Transmit Queue 0. This field holds the priorities assigned to Tx Queue 0 by the software. This field determines if Tx Queue 0 should be blocked from transmitting specified pause time when a PFC packet is received with priorities matching the priorities programmed in this field. If the content of this field is not mutually exclusive to the corresponding fields of other Transmit queues, that is, same priority is mapped to multiple Tx queues, the MAC blocks all queues with matching priority, for the specified time.

#### MAC_RxQ_Ctrl0 - MAC Rx Queue Control 0  <sub>(§76.17.65, PDF p.4141)</sub>
- Offset: `A0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Queue Control 0 register controls the queue management in the MAC Receiver. Note: In multiple Rx queues configuration, all the queues are disabled by default. Enable the Rx queue by programming the corresponding field in this register.

- **[5:4] RXQ2EN** - Receive Queue 2 Enable. This field is similar to the RXQ0EN field.
  - `00b` Queue not enabled
  - `01b` Queue enabled for AV
  - `10b` Queue enabled for DCB/Generic
  - `11b` Reserved
- **[3:2] RXQ1EN** - Receive Queue 1 Enable. This field is similar to the RXQ0EN field.
  - `00b` Queue not enabled
  - `01b` Queue enabled for AV
  - `10b` Queue enabled for DCB/Generic
  - `11b` Reserved
- **[1:0] RXQ0EN** - Receive Queue 0 Enable. This field indicates whether Rx Queue 0 is enabled for AV or DCB.
  - `00b` Queue not enabled
  - `01b` Queue enabled for AV
  - `10b` Queue enabled for DCB/Generic
  - `11b` Reserved

#### MAC_RxQ_Ctrl1 - MAC Rx Queue Control 1  <sub>(§76.17.66, PDF p.4143)</sub>
- Offset: `A4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Queue Control 1 register controls the routing of multicast, broadcast, AV, DCB, and untagged packets to the Rx queues.

- **[29] TBRQE** - Type Field Based Rx Queuing Enable. When this bit is set, it enables Type Field based Rx Queuing where the Type field of received packet is compared with programmed TYP field in MAC_TMRQ_Regs(#i) and if a match occurs the packet is routed to the corresponding TMRQ field.
- **[28] OMCBCQ** - Over-riding MC-BC queue priority select. - 1: Priority of MCBCQ is reduced and the received packet is first routed to PTPQ, AVCPQ, DCBCPQ depending on packet type. - 0: Received Multicast/Broadcast packet is routed to MCBCQ.
  - `0b` overriding MCBCQ priority disabled
  - `1b` overriding MCBCQ priority enabled
- **[26:24] FPRQ** - Frame Preemption Residue Queue. This field holds the Rx queue number to which the residual preemption frames must be forwarded. Preemption frames that are tagged and pass the SA/DA/VLAN filtering are routed based on PSRQ and all other frames are treated as residual frames and is routed to the queue number mentioned in this field. The Queue-0 is used as a default queue for express frames, so this field cannot be programmed to a value 0.
- **[23:22] TPQC** - Tagged PTP over Ethernet Packets Queuing Control.. This field controls the routing of the VLAN Tagged PTPoE packets. If DWC_EQOS_AV_ENABLE is selected in the configuration, the following programmable options are allowed. - 2'b00: VLAN Tagged PTPoE packets are routed as generic VLAN Tagged packet (based on PSRQ for only non-AV enabled Rx Queues). - 2'b01: VLAN Tagged PTPoE packets are routed to Rx Queue specified by PTPQ field (That Rx Queue can be enabled for AV or non-AV traffic). - 2'b10: VLAN Tagged PTPoE packets are routed to only AV enabled Rx Queues based on PSRQ. - 2'b11: Reserved If DWC_EQOS_AV_ENABLE is not selected in the configuration, the following programmable options are allowed. - 1'b0: VLAN Tagged PTPoE packets are routed as generic VLAN Tagged packet (based on PSRQ for DCB/Generic enabled Rx Queues). - 1'b1: VLAN Tagged PTPoE packets are routed to Rx Queues specified by PTPQ field.
- **[21] TACPQE** - Tagged AV Control Packets Queuing Enable.. When set, the MAC routes the received Tagged AV Control packets to the Rx queue specified by AVCPQ field. When reset, the MAC routes the received Tagged AV Control packets based on the tag priority matching the PSRQ fields in MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 registers.
  - `0b` Tagged AV Control Packets Queuing is disabled
  - `1b` Tagged AV Control Packets Queuing is enabled
- **[20] MCBCQEN** - Multicast and Broadcast Queue Enable. This bit specifies that Multicast or Broadcast packets routing to the Rx Queue is enabled and the Multicast or Broadcast packets must be routed to Rx Queue specified in MCBCQ field.
  - `0b` Multicast and Broadcast Queue is disabled
  - `1b` Multicast and Broadcast Queue is enabled
- **[18:16] MCBCQ** - Multicast and Broadcast Queue. This field specifies the Rx Queue onto which Multicast or Broadcast Packets are routed. Any Rx Queue enabled for Generic/DCB/AV traffic can be used to route the Multicast or Broadcast Packets.
  - `000b` Receive Queue 0
  - `001b` Receive Queue 1
  - `010b` Receive Queue 2
  - `011b` Receive Queue 3
  - `100b` Receive Queue 4
  - `101b` Receive Queue 5
  - `110b` Receive Queue 6
  - `111b` Receive Queue 7
- **[14:12] UPQ** - Untagged Packet Queue. This field indicates the Rx Queue to which Untagged Packets are to be routed. Any Rx Queue enabled for Generic/DCB/AV traffic can be used to route the Untagged Packets.
  - `000b` Receive Queue 0
  - `001b` Receive Queue 1
  - `010b` Receive Queue 2
  - `011b` Receive Queue 3
  - `100b` Receive Queue 4
  - `101b` Receive Queue 5
  - `110b` Receive Queue 6
  - `111b` Receive Queue 7
- **[10:8] DCBCPQ** - DCB Control Packets Queue. This field specifies the Rx queue on which the received DCB control packets are routed. The DCB data packets are routed based on the PSRQ field of the Transmit Flow Control Register of corresponding queue.
  - `000b` Receive Queue 0
  - `001b` Receive Queue 1
  - `010b` Receive Queue 2
  - `011b` Receive Queue 3
  - `100b` Receive Queue 4
  - `101b` Receive Queue 5
  - `110b` Receive Queue 6
  - `111b` Receive Queue 7
- **[6:4] PTPQ** - PTP Packets Queue. This field specifies the Rx queue on which the PTP packets sent over the Ethernet payload (not over IPv4 or IPv6) are routed. When the AV8021ASMEN bit of MAC_Timestamp_Control register is set, only untagged PTP over Ethernet packets are routed on an Rx Queue. If the bit is not set, then based on programming of TPQC field, both tagged and untagged PTPoE packets can be routed to this Rx Queue.
  - `000b` Receive Queue 0
  - `001b` Receive Queue 1
  - `010b` Receive Queue 2
  - `011b` Receive Queue 3
  - `100b` Receive Queue 4
  - `101b` Receive Queue 5
  - `110b` Receive Queue 6
  - `111b` Receive Queue 7
- **[2:0] AVCPQ** - AV Untagged Control Packets Queue. This field specifies the Receive queue on which the received AV tagged and untagged control packets are routed. The AV tagged (when TACPQE bit is set) and untagged control packets are routed to Receive queue specified by this field.
  - `000b` Receive Queue 0
  - `001b` Receive Queue 1
  - `010b` Receive Queue 2
  - `011b` Receive Queue 3
  - `100b` Receive Queue 4
  - `101b` Receive Queue 5
  - `110b` Receive Queue 6
  - `111b` Receive Queue 7

#### MAC_RxQ_Ctrl2 - MAC Rx Queue Control 2  <sub>(§76.17.67, PDF p.4146)</sub>
- Offset: `A8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the routing of tagged packets based on the USP (user Priority) field of the received packets to the RxQueues 0 to 3.

- **[23:16] PSRQ2** - Priorities Selected in the Receive Queue 2. This field decides the priorities assigned to Rx Queue 2. All packets with priorities that match the values set in this field are routed to Rx Queue 2. For example, if PSRQ2[1, 0] are set, packets with USP field equal to 1 or 0 are routed to Rx Queue 2. The software must ensure that the content of this field is mutually exclusive to the PSRQ fields for other queues, that is, the same priority is not mapped to multiple Rx queues. this field also determines the priorities to be included in the PFC packet sent to remote station when Rx Queue 2 crosses the flow control threshold settings.
- **[15:8] PSRQ1** - Priorities Selected in the Receive Queue 1. This field decides the priorities assigned to Rx Queue 1. All packets with priorities that match the values set in this field are routed to Rx Queue 1. For example, if PSRQ1[4] is set, packets with USP field equal to 4 are routed to Rx Queue 1. The software must ensure that the content of this field is mutually exclusive to the PSRQ fields for other queues, that is, the same priority is not mapped to multiple Rx queues. this field also determines the priorities to be included in the PFC packet sent to remote station when Rx Queue 1 crosses the flow control threshold settings.
- **[7:0] PSRQ0** - Priorities Selected in the Receive Queue 0. This field decides the priorities assigned to Rx Queue 0. All packets with priorities that match the values set in this field are routed to Rx Queue 0. For example, if PSRQ0[5] is set, packets with USP field equal to 5 are routed to Rx Queue 0. The software must ensure that the content of this field is mutually exclusive to the PSRQ fields for other queues, that is, the same priority is not mapped to multiple Rx queues. this field also determines the priorities to be included in the PFC packet sent to remote station when Rx Queue 0 crosses the flow control threshold settings.

#### MAC_Interrupt_Status - MAC Interrupt Status  <sub>(§76.17.68, PDF p.4148)</sub>
- Offset: `B0h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Interrupt Status register contains the status of interrupts.

- **[20] MFRIS** - MMC FPE Receive Interrupt Status. This bit is set high when an interrupt is generated in the MMC FPE Receive Interrupt Register. This bit is cleared when all bits in this interrupt register are cleared. This bit is valid only when you select the Enable MAC Management Counters (MMC) option along with FPE support.
  - `0b` MMC FPE Receive Interrupt status not active
  - `1b` MMC FPE Receive Interrupt status active
- **[19] MFTIS** - MMC FPE Transmit Interrupt Status. This bit is set high when an interrupt is generated in the MMC FPE Transmit Interrupt Register. This bit is cleared when all bits in this interrupt register are cleared. This bit is valid only when you select the Enable MAC Management Counters (MMC) option along with FPE support.
  - `0b` MMC FPE Transmit Interrupt status not active
  - `1b` MMC FPE Transmit Interrupt status active
- **[18] MDIOIS** - MDIO Interrupt Status. This bit indicates an interrupt event after the completion of MDIO operation. To reset this bit, the application has to read this bit/Write 1 to this bit when RCWE bit of MAC_CSR_SW_Ctrl register is set. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` MDIO Interrupt status not active
  - `1b` MDIO Interrupt status active
- **[17] FPEIS** - Frame Preemption Interrupt Status. This bit indicates an interrupt event during the operation of Frame Preemption (Bits[19:16] of MAC_FPE_CTRL_STS register is set). To reset this bit, the application must clear the event in MAC_FPE_CTRL_STS that has caused the Interrupt.
  - `0b` Frame Preemption Interrupt status not active
  - `1b` Frame Preemption Interrupt status active
- **[14] RXSTSIS** - Receive Status Interrupt. This bit indicates the status of received packets. This bit is set when the RWT bit is set in the MAC_Rx_Tx_Status register. This bit is cleared when the corresponding interrupt source bit is read (or corresponding interrupt source bit is written to 1 when RCWE bit of MAC_CSR_SW_Ctrl register is set) in the MAC_Rx_Tx_Status register.
  - `0b` Receive Interrupt status not active
  - `1b` Receive Interrupt status active
- **[13] TXSTSIS** - Transmit Status Interrupt. This bit indicates the status of transmitted packets. This bit is set when any of the following bits is set in the MAC_Rx_Tx_Status register: - Excessive Collision (EXCOL) - Late Collision (LCOL) - Excessive Deferral (EXDEF) - Loss of Carrier (LCARR) - No Carrier (NCARR) - Jabber Timeout (TJT) This bit is cleared when the corresponding interrupt source bit is read (or corresponding interrupt source bit is written to 1 when RCWE bit of MAC_CSR_SW_Ctrl register is set) in the MAC_Rx_Tx_Status register.
  - `0b` Transmit Interrupt status not active
  - `1b` Transmit Interrupt status active
- **[12] TSIS** - Timestamp Interrupt Status. If the Timestamp feature is enabled, this bit is set when any of the following conditions is true: - The system time value is equal to or exceeds the value specified in the Target Time High and Low registers. - There is an overflow in the Seconds register. - The Target Time Error occurred, that
is, programmed target time already elapsed. In configurations other than EQOS_CORE, when drop transmit status is enabled in MTL, this bit is set when the captured transmit timestamp is updated in the MAC_Tx_Timestamp_Status_Nanoseconds and Mac_TxTimestamp_Status_Seconds registers. This bit is cleared when the corresponding interrupt source bit is read (or corresponding interrupt source bit is written to 1 when RCWE bit of MAC_CSR_SW_Ctrl register is set) in the MAC_Timestamp_Status register.
  - `0b` Timestamp Interrupt status not active
  - `1b` Timestamp Interrupt status active
- **[10] MMCTXIS** - MMC Transmit Interrupt Status. This bit is set high when an interrupt is generated in the MMC Transmit Interrupt Register. This bit is cleared when all bits in this interrupt register are cleared. This bit is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` MMC Transmit Interrupt status not active
  - `1b` MMC Transmit Interrupt status active
- **[9] MMCRXIS** - MMC Receive Interrupt Status. This bit is set high when an interrupt is generated in the MMC Receive Interrupt Register. This bit is cleared when all bits in this interrupt register are cleared. This bit is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` MMC Receive Interrupt status not active
  - `1b` MMC Receive Interrupt status active
- **[8] MMCIS** - MMC Interrupt Status. This bit is set high when Bit 11, Bit 10, or Bit 9 is set high. This bit is cleared only when all these bits are low. This bit is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` MMC Interrupt status not active
  - `1b` MMC Interrupt status active
- **[3] PHYIS** - PHY Interrupt. This bit is set when rising edge is detected on the phy_intr_i input. This bit is cleared when this register is read (or this bit is written to 1 when RCWE bit of MAC_CSR_SW_Ctrl register is set).
  - `0b` PHY Interrupt not detected
  - `1b` PHY Interrupt detected
- **[0] RGSMIIIS** - RGMII or SMII Interrupt Status. This bit is set because of any change in value of the Link Status of RGMII or SMII interface (LNKSTS bit in MAC_PHYIF_Control_Status register). This bit is cleared when the MAC_PHYIF_Control_Status register is read (or LNKSTS bit of MAC_PHYIF_Control_Status register is written to 1 when RCWE bit of MAC_CSR_SW_Ctrl register is set). This bit is valid only when you select the optional RGMII or SMII PHY interface.
NOTE: This field is not testable by an automated register test.
  - `0b` RGMII or SMII Interrupt Status is not active
  - `1b` RGMII or SMII Interrupt Status is active

#### MAC_Interrupt_Enable - MAC Interrupt Enable  <sub>(§76.17.69, PDF p.4151)</sub>
- Offset: `B4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Interrupt Enable register contains the masks for generating the interrupts.

- **[18] MDIOIE** - MDIO Interrupt Enable. When this bit is set, it enables the assertion of the interrupt when MDIOIS field is set in the MAC_Interrupt_Status register.
  - `0b` MDIO Interrupt is disabled
  - `1b` MDIO Interrupt is enabled
- **[17] FPEIE** - Frame Preemption Interrupt Enable. When this bit is set, it enables the assertion of the interrupt when FPEIS field is set in the MAC_Interrupt_Status register.
  - `0b` Frame Preemption Interrupt is disabled
  - `1b` Frame Preemption Interrupt is enabled
- **[14] RXSTSIE** - Receive Status Interrupt Enable. When this bit is set, it enables the assertion of the interrupt signal because of the setting of RXSTSIS bit in the MAC_Interrupt_Status register.
  - `0b` Receive Status Interrupt is disabled
  - `1b` Receive Status Interrupt is enabled
- **[13] TXSTSIE** - Transmit Status Interrupt Enable. When this bit is set, it enables the assertion of the interrupt signal because of the setting of TXSTSIS bit in the MAC_Interrupt_Status register.
  - `0b` Timestamp Status Interrupt is disabled
  - `1b` Timestamp Status Interrupt is enabled
- **[12] TSIE** - Timestamp Interrupt Enable. When this bit is set, it enables the assertion of the interrupt signal because of the setting of TSIS bit in MAC_Interrupt_Status register.
  - `0b` Timestamp Interrupt is disabled
  - `1b` Timestamp Interrupt is enabled
- **[3] PHYIE** - PHY Interrupt Enable. When this bit is set, it enables the assertion of the interrupt signal because of the setting of PHYIS bit in MAC_Interrupt_Status register.
  - `0b` PHY Interrupt is disabled
  - `1b` PHY Interrupt is enabled
- **[0] RGSMIIIE** - RGMII or SMII Interrupt Enable. When this bit is set, it enables the assertion of the interrupt signal because of the setting of RGSMIIIS bit in MAC_Interrupt_Status register.
  - `0b` RGMII or SMII Interrupt is disabled
  - `1b` RGMII or SMII Interrupt is enabled

#### MAC_Rx_Tx_Status - MAC Rx Transmit Status  <sub>(§76.17.70, PDF p.4154)</sub>
- Offset: `B8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Transmit Status register contains the Receive and Transmit Error status.

- **[8] RWT** - Receive Watchdog Timeout. This bit is set when a packet with length greater than 2,048 bytes is received (10, 240 bytes when Jumbo Packet mode is enabled) and the WD bit is reset in the MAC_Configuration register. This bit is set when a packet with length greater than 16,383 bytes is received and the WD bit is set in the MAC_Configuration register. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` No receive watchdog timeout
  - `1b` Receive watchdog timed out
- **[5] EXCOLin** - Excessive Collisions. When the DTXSTS bit is set in the MTL_Operation_Mode register, this bit indicates that the transmission aborted after 16 successive collisions while attempting to transmit the current packet. If the DR bit is set
the MAC_Configuration register, this bit is set after the first collision and the packet transmission is aborted. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` No collision
  - `1b` Excessive collision is sensed
- **[4] LCOL** - Late Collision. When the DTXSTS bit is set in the MTL_Operation_Mode register, this bit indicates that the packet transmission aborted because a collision occurred after the collision window (64 bytes including Preamble in MII mode; 512 bytes including Preamble and Carrier Extension in GMII mode). This bit is not valid if the Underflow error occurs. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` No collision
  - `1b` Late collision is sensed
- **[3] EXDEF** - Excessive Deferral. When the DTXSTS bit is set in the MTL_Operation_Mode register and the DC bit is set in the MAC_Configuration register, this bit indicates that the transmission ended because of excessive deferral of over 24,288 bit times (155,680 in 1000/2500 Mbps mode or when Jumbo packet is enabled). Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` No Excessive deferral
  - `1b` Excessive deferral
- **[2] LCARR** - Loss of Carrier. When the DTXSTS bit is set in the MTL_Operation_Mode register, this bit indicates that the loss of carrier occurred during packet transmission, that is, the PHY_CRS_I signal was inactive for one or more transmission clock periods during packet transmission. This bit is valid only for packets transmitted without collision. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Carrier is present
  - `1b` Loss of carrier
- **[1] NCARR** - No Carrier. When the DTXSTS bit is set in the MTL_Operation_Mode register, this bit indicates that the carrier signal from the PHY is not present at the end of preamble transmission. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Carrier is present
  - `1b` No carrier
- **[0] TJT** - Transmit Jabber Timeout. This bit indicates that the Transmit Jabber Timer expired which happens when the packet size exceeds 2,048 bytes (10,240 bytes when the Jumbo packet is enabled) and JD bit is reset in the MAC_Configuration register. This bit is set when the packet size exceeds 16,383 bytes and the JD bit is set in the MAC_Configuration register. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` No Transmit Jabber Timeout
  - `1b` Transmit Jabber Timeout occurred

#### MAC_PHYIF_Control_Status - MAC Physical Interface Control Status  <sub>(§76.17.71, PDF p.4156)</sub>
- Offset: `F8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PHYIF_Control_St | F8h ; atus

The PHY Interface Control and Status register indicates the status signals received by the SGMII, RGMII, or SMII interface (selected at reset) from the PHY. This register is optional.

- **[19] LNKSTS** - Link Status. This bit indicates whether the link is up (1'b1) or down (1'b0).
NOTE: This field is not testable by an automated register test.
  - `0b` Link down
  - `1b` Link up
- **[18:17] LNKSPEED** - Link Speed. This bit indicates the current speed of the link.
NOTE: This field is not testable by an automated register test.
  - `00b` 2.5 MHz
  - `01b` 25 MHz
  - `10b` 125 MHz
  - `11b` Reserved
- **[16] LNKMOD** - Link Mode. This bit indicates the current mode of operation of the link.
NOTE: This field is not testable by an automated register test.
  - `0b` Half-duplex mode
  - `1b` Full-duplex mode
- **[1] LUD** - Link Up or Down. This bit indicates whether the link is up or down during transmission of configuration in the RGMII, SGMII, or SMII interface.
  - `0b` Link down
  - `1b` Link up
- **[0] TC** - Transmit Configuration in RGMII, SGMII, or SMII. When set, this bit enables the transmission of duplex mode, link speed, and link up or down information to the PHY in the RGMII, SMII, or SGMII port. When this bit is reset, no such information is driven to the PHY. The details of this feature are provided in the following sections: - "Reduced Gigabit Media Independent Interface" - "Serial Media Independent Interface" - "Serial Gigabit Media Independent Interface"
  - `0b` Disable Transmit Configuration in RGMII, SGMII, or SMII
  - `1b` Enable Transmit Configuration in RGMII, SGMII, or SMII

#### MAC_Version - MAC Version  <sub>(§76.17.72, PDF p.4158)</sub>
- Offset: `110h` | Width: 32 | Access: R | Reset: `0000_1052h`

Identifies the version of the module.

- **[15:8] USERVER** - User-defined Version (configured with coreConsultant). User-defined Version (configured with coreConsultant)
- **[7:0] IPVER** - IP version

#### MAC_Debug - MAC Debug  <sub>(§76.17.73, PDF p.4159)</sub>
- Offset: `114h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Debug register provides the debug status of various MAC blocks.

- **[18:17] TFCSTS** - MAC Transmit Packet Controller Status. This field indicates the state of the MAC Transmit Packet Controller module.
  - `00b` Idle state
  - `01b` Waiting for one of the following: Status of the previous packet OR IPG or back off period to be over
  - `10b` Generating and transmitting a Pause control packet (in full-duplex mode)
  - `11b` Transferring input packet for transmission
- **[16] TPESTS** - MAC GMII or MII Transmit Protocol Engine Status. When this bit is set, it indicates that the MAC GMII or MII transmit protocol engine is actively transmitting data, and it is not in the Idle state.
  - `0b` MAC GMII or MII Transmit Protocol Engine Status not detected
  - `1b` MAC GMII or MII Transmit Protocol Engine Status detected
- **[2:1] RFCFCSTS** - MAC Receive Packet Controller FIFO Status. When this bit is set, this field indicates the active state of the small FIFO Read and Write controllers of the MAC Receive Packet Controller module.
- **[0] RPESTS** - MAC GMII or MII Receive Protocol Engine Status. When this bit is set, it indicates that the MAC GMII or MII receive protocol engine is actively receiving data, and it is not in the Idle state.
  - `0b` MAC GMII or MII Receive Protocol Engine Status not detected
  - `1b` MAC GMII or MII Receive Protocol Engine Status detected

#### MAC_HW_Feature0 - MAC Hardware Feature 0  <sub>(§76.17.74, PDF p.4160)</sub>
- Offset: `11Ch` | Width: 32 | Access: R | Reset: `0E09_5337h`

This register indicates the presence of first set of the optional features or functions of the DWC_ether_qos. The software driver can use this register to dynamically enable or disable the programs related to the optional blocks. Note: All bits are set or reset according to the features selected while configuring the IP in coreConsultant.

- **[30:28] ACTPHYSEL** - Active PHY Selected. When you have multiple PHY interfaces in your configuration, this field indicates the sampled value of PHY_INTF_SEL_I during reset de-assertion.
  - `000b` GMII or MII
  - `001b` RGMII
  - `010b` SGMII
  - `011b` TBI
  - `100b` RMII
  - `101b` RTBI
  - `110b` SMII
  - `111b` RevMII
- **[27] SAVLANINS** - Source Address or VLAN Insertion Enable. This bit is set to 1 when the Enable SA and VLAN Insertion on Tx option is selected
  - `0b` Source Address or VLAN Insertion Enable option is not selected
  - `1b` Source Address or VLAN Insertion Enable option is selected
- **[26:25] TSSTSSEL** - Timestamp System Time Source. This bit indicates the source of the Timestamp system time: This bit is set to 1 when the Enable IEEE 1588 Timestamp Support option is selected
  - `00b` Internal
  - `01b` External
  - `10b` Both
  - `11b` Reserved
- **[24] MACADR64SEL** - MAC Addresses 64-127 Selected. This bit is set to 1 when the Enable Additional 64 MAC Address Registers (64-127) option is selected
  - `0b` MAC Addresses 64-127 Select option is not selected
  - `1b` MAC Addresses 64-127 Select option is selected
- **[23] MACADR32SEL** - MAC Addresses 32-63 Selected. This bit is set to 1 when the Enable Additional 32 MAC Address Registers (32-63) option is selected
  - `0b` MAC Addresses 32-63 Select option is not selected
  - `1b` MAC Addresses 32-63 Select option is selected
- **[22:18] ADDMACADRSEL** - MAC Addresses 1-31 Selected. This bit is set to 1 when the non-zero value is selected for Enable Additional 1-31 MAC Address Registers option
- **[16] RXCOESEL** - Receive Checksum Offload Enabled. This bit is set to 1 when the Enable Receive TCP/IP Checksum Check option is selected
  - `0b` Receive Checksum Offload Enable option is not selected
  - `1b` Receive Checksum Offload Enable option is selected
- **[14] TXCOESEL** - Transmit Checksum Offload Enabled. This bit is set to 1 when the Enable Transmit TCP/IP Checksum Insertion option is selected
  - `0b` Transmit Checksum Offload Enable option is not selected
  - `1b` Transmit Checksum Offload Enable option is selected
- **[13] EEESEL** - Energy Efficient Ethernet Enabled. This bit is set to 1 when the Enable Energy Efficient Ethernet (EEE) option is selected
  - `0b` Energy Efficient Ethernet Enable option is not selected
  - `1b` Energy Efficient Ethernet Enable option is selected
- **[12] TSSEL** - IEEE 1588-2008 Timestamp Enabled. This bit is set to 1 when the Enable IEEE 1588 Timestamp Support option is selected
  - `0b` IEEE 1588-2008 Timestamp Enable option is not selected
  - `1b` IEEE 1588-2008 Timestamp Enable option is selected
- **[9] ARPOFFSEL** - ARP Offload Enabled. This bit is set to 1 when the Enable IPv4 ARP Offload option is selected
  - `0b` ARP Offload Enable option is not selected
  - `1b` ARP Offload Enable option is selected
- **[8] MMCSEL** - RMON Module Enable. This bit is set to 1 when the Enable MAC Management Counters (MMC) option is selected
  - `0b` RMON Module Enable option is not selected
  - `1b` RMON Module Enable option is selected
- **[7] MGKSEL** - PMT Magic Packet Enable. This bit is set to 1 when the Enable Magic Packet Detection option is selected
  - `0b` PMT Magic Packet Enable option is not selected
  - `1b` PMT Magic Packet Enable option is selected
- **[6] RWKSEL** - PMT Remote Wake-up Packet Enable. This bit is set to 1 when the Enable Remote Wake-Up Packet Detection option is selected
  - `0b` PMT Remote Wake-up Packet Enable option is not selected
  - `1b` PMT Remote Wake-up Packet Enable option is selected
- **[5] SMASEL** - SMA (MDIO) Interface. This bit is set to 1 when the Enable Station Management (MDIO Interface) option is selected
  - `0b` SMA (MDIO) Interface not selected
  - `1b` SMA (MDIO) Interface selected
- **[4] VLHASH** - VLAN Hash Filter Selected. This bit is set to 1 when the Enable VLAN Hash Table Based Filtering option is selected
  - `0b` VLAN Hash Filter not selected
  - `1b` VLAN Hash Filter selected
- **[3] PCSSEL** - PCS Registers (TBI, SGMII, or RTBI PHY interface). This bit is set to 1 when the TBI, SGMII, or RTBI PHY interface option is selected
  - `0b` No PCS Registers (TBI, SGMII, or RTBI PHY interface)
  - `1b` PCS Registers (TBI, SGMII, or RTBI PHY interface)
- **[2] HDSEL** - Half-duplex Support. This bit is set to 1 when the half-duplex mode is selected
  - `0b` No Half-duplex support
  - `1b` Half-duplex support
- **[1] GMIISEL** - 1000 Mbps Support. This bit is set to 1 when 1000 Mbps is selected as the Mode of Operation
  - `0b` No 1000 Mbps support
  - `1b` 1000 Mbps support
- **[0] MIISEL** - 10 or 100 Mbps Support. This bit is set to 1 when 10/100 Mbps is selected as the Mode of Operation
  - `0b` No 10 or 100 Mbps support
  - `1b` 10 or 100 Mbps support

#### MAC_HW_Feature1 - MAC Hardware Feature 1  <sub>(§76.17.75, PDF p.4164)</sub>
- Offset: `120h` | Width: 32 | Access: R | Reset: `431B_29E7h`

This register indicates the presence of second set of the optional features or functions of the DWC_ether_qos. The software driver can use this register to dynamically enable or disable the programs related to the optional blocks. Note: All bits are set or reset according to the features selected while configuring the IP in coreConsultant.

- **[30:27] L3L4FNUM** - Total number of L3 or L4 Filters. This field indicates the total number of L3 or L4 filters:
  - `0000b` No L3 or L4 Filter
  - `0001b` 1 L3 or L4 Filter
  - `0010b` 2 L3 or L4 Filters
  - `0011b` 3 L3 or L4 Filters
  - `0100b` 4 L3 or L4 Filters
  - `0101b` 5 L3 or L4 Filters
  - `0110b` 6 L3 or L4 Filters
  - `0111b` 7 L3 or L4 Filters
  - `1000b` 8 L3 or L4 Filters
- **[25:24] HASHTBLSZ** - Hash Table Size. This field indicates the size of the hash table:
  - `00b` No hash table
  - `01b` 64
  - `10b` 128
  - `11b` 256
- **[23] POUOST** - One Step for PTP over UDP/IP Feature Enable. This bit is set to 1 when the Enable One step timestamp for PTP over UDP/IP feature is selected.
  - `0b` One Step for PTP over UDP/IP Feature is not selected
  - `1b` One Step for PTP over UDP/IP Feature is selected
- **[21] RAVSEL** - Rx Side Only AV Feature Enable. This bit is set to 1 when the Enable Audio Video Bridging option on Rx Side Only is selected.
  - `0b` Rx Side Only AV Feature is not selected
  - `1b` Rx Side Only AV Feature is selected
- **[20] AVSEL** - AV Feature Enable. This bit is set to 1 when the Enable Audio Video Bridging option is selected.
  - `0b` AV Feature is not selected
  - `1b` AV Feature is selected
- **[19] DBGMEMA** - DMA Debug Registers Enable. This bit is set to 1 when the Debug Mode Enable option is selected
  - `0b` DMA Debug Registers option is not selected
  - `1b` DMA Debug Registers option is selected
- **[18] TSOEN** - TCP Segmentation Offload Enable. This bit is set to 1 when the Enable TCP Segmentation Offloading for TCP/IP Packets option is selected
  - `0b` TCP Segmentation Offload Feature is not selected
  - `1b` TCP Segmentation Offload Feature is selected
- **[17] SPHEN** - Split Header Feature Enable. This bit is set to 1 when the Enable Split Header Structure option is selected
  - `0b` Split Header Feature is not selected
  - `1b` Split Header Feature is selected
- **[16] DCBEN** - DCB Feature Enable. This bit is set to 1 when the Enable Data Center Bridging option is selected
  - `0b` DCB Feature is not selected
  - `1b` DCB Feature is selected
- **[15:14] ADDR64** - Address Width.. This field indicates the configured address width:
  - `00b` 32
  - `01b` 40
  - `10b` 48
  - `11b` Reserved
- **[13] ADVTHWORD** - IEEE 1588 High Word Register Enable. This bit is set to 1 when the Add IEEE 1588 Higher Word Register option is selected
  - `0b` IEEE 1588 High Word Register option is not selected
  - `1b` IEEE 1588 High Word Register option is selected
- **[12] PTOEN** - PTP Offload Enable. This bit is set to 1 when the Enable PTP Timestamp Offload Feature is selected.
  - `0b` PTP Offload feature is not selected
  - `1b` PTP Offload feature is selected
- **[11] OSTEN** - One-Step Timestamping Enable. This bit is set to 1 when the Enable One-Step Timestamp Feature is selected.
  - `0b` One-Step Timestamping feature is not selected
  - `1b` One-Step Timestamping feature is selected
- **[10:6] TXFIFOSIZE** - MTL Transmit FIFO Size. This field contains the configured value of MTL Tx FIFO in bytes expressed as Log to base 2 minus 7, that is, Log2(TXFIFO_SIZE) -7: 0_0000b - 128 bytes 0_0001b - 256 bytes 0_0010b - 512 bytes 0_0011b - 1024 bytes 0_0100b - 2048 bytes 0_0101b - 4096 bytes 0_0110b - 8192 bytes 0_0111b - 16384 bytes 0_1000b - 32 KB 0_1001b - 64 KB 0_1010b - 128 KB 0_1011b - Reserved
- **[5] SPRAM** - Single Port RAM Enable. This bit is set to 1 when the Use single port RAM Feature is selected.
  - `0b` Single Port RAM feature is not selected
  - `1b` Single Port RAM feature is selected
- **[4:0] RXFIFOSIZE** - MTL Receive FIFO Size. This field contains the configured value of MTL Rx FIFO in bytes expressed as Log to base 2 minus 7, that is, Log2(RXFIFO_SIZE) -7: 0_0000b - 128 bytes 0_0001b - 256 bytes 0_0010b - 512 bytes 0_0011b - 1024 bytes 0_0100b - 2048 bytes 0_0101b - 4096 bytes 0_0110b - 8192 bytes 0_0111b - 16384 bytes 0_1000b - 32 KB 0_1001b - 64 KB 0_1010b - 128 KB 0_1011b - 256 KB 0_1100b - Reserved

#### MAC_HW_Feature2 - MAC Hardware Feature 2  <sub>(§76.17.76, PDF p.4168)</sub>
- Offset: `124h` | Width: 32 | Access: R | Reset: `0408_2082h`

This register indicates the presence of third set of the optional features or functions of the DWC_ether_qos. The software driver can use this register to dynamically enable or disable the programs related to the optional blocks.

- **[30:28] AUXSNAPNUM** - Number of Auxiliary Snapshot Inputs. This field indicates the number of auxiliary snapshot inputs:
  - `000b` No auxiliary input
  - `001b` 1 auxiliary input
  - `010b` 2 auxiliary input
  - `011b` 3 auxiliary input
  - `100b` 4 auxiliary input
  - `101b` Reserved
- **[26:24] PPSOUTNUM** - Number of PPS Outputs. This field indicates the number of PPS outputs:
  - `000b` No PPS output
  - `001b` 1 PPS output
  - `010b` 2 PPS output
  - `011b` 3 PPS output
  - `100b` 4 PPS output
  - `101b` Reserved
- **[23:22] TDCSZ** - Tx DMA Descriptor Cache Size in terms of 16 bytes descriptors:
  - `00` Cache Not configured 01 - 4 16 bytes descriptor 10 - 8 16 bytes descriptor 11 - 16 16 bytes descriptor
- **[21:18] TXCHCNT** - Number of DMA Transmit Channels. This field indicates the number of DMA Transmit channels:
  - `0000b` 1 MTL Tx Channel
  - `0001b` 4
  - `0010b` 8
  - `0011b` 16
  - `0100b` 5 MTL Tx Channels
  - `0101b` 6 MTL Tx Channels
  - `0110b` 7 MTL Tx Channels
  - `0111b` 8 MTL Tx Channels
- **[17:16] RDCSZ** - Rx DMA Descriptor Cache Size in terms of 16 bytes descriptors:
  - `00` Cache Not configured 01 - 4 16 bytes descriptor 10 - 8 16 bytes descriptor 11 - 16 16 bytes descriptor
- **[15:12] RXCHCNT** - Number of DMA Receive Channels. This field indicates the number of DMA Receive channels:
  - `0000b` 1 MTL Rx Channel
  - `0001b` 4
  - `0010b` 8
  - `0011b` 16
  - `0100b` 5 MTL Rx Channels
  - `0101b` 6 MTL Rx Channels
  - `0110b` 7 MTL Rx Channels
  - `0111b` 8 MTL Rx Channels
- **[9:6] TXQCNT** - Number of MTL Transmit Queues. This field indicates the number of MTL Transmit queues:
  - `0000b` 1 MTL Tx Queue
  - `0001b` 2 MTL Tx Queues
  - `0010b` 3 MTL Tx Queues
  - `0011b` 4 MTL Tx Queues
  - `0100b` 5 MTL Tx Queues
  - `0101b` 6 MTL Tx Queues
  - `0110b` 7 MTL Tx Queues
  - `0111b` 8 MTL Tx Queues
- **[3:0] RXQCNT** - Number of MTL Receive Queues. This field indicates the number of MTL Receive queues:
  - `0000b` 1 MTL Rx Queue
  - `0001b` 2 MTL Rx Queues
  - `0010b` 3 MTL Rx Queues
  - `0011b` 4 MTL Rx Queues
  - `0100b` 5 MTL Rx Queues
  - `0101b` 6 MTL Rx Queues
  - `0110b` 7 MTL Rx Queues
  - `0111b` 8 MTL Rx Queues

#### MAC_HW_Feature3 - MAC Hardware Feature 3  <sub>(§76.17.77, PDF p.4171)</sub>
- Offset: `128h` | Width: 32 | Access: R | Reset: `2C37_1635h`

This register indicates the presence of fourth set the optional features or functions of the DWC_ether_qos. The software driver can use this register to dynamically enable or disable the programs related to the optional blocks.

- **[29:28] ASP** - Automotive Safety Package. Following are the encoding for the different Safety features
  - `00b` No Safety features selected
  - `01b` Only "ECC protection for external memory" feature is selected
  - `10b` All the Automotive Safety features are selected without the "Parity Port Enable for external interface" feature
  - `11b` All the Automotive Safety features are selected with the "Parity Port Enable for external interface" feature
- **[27] TBSSEL** - Time Based Scheduling Enable. This bit is set to 1 when the Time Based Scheduling feature is selected.
  - `0b` Time Based Scheduling Enable feature is not selected
  - `1b` Time Based Scheduling Enable feature is selected
- **[26] FPESEL** - Frame Preemption Enable. This bit is set to 1 when the Enable Frame preemption feature is selected.
  - `0b` Frame Preemption Enable feature is not selected
  - `1b` Frame Preemption Enable feature is selected
- **[21:20] ESTWID** - Width of the Time Interval field in the Gate Control List. This field indicates the width of the Configured Time Interval Field
  - `00b` Width not configured
  - `01b` 16
  - `10b` 20
  - `11b` 24
- **[19:17] ESTDEP** - Depth of the Gate Control List. This field indicates the depth of Gate Control list expressed as Log2(DWC_EQOS_EST_DEP)-5
  - `000b` No Depth configured
  - `001b` 64
  - `010b` 128
  - `011b` 256
  - `100b` 512
  - `101b` 1024
  - `110b` Reserved
- **[16] ESTSEL** - Enhancements to Scheduled Traffic Enable. This bit is set to 1 when the Enable Enhancements to Scheduling Traffic feature is selected.
  - `0b` Enable Enhancements to Scheduling Traffic feature is not selected
  - `1b` Enable Enhancements to Scheduling Traffic feature is selected
- **[14:13] FRPES** - Flexible Receive Parser Table Entries size. This field indicates the Max Number of Parser Entries supported by Flexible Receive Parser.
  - `00b` 64 Entries
  - `01b` 128 Entries
  - `10b` 256 Entries
  - `11b` Reserved
- **[12:11] FRPBS** - Flexible Receive Parser Buffer size. This field indicates the supported Max Number of bytes of the packet data to be Parsed by Flexible Receive Parser.
  - `00b` 64 Bytes
  - `01b` 128 Bytes
  - `10b` 256 Bytes
  - `11b` Reserved
- **[10] FRPSEL** - Flexible Receive Parser Selected. This bit is set to 1 when the Enable Flexible Programmable Receive Parser option is selected.
  - `0b` Flexible Receive Parser feature is not selected
  - `1b` Flexible Receive Parser feature is selected
- **[9] PDUPSEL** - Broadcast/Multicast Packet Duplication. This bit is set to 1 when the Broadcast/Multicast Packet Duplication feature is selected.
  - `0b` Broadcast/Multicast Packet Duplication feature is not selected
  - `1b` Broadcast/Multicast Packet Duplication feature is selected
- **[5] DVLAN** - Double VLAN Tag Processing Selected. This bit is set to 1 when the Enable Double VLAN Processing Feature is selected.
  - `0b` Double VLAN option is not selected
  - `1b` Double VLAN option is selected
- **[4] CBTISEL** - Queue/Channel based VLAN tag insertion on Tx Enable. This bit is set to 1 when the Enable Queue/Channel based VLAN tag insertion on Tx Feature is selected.
  - `0b` Enable Queue/Channel based VLAN tag insertion on Tx feature is not selected
  - `1b` Enable Queue/Channel based VLAN tag insertion on Tx feature is selected
- **[2:0] NRVF** - Number of Extended VLAN Tag Filters Enabled. This field indicates the Number of Extended VLAN Tag Filters selected:
  - `000b` No Extended Rx VLAN Filters
  - `001b` 4 Extended Rx VLAN Filters
  - `010b` 8 Extended Rx VLAN Filters
  - `011b` 16 Extended Rx VLAN Filters
  - `100b` 24 Extended Rx VLAN Filters
  - `101b` 32 Extended Rx VLAN Filters
  - `110b` Reserved

#### MAC_MDIO_Address - MAC MDIO Address  <sub>(§76.17.82, PDF p.4185)</sub>
- Offset: `200h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MDIO Address register controls the management cycles to external PHY through a management interface.

- **[27] PSE** - Preamble Suppression Enable. When this bit is set, the SMA suppresses the 32-bit preamble and transmits MDIO frames with only 1 preamble bit. When this bit is 0, the MDIO frame always has 32 bits of preamble as defined in the IEEE specifications.
  - `0b` Preamble Suppression disabled
  - `1b` Preamble Suppression enabled
- **[26] BTB** - Back to Back transactions. When this bit is set and the NTC has value greater than 0, then the MAC informs the completion of a read or write command at the end of frame transfer (before the trailing clocks are transmitted). The software can thus initiate the next command which is executed immediately irrespective of the number trailing clocks generated for the previous frame. When this bit is reset, then the read/write command completion (GB is cleared) only after the trailing clocks are generated. In this mode, it is ensured that the NTC is always generated after each frame. This bit must not be set when NTC=0.
  - `0b` Back to Back transactions disabled
  - `1b` Back to Back transactions enabled
- **[25:21] PA** - Physical Layer Address. This field indicates which Clause 22 PHY devices (out of 32 devices) the MAC is accessing. This field indicates which Clause 45 capable PHYs (out of 32 PHYs) the MAC is accessing.
NOTE: This field is not testable by an automated register test.
- **[20:16] RDA** - Register/Device Address. These bits select the PHY register in selected Clause 22 PHY device. These bits select the Device (MMD) in selected Clause 45 capable PHY.
- **[14:12] NTC** - Number of Trailing Clocks. This field controls the number of trailing clock cycles generated on GMII_MDC_O (MDC) after the end of transmission of MDIO frame. The valid values can be from 0 to 7. Programming the value to 3'h3 indicates that there are additional three clock cycles on the MDC line after the end of MDIO frame transfer.
  - `000b` Loopback is disabled
  - `001b` Loopback is enabled
- **[11:8] CR** - CSR Clock Range. The CSR Clock Range selection determines the frequency of the MDC clock according to the CSR clock frequency used in your design: - 0000: CSR clock = 60-100 MHz; MDC clock = CSR clock/42 - 0001: CSR clock = 100-150 MHz; MDC clock = CSR clock/62 - 0010: CSR clock = 20-35 MHz; MDC clock = CSR clock/16 - 0011: CSR clock = 35-60 MHz; MDC clock = CSR clock/26 - 0100: CSR clock = 150-250 MHz; MDC clock = CSR clock/102 - 0101: CSR clock = 250-300 MHz; MDC clock = CSR clock/124 - 0110: CSR clock = 300-500 MHz; MDC clock = CSR clock/204 - 0111: CSR clock = 500-800 MHz; MDC clock = CSR clock/324 The suggested range of CSR clock frequency applicable for each value (when Bit 11 = 0) ensures that the MDC clock is approximately between 1.0 MHz to 2.5 MHz frequency range. When Bit 11 is set, you can achieve a higher frequency of the MDC clock than the frequency limit of 2.5 MHz (specified in the IEEE 802.3) and program a clock divider of lower value. For example, when
CSR clock is of 100 MHz frequency and you program these bits as 1010, the resultant MDC clock is of 12.5 MHz which is beyond the range specified in IEEE 802.3. Program the following values only if the interfacing chips support faster MDC clocks: - 1000: CSR clock/4 - 1001: CSR clock/6 - 1010: CSR clock/8 - 1011: CSR clock/10 - 1100: CSR clock/12 - 1101: CSR clock/14 - 1110: CSR clock/16 - 1111: CSR clock/18 These bits are not used for accessing RevMII. These bits are read-only if the RevMII interface is selected as single PHY interface.
- **[4] SKAP** - Skip Address Packet. When this bit is set, the SMA does not send the address packets before read, write, or post-read increment address packets. This bit is valid only when C45E is set.
  - `0b` Skip Address Packet is disabled
  - `1b` Skip Address Packet is enabled
- **[3] GOC_1** - GMII Operation Command 1. This bit is higher bit of the operation command to the PHY or RevMII, GOC_1 and GOC_O is encoded as follows: - 00: Reserved - 01: Write - 10: Post Read Increment Address for Clause 45 PHY - 11: Read When Clause 22 PHY or RevMII is enabled, only Write and Read commands are valid.
NOTE: This field is not testable by an automated register test.
  - `0b` GMII Operation Command 1 is disabled
  - `1b` GMII Operation Command 1 is enabled
- **[2] GOC_0** - GMII Operation Command 0. This is the lower bit of the operation command to the PHY or RevMII. When in SMA mode (MDIO master) this bit along with GOC_1 determines the operation to be performed to the PHY. When only RevMII is selected in configuration this bit is read-only and tied to 1.
  - `0b` GMII Operation Command 0 is disabled
  - `1b` GMII Operation Command 0 is enabled
- **[1] C45E** - Clause 45 PHY Enable. When this bit is set, Clause 45 capable PHY is connected to MDIO. When this bit is reset, Clause 22 capable PHY is connected to MDIO.
  - `0b` Clause 45 PHY is disabled
  - `1b` Clause 45 PHY is enabled
- **[0] GB** - GMII Busy. The application sets this bit to instruct the SMA to initiate a Read or Write access to the MDIO slave. The MAC clears this bit after the MDIO frame transfer is completed. Hence the software must not write or change any of the fields in MAC_MDIO_Address and MAC_MDIO_Data registers as long as this bit is
set. For write transfers, the application must first write 16-bit data in the GDl field (and also RA field when C45E is set) in MAC_MDIO_Data register before setting this bit. When C45E is set, it should also write into the RA field of MAC_MDIO_Data register before initiating a read transfer. When a read transfer is completed (GB=0), the data read from the PHY register is valid in the GD field of the MAC_MDIO_Data register. Note: Even if the addressed PHY is not present, there is no change in the functionality of this bit. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` GMII Busy is disabled
  - `1b` GMII Busy is enabled

#### MAC_MDIO_Data - MAC MDIO Data  <sub>(§76.17.83, PDF p.4188)</sub>
- Offset: `204h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MDIO Data register stores the Write data to be written to the PHY register located at the address specified in MAC_MDIO_Address. This register also stores the Read data from the PHY register located at the address specified by MDIO Address register.

- **[31:16] RA** - Register Address. This field is valid only when C45E is set. It contains the Register Address in the PHY to which the MDIO frame is intended for.
NOTE: This field is not testable by an automated register test.
- **[15:0] GD** - GMII Data. This field contains the 16-bit data value read from the PHY or RevMII after a Management Read operation or the 16-bit data value to be written to the PHY or RevMII before a Management Write operation.
NOTE: This field is not testable by an automated register test.

- **MAC_ARP_Address** @`210h` (§76.17.84, p.4189) MAC ARP Address - [31:0] `ARPPA`: This field contains the IPv4 Destination Address of the MAC. This address is used for perfect match with the Protocol Address of Target field in the received ARP packet. This field is available only when the Enable IPv4 ARP Offload option is selected.
#### MAC_CSR_SW_Ctrl - MAC CSR Software Control  <sub>(§76.17.85, PDF p.4190)</sub>
- Offset: `230h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains software programmable controls for changing the CSR access response and status bits clearing.

- **[8] SEEN** - Slave Error Response Enable. When this bit is set, the MAC responds with Slave Error for accesses to reserved registers in CSR space. When this bit is reset, the MAC responds with Okay response to any register accessed from CSR space.
  - `0b` Slave Error Response is disabled
  - `1b` Slave Error Response is enabled
- **[0] RCWE** - Register Clear on Write 1 Enable. When this bit is set, the access mode of some register fields changes to Clear on Write 1, the application needs to set that respective bit to 1 to clear it. When this bit is reset, the access mode of these register fields remain as Clear on Read.
  - `0b` Register Clear on Write 1 is disabled
  - `1b` Register Clear on Write 1 is enabled

#### MAC_Ext_Cfg1 - MAC Extended Configuration 1  <sub>(§76.17.87, PDF p.4193)</sub>
- Offset: `238h` | Width: 32 | Access: RW | Reset: `0002_0002h`

This register contains Split mode control field and offset field for Split Header feature.

- **[24] SAVE** - Split AV Enable. - When this bit is set to 1, and the received packet is an AV Type packet, the header is split at SAVO bytes from the beginning of Length/Type field of the packet, for L2 Split. - When this bit is set to 0, header is split at SPLOFST bytes from the beginning of Length/Type field of the frame, for L2 Split.
- **[22:16] SAVO** - Split AV Offset. When SAVE bit is set to 1, and the received packet is an AV Type packet, these bits indicate the value of the offset from the beginning of Length/Type field at which header should be split, when appropriate SPLM is selected. The reset value of this field is 2 bytes, indicating a split at L2 header. Value is in terms of bytes.
- **[9:8] SPLM** - Split Mode. These bits indicate the mode of splitting the incoming Rx packets. They are
  - `00b` Split at L3/L4 header
  - `01b` Split at L2 header with an offset. Always Split at SPLOFST bytes from the beginning of Length/Type field of the Frame
  - `10b` Combination mode: Split similar to SPLM=00 for IP packets that are untagged or tagged and VLAN stripped
  - `11b` Reserved
- **[6:0] SPLOFST** - Split Offset. These bits indicate the value of offset from the beginning of Length/Type field at which header split should take place when the appropriate SPLM is selected. The reset value of this field is 2 bytes indicating a split at L2 header. Value is in terms of bytes.

#### MAC_Address0_High - MAC Address 0 High  <sub>(§76.17.90, PDF p.4196)</sub>
- Offset: `300h` | Width: 32 | Access: RW | Reset: `8000_FFFFh`

The MAC Address0 High register holds the upper 16 bits of the first 6-byte MAC address of the station. The first DA byte that is received on the (G)MII interface corresponds to the LS byte (Bits [7:0]) of the MAC Address Low register. For example, if 0x112233445566 is received (0x11 in lane 0 of the first column) on the (G)MII as the destination address, then the MacAddress0 Register [47:0] is compared with 0x665544332211. If the MAC address registers are configured to be double-synchronized to the (G)MII clock domains, then the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the MAC Address0 Low Register are written. For proper synchronization updates, the consecutive writes to this Address Low Register should be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. This bit is always set to 1.
  - `0b` INVALID : This bit must be always set to 1
  - `1b` This bit is always set to 1
- **[18:16] DCS** - DMA Channel Select. If the PDC bit of MAC_Ext_Configuration register is not set: This field contains the binary representation of the DMA Channel number to which an Rx packet whose DA matches the MAC Address0 content is routed. If the PDC bit of MAC_Ext_Configuration register is set: This field contains the one-hot representation of one or more DMA Channel numbers to which an Rx packet whose DA matches the MAC Address0 content is routed.
- **[15:0] ADDRHI** - MAC Address0[47:32]. This field contains the upper 16 bits [47:32] of the first 6-byte MAC address. The MAC uses this field for filtering the received packets and inserting the MAC address in the Transmit Flow Control (Pause) Packets.

- **MAC_Address0_Low** @`304h` (§76.17.91, p.4197) MAC Address 0 Low - [31:0] `ADDRLO`: This field contains the lower 32 bits of the first 6-byte MAC address. The MAC uses this field for filtering the received packets and inserting the MAC address in the Transmit Flow Control (Pause) Packets.
#### MAC_Address1_High - MAC Address 1 High  <sub>(§76.17.92, PDF p.4198)</sub>
- Offset: `308h` | Width: 32 | Access: RW | Reset: `0000_FFFFh`

The MAC Address1 High register holds the upper 16 bits of the second 6-byte MAC address of the station. If the MAC address registers are configured to be double-synchronized to the (G)MII clock domains, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the MAC Address1 Low Register are written. For proper synchronization updates, the consecutive writes to this Address Low Register should be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. When this bit is set, the address filter module uses the second MAC address for perfect filtering. When this bit is reset, the address filter module ignores the address for filtering.
  - `0b` Address is ignored
  - `1b` Address is enabled
- **[30] SA** - Source Address. When this bit is set, the MAC Address1[47:0] is used to compare with the SA fields of the received packet. When this bit is reset, the MAC Address1[47:0] is used to compare with the DA fields of the received packet.
  - `0b` Compare with Destination Address
  - `1b` Compare with Source Address
- **[29:24] MBC** - Mask Byte Control. These bits are mask control bits for comparing each of the MAC Address bytes. When set high, the MAC does not compare the corresponding byte of received DA or SA with the contents of MAC Address1 registers. Each bit controls the masking of the bytes as follows: - Bit 29: MAC_Address 1 High[15:8] - Bit 28: MAC_Address 1 High[7:0] - Bit 27: MAC_Address 1 Low[31:24] - .. - Bit 24: MAC_Address 1 Low[7:0] You can filter a group of addresses (known as group address filtering) by masking one or more bytes of the address.
- **[18:16] DCS** - DMA Channel Select. If the PDC bit of MAC_Ext_Configuration register is not set: This field contains the binary representation of the DMA Channel number to which an Rx packet whose DA matches the MAC Address(#i) content is routed. If the PDC bit of MAC_Ext_Configuration register is set: This field contains the one-hot representation of one or more DMA Channel numbers to which an Rx packet whose DA matches the MAC Address(#i) content is routed.
- **[15:0] ADDRHI** - MAC Address1 [47:32]. This field contains the upper 16 bits[47:32] of the second 6-byte MAC address.

- **MAC_Address1_Low** @`30Ch` (§76.17.93, p.4199) MAC Address 1 Low - [31:0] `ADDRLO`: This field contains the lower 32 bits of second 6-byte MAC address. The content of this field is undefined until loaded by the application after the initialization process.
#### MAC_Address2_High - MAC Address 2 High  <sub>(§76.17.94, PDF p.4200)</sub>
- Offset: `310h` | Width: 32 | Access: RW | Reset: `0000_FFFFh`

The MAC Address1 High register holds the upper 16 bits of the second 6-byte MAC address of the station. If the MAC address registers are configured to be double-synchronized to the (G)MII clock domains, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the MAC Address1 Low Register are written. For proper synchronization updates, the consecutive writes to this Address Low Register should be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. When this bit is set, the address filter module uses the second MAC address for perfect filtering. When this bit is reset, the address filter module ignores the address for filtering.
  - `0b` Address is ignored
  - `1b` Address is enabled
- **[30] SA** - Source Address. When this bit is set, the MAC Address1[47:0] is used to compare with the SA fields of the received packet. When this bit is reset, the MAC Address1[47:0] is used to compare with the DA fields of the received packet.
  - `0b` Compare with Destination Address
  - `1b` Compare with Source Address
- **[29:24] MBC** - Mask Byte Control. These bits are mask control bits for comparing each of the MAC Address bytes. When set high, the MAC does not compare the corresponding byte of received DA or SA with the contents of MAC Address1 registers. Each bit controls the masking of the bytes as follows: - Bit 29: MAC_Address 1 High[15:8] - Bit 28: MAC_Address 1 High[7:0] - Bit 27: MAC_Address 1 Low[31:24] - .. - Bit 24: MAC_Address 1 Low[7:0] You can filter a group of addresses (known as group address filtering) by masking one or more bytes of the address.
- **[18:16] DCS** - DMA Channel Select. If the PDC bit of MAC_Ext_Configuration register is not set: This field contains the binary representation of the DMA Channel number to which an Rx packet whose DA matches the MAC Address(#i) content is routed. If the PDC bit of MAC_Ext_Configuration register is set: This field contains the one-hot representation of one or more DMA Channel numbers to which an Rx packet whose DA matches the MAC Address(#i) content is routed.
- **[15:0] ADDRHI** - MAC Address1 [47:32]. This field contains the upper 16 bits[47:32] of the second 6-byte MAC address.

- **MAC_Address2_Low** @`314h` (§76.17.95, p.4201) MAC Address 2 Low - [31:0] `ADDRLO`: This field contains the lower 32 bits of second 6-byte MAC address. The content of this field is undefined until loaded by the application after the initialization process.
#### MMC_Control - MMC Control  <sub>(§76.17.96, PDF p.4202)</sub>
- Offset: `700h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register establishes the operating mode of MMC.

- **[8] UCDBC** - Update MMC Counters for Dropped Broadcast Packets. Note: The CNTRST bit has a higher priority than the CNTPRST bit. Therefore, when the software tries to set both bits in the same write cycle, all counters are cleared and the CNTPRST bit is not set. When set, the MAC updates all related MMC Counters for Broadcast packets that are dropped because of the setting of the DBF bit of MAC_Packet_Filter register. When reset, the MMC Counters are not updated for dropped Broadcast packets.
  - `0b` Update MMC Counters for Dropped Broadcast Packets is disabled
  - `1b` Update MMC Counters for Dropped Broadcast Packets is enabled
- **[5] CNTPRSTLVL** - Full-Half Preset. When this bit is low and the CNTPRST bit is set, all MMC counters get preset to almost-half value. All octet counters get preset to 0x7FFF_F800 (Half 2KBytes) and all packet-counters gets preset to 0x7FFF_FFF0 (Half 16). When this bit is high and the CNTPRST bit is set, all MMC counters get preset to almost-full value. All octet counters get preset to 0xFFFF_F800 (Full 2KBytes) and all packet-counters gets preset to 0xFFFF_FFF0 (Full 16). For 16-bit counters, the almost-half preset values are 0x7800 and 0x7FF0 for the respective octet and packet counters. Similarly, the almost-full preset values for the 16-bit counters are 0xF800 and 0xFFF0.
  - `0b` Full-Half Preset is disabled
  - `1b` Full-Half Preset is enabled
- **[4] CNTPRST** - Counters Preset. When this bit is set, all counters are initialized or preset to almost full or almost half according to the CNTPRSTLVL bit. This bit is cleared automatically after 1 clock cycle. This bit, along with the CNTPRSTLVL bit, is useful for debugging and testing the assertion of interrupts because of MMC counter becoming half-full or full. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` Counters Preset is disabled
  - `1b` Counters Preset is enabled
- **[3] CNTFREEZ** - MMC Counter Freeze. When this bit is set, it freezes all MMC counters to their current value. Until this bit is reset to 0, no MMC counter is updated because of any transmitted or received packet. If any MMC counter is read with the Reset on Read bit set, then that counter is also cleared in this mode.
  - `0b` MMC Counter Freeze is disabled
  - `1b` MMC Counter Freeze is enabled
- **[2] RSTONRD** - Reset on Read. When this bit is set, the MMC counters are reset to zero after Read (self-clearing after reset). The counters are cleared when the least significant byte lane (Bits[7:0]) is read.
  - `0b` Reset on Read is disabled
  - `1b` Reset on Read is enabled
- **[1] CNTSTOPRO** - Counter Stop Rollover. When this bit is set, the counter does not roll over to zero after reaching the maximum value.
  - `0b` Counter Stop Rollover is disabled
  - `1b` Counter Stop Rollover is enabled
- **[0] CNTRST** - Counters Reset. When this bit is set, all counters are reset. This bit is cleared automatically after 1 clock cycle. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` Counters are not reset
  - `1b` All counters are reset

#### MMC_Rx_Interrupt - MMC Receive Interrupt  <sub>(§76.17.97, PDF p.4204)</sub>
- Offset: `704h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register maintains the interrupts generated from all Receive statistics counters. The MMC Receive Interrupt register maintains the interrupts that are generated when the following occur: - Receive statistic counters reach half of their maximum values (0x8000_0000 for 32 bit counter and 0x8000 for 16 bit counter). - Receive statistic counters cross their maximum values (0xFFFF_FFFF for 32 bit counter and 0xFFFF for 16 bit counter). When the Counter Stop Rollover is set, interrupts are set but the counter remains at all-ones. The MMC Receive Interrupt register is a 32 bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (Bits[7:0]) of the respective counter must be read to clear the interrupt bit. Note: R_SS_RC means that this register bit is set internally, and it is cleared when the Counter register is read.

- **[25] RXCTRLPIS** - MMC Receive Control Packet Counter Interrupt Status. This bit is set when the rxctrlpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Control Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Control Packet Counter Interrupt Status detected
- **[24] ?RXRCVERRPISAccess** - MMC Receive Error Packet Counter Interrupt Status. This bit is set when the rxrcverror counter reaches half of the maximum value or the maximum value. restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Error Packet Counter Interrupt Status detected
- **[23] RXWDOGPIS** - MMC Receive Watchdog Error Packet Counter Interrupt Status. This bit is set when the rxwatchdog error counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Watchdog Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Watchdog Error Packet Counter Interrupt Status detected
- **[22] RXVLANGBPIS** - MMC Receive VLAN Good Bad Packet Counter Interrupt Status. This bit is set when the rxvlanpackets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive VLAN Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive VLAN Good Bad Packet Counter Interrupt Status detected
- **[21] RXFOVPIS** - MMC Receive FIFO Overflow Packet Counter Interrupt Status. This bit is set when the rxfifooverflow counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive FIFO Overflow Packet Counter Interrupt Status not detected
  - `1b` MMC Receive FIFO Overflow Packet Counter Interrupt Status detected
- **[20] RXPAUSPIS** - MMC Receive Pause Packet Counter Interrupt Status. This bit is set when the rxpausepackets counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Pause Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Pause Packet Counter Interrupt Status detected
- **[19] RXORANGEPIS** - MMC Receive Out Of Range Error Packet Counter Interrupt Status.. This bit is set when the rxoutofrangetype counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Out Of Range Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Out Of Range Error Packet Counter Interrupt Status detected
- **[18] RXLENERPIS** - MMC Receive Length Error Packet Counter Interrupt Status. This bit is set when the rxlengtherror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Length Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Length Error Packet Counter Interrupt Status detected
- **[17] RXUCGPIS** - MMC Receive Unicast Good Packet Counter Interrupt Status. This bit is set when the rxunicastpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Unicast Good Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Unicast Good Packet Counter Interrupt Status detected
- **[16] ?RX1024TMAXOCTGBPIS** - MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx1024tomaxoctets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status detected
- **[15] RX512T1023OCTGBPIS** - MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx512to1023octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Status detected
- **[14] RX256T511OCTGBPIS** - MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx256to511octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Status detected
- **[13] RX128T255OCTGBPIS** - MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx128to255octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Status detected
- **[12] RX65T127OCTGBPIS** - MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx65to127octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Status detected
- **[11] RX64OCTGBPIS** - MMC Receive 64 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the rx64octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive 64 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive 64 Octet Good Bad Packet Counter Interrupt Status detected
- **[10] RXOSIZEGPIS** - MMC Receive Oversize Good Packet Counter Interrupt Status. This bit is set when the rxoversize_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Oversize Good Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Oversize Good Packet Counter Interrupt Status detected
- **[9] RXUSIZEGPIS** - MMC Receive Undersize Good Packet Counter Interrupt Status. This bit is set when the rxundersize_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Undersize Good Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Undersize Good Packet Counter Interrupt Status detected
- **[8] RXJABERPIS** - MMC Receive Jabber Error Packet Counter Interrupt Status. This bit is set when the rxjabbererror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Jabber Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Jabber Error Packet Counter Interrupt Status detected
- **[7] RXRUNTPIS** - MMC Receive Runt Packet Counter Interrupt Status. This bit is set when the rxrunterror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Runt Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Runt Packet Counter Interrupt Status detected
- **[6] RXALGNERPIS** - MMC Receive Alignment Error Packet Counter Interrupt Status. This bit is set when the rxalignmenterror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Alignment Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Alignment Error Packet Counter Interrupt Status detected
- **[5] RXCRCERPIS** - MMC Receive CRC Error Packet Counter Interrupt Status. This bit is set when the rxcrcerror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive CRC Error Packet Counter Interrupt Status not detected
  - `1b` MMC Receive CRC Error Packet Counter Interrupt Status detected
- **[4] RXMCGPIS** - MMC Receive Multicast Good Packet Counter Interrupt Status. This bit is set when the rxmulticastpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Multicast Good Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Multicast Good Packet Counter Interrupt Status detected
- **[3] RXBCGPIS** - MMC Receive Broadcast Good Packet Counter Interrupt Status. This bit is set when the rxbroadcastpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Broadcast Good Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Broadcast Good Packet Counter Interrupt Status detected
- **[2] RXGOCTIS** - MMC Receive Good Octet Counter Interrupt Status. This bit is set when the rxoctetcount_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Good Octet Counter Interrupt Status not detected
  - `1b` MMC Receive Good Octet Counter Interrupt Status detected
- **[1] RXGBOCTIS** - MMC Receive Good Bad Octet Counter Interrupt Status. This bit is set when the rxoctetcount_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Good Bad Octet Counter Interrupt Status not detected
  - `1b` MMC Receive Good Bad Octet Counter Interrupt Status detected
- **[0] RXGBPKTIS** - MMC Receive Good Bad Packet Counter Interrupt Status. This bit is set when the rxpacketcount_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Receive Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Receive Good Bad Packet Counter Interrupt Status detected

#### MMC_Tx_Interrupt - MMC Transmit Interrupt  <sub>(§76.17.98, PDF p.4209)</sub>
- Offset: `708h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register maintains the interrupts generated from all Transmit statistics counters. The MMC Transmit Interrupt register maintains the interrupts generated when transmit statistic counters reach half their maximum values (0x8000_0000 for 32 bit counter and 0x8000 for 16 bit counter), and when they cross their maximum values (0xFFFF_FFFF for 32-bit counter and 0xFFFF for 16-bit counter). When Counter Stop Rollover is set, the interrupts are set but the counter remains at all-ones. The MMC Transmit Interrupt register is a 32 bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (Bits[7:0]) of the respective counter must be read to clear the interrupt bit.

- **[25] TXOSIZEGPIS** - MMC Transmit Oversize Good Packet Counter Interrupt Status. This bit is set when the txoversize_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Oversize Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Oversize Good Packet Counter Interrupt Status detected
- **[24] TXVLANGPIS** - MMC Transmit VLAN Good Packet Counter Interrupt Status. This bit is set when the txvlanpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit VLAN Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit VLAN Good Packet Counter Interrupt Status detected
- **[23] TXPAUSPIS** - MMC Transmit Pause Packet Counter Interrupt Status. This bit is set when the txpausepacketserror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Pause Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Pause Packet Counter Interrupt Status detected
- **[22] TXEXDEFPIS** - MMC Transmit Excessive Deferral Packet Counter Interrupt Status. This bit is set when the txexcessdef counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Excessive Deferral Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Excessive Deferral Packet Counter Interrupt Status detected
- **[21] TXGPKTIS** - MMC Transmit Good Packet Counter Interrupt Status. This bit is set when the txpacketcount_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Good Packet Counter Interrupt Status detected
- **[20] TXGOCTIS** - MMC Transmit Good Octet Counter Interrupt Status. This bit is set when the txoctetcount_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Good Octet Counter Interrupt Status not detected
  - `1b` MMC Transmit Good Octet Counter Interrupt Status detected
- **[19] TXCARERPIS** - MMC Transmit Carrier Error Packet Counter Interrupt Status. This bit is set when the txcarriererror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Carrier Error Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Carrier Error Packet Counter Interrupt Status detected
- **[18] TXEXCOLPIS** - MMC Transmit Excessive Collision Packet Counter Interrupt Status. This bit is set when the txexesscol counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Excessive Collision Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Excessive Collision Packet Counter Interrupt Status detected
- **[17] TXLATCOLPIS** - MMC Transmit Late Collision Packet Counter Interrupt Status. This bit is set when the txlatecol counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Late Collision Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Late Collision Packet Counter Interrupt Status detected
- **[16] TXDEFPIS** - MMC Transmit Deferred Packet Counter Interrupt Status. This bit is set when the txdeferred counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Deferred Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Deferred Packet Counter Interrupt Status detected
- **[15] TXMCOLGPIS** - MMC Transmit Multiple Collision Good Packet Counter Interrupt Status. This bit is set when the txmulticol_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Multiple Collision Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Multiple Collision Good Packet Counter Interrupt Status detected
- **[14] TXSCOLGPIS** - MMC Transmit Single Collision Good Packet Counter Interrupt Status. This bit is set when the txsinglecol_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Single Collision Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Single Collision Good Packet Counter Interrupt Status detected
- **[13] ?TXUFLOWERPIS** - MMC Transmit Underflow Error Packet Counter Interrupt Status. This bit is set when the txunderflowerror counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Underflow Error Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Underflow Error Packet Counter Interrupt Status detected
- **[12] TXBCGBPIS** - MMC Transmit Broadcast Good Bad Packet Counter Interrupt Status. This bit is set when the txbroadcastpackets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Broadcast Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Broadcast Good Bad Packet Counter Interrupt Status detected
- **[11] TXMCGBPIS** - MMC Transmit Multicast Good Bad Packet Counter Interrupt Status. The bit is set when the txmulticastpackets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Multicast Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Multicast Good Bad Packet Counter Interrupt Status detected
- **[10] TXUCGBPIS** - MMC Transmit Unicast Good Bad Packet Counter Interrupt Status. This bit is set when the txunicastpackets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Unicast Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Unicast Good Bad Packet Counter Interrupt Status detected
- **[9] TX1024TMAXOCTGBPIS** - MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx1024tomaxoctets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Status detected
- **[8] TX512T1023OCTGBPIS** - MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx512to1023octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Status detected
- **[7] TX256T511OCTGBPIS** - MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx256to511octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Status detected
- **[6] TX128T255OCTGBPIS** - MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx128to255octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Status detected
- **[5] TX65T127OCTGBPIS** - MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx65to127octets_gb counter reaches half the maximum value, and also when it reaches the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Status detected
- **[4] TX64OCTGBPIS** - MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Status. This bit is set when the tx64octets_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Status detected
- **[3] TXMCGPIS** - MMC Transmit Multicast Good Packet Counter Interrupt Status. This bit is set when the txmulticastpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Multicast Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Multicast Good Packet Counter Interrupt Status detected
- **[2] TXBCGPIS** - MMC Transmit Broadcast Good Packet Counter Interrupt Status. This bit is set when the txbroadcastpackets_g counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Broadcast Good Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Broadcast Good Packet Counter Interrupt Status detected
- **[1] TXGBPKTIS** - MMC Transmit Good Bad Packet Counter Interrupt Status. This bit is set when the txpacketcount_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Good Bad Packet Counter Interrupt Status not detected
  - `1b` MMC Transmit Good Bad Packet Counter Interrupt Status detected
- **[0] TXGBOCTIS** - MMC Transmit Good Bad Octet Counter Interrupt Status. This bit is set when the txoctetcount_gb counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` MMC Transmit Good Bad Octet Counter Interrupt Status not detected
  - `1b` MMC Transmit Good Bad Octet Counter Interrupt Status detected

#### MMC_Rx_Interrupt_Mask - MMC Receive Interrupt Mask  <sub>(§76.17.99, PDF p.4214)</sub>
- Offset: `70Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register maintains the masks for interrupts generated from all Receive statistics counters. The MMC Receive Interrupt Mask register maintains the masks for the interrupts generated when receive statistic counters reach half of their maximum value or the maximum values. This register is 32 bit wide.

- **[25] RXCTRLPIM** - MMC Receive Control Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxctrlpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Control Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Control Packet Counter Interrupt Mask is enabled
- **[24] RXRCVERRPIM** - MMC Receive Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxrcverror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Error Packet Counter Interrupt Mask is enabled
- **[23] RXWDOGPIM** - MMC Receive Watchdog Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxwatchdog counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Watchdog Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Watchdog Error Packet Counter Interrupt Mask is enabled
- **[22] ?RXVLANGBPIMvalue** - MMC Receive VLAN Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxvlanpackets_gb counter reaches half of the maximum or the maximum value.
  - `0b` MMC Receive VLAN Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive VLAN Good Bad Packet Counter Interrupt Mask is enabled
- **[21] RXFOVPIM** - MMC Receive FIFO Overflow Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxfifooverflow counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive FIFO Overflow Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive FIFO Overflow Packet Counter Interrupt Mask is enabled
- **[20] RXPAUSPIM** - MMC Receive Pause Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxpausepackets counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Pause Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Pause Packet Counter Interrupt Mask is enabled
- **[19] RXORANGEPIM** - MMC Receive Out Of Range Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxoutofrangetype counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Out Of Range Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Out Of Range Error Packet Counter Interrupt Mask is enabled
- **[18] RXLENERPIM** - MMC Receive Length Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxlengtherror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Length Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Length Error Packet Counter Interrupt Mask is enabled
- **[17] RXUCGPIM** - MMC Receive Unicast Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxunicastpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Unicast Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Unicast Good Packet Counter Interrupt Mask is enabled
- **[16] ?RX1024TMAXOCTGBPIM** - MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask.. Setting this bit masks the interrupt when the rx1024tomaxoctets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[15] RX512T1023OCTGBPIM** - MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rx512to1023octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[14] RX256T511OCTGBPIM** - MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rx256to511octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 256 to 511 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[13] RX128T255OCTGBPIM** - MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rx128to255octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 128 to 255 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[12] RX65T127OCTGBPIM** - MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rx65to127octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 65 to 127 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[11] RX64OCTGBPIM** - MMC Receive 64 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rx64octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive 64 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive 64 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[10] RXOSIZEGPIM** - MMC Receive Oversize Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxoversize_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Oversize Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Oversize Good Packet Counter Interrupt Mask is enabled
- **[9] RXUSIZEGPIM** - MMC Receive Undersize Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxundersize_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Undersize Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Undersize Good Packet Counter Interrupt Mask is enabled
- **[8] RXJABERPIM** - MMC Receive Jabber Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxjabbererror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Jabber Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Jabber Error Packet Counter Interrupt Mask is enabled
- **[7] RXRUNTPIM** - MMC Receive Runt Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxrunterror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Runt Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Runt Packet Counter Interrupt Mask is enabled
- **[6] RXALGNERPIM** - MMC Receive Alignment Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxalignmenterror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Alignment Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Alignment Error Packet Counter Interrupt Mask is enabled
- **[5] RXCRCERPIM** - MMC Receive CRC Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxcrcerror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive CRC Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive CRC Error Packet Counter Interrupt Mask is enabled
- **[4] RXMCGPIM** - MMC Receive Multicast Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxmulticastpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Multicast Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Multicast Good Packet Counter Interrupt Mask is enabled
- **[3] RXBCGPIM** - MMC Receive Broadcast Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxbroadcastpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Broadcast Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Broadcast Good Packet Counter Interrupt Mask is enabled
- **[2] RXGOCTIM** - MMC Receive Good Octet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxoctetcount_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Good Octet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Good Octet Counter Interrupt Mask is enabled
- **[1] RXGBOCTIM** - MMC Receive Good Bad Octet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxoctetcount_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Good Bad Octet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Good Bad Octet Counter Interrupt Mask is enabled
- **[0] RXGBPKTIM** - MMC Receive Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the rxpacketcount_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Receive Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Receive Good Bad Packet Counter Interrupt Mask is enabled

#### MMC_Tx_Interrupt_Mask - MMC Transmit Interrupt Mask  <sub>(§76.17.100, PDF p.4219)</sub>
- Offset: `710h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register maintains the masks for interrupts generated from all Transmit statistics counters. The MMC Transmit Interrupt Mask register maintains the masks for the interrupts generated when the transmit statistic counters reach half of their maximum value or the maximum values. This register is 32 bit wide.

- **[25] TXOSIZEGPIM** - MMC Transmit Oversize Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txoversize_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Oversize Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Oversize Good Packet Counter Interrupt Mask is enabled
- **[24] TXVLANGPIM** - MMC Transmit VLAN Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txvlanpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit VLAN Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit VLAN Good Packet Counter Interrupt Mask is enabled
- **[23] TXPAUSPIM** - MMC Transmit Pause Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txpausepackets counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Pause Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Pause Packet Counter Interrupt Mask is enabled
- **[22] TXEXDEFPIM** - MMC Transmit Excessive Deferral Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txexcessdef counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Excessive Deferral Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Excessive Deferral Packet Counter Interrupt Mask is enabled
- **[21] TXGPKTIM** - MMC Transmit Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txpacketcount_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Good Packet Counter Interrupt Mask is enabled
- **[20] TXGOCTIM** - MMC Transmit Good Octet Counter Interrupt Mask. Setting this bit masks the interrupt when the txoctetcount_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Good Octet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Good Octet Counter Interrupt Mask is enabled
- **[19] TXCARERPIM** - MMC Transmit Carrier Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txcarriererror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Carrier Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Carrier Error Packet Counter Interrupt Mask is enabled
- **[18] TXEXCOLPIM** - MMC Transmit Excessive Collision Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txexcesscol counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Excessive Collision Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Excessive Collision Packet Counter Interrupt Mask is enabled
- **[17] TXLATCOLPIM** - MMC Transmit Late Collision Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txlatecol counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Late Collision Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Late Collision Packet Counter Interrupt Mask is enabled
- **[16] TXDEFPIM** - MMC Transmit Deferred Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txdeferred counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Deferred Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Deferred Packet Counter Interrupt Mask is enabled
- **[15] TXMCOLGPIM** - MMC Transmit Multiple Collision Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txmulticol_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Multiple Collision Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Multiple Collision Good Packet Counter Interrupt Mask is enabled
- **[14] TXSCOLGPIM** - MMC Transmit Single Collision Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txsinglecol_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Single Collision Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Single Collision Good Packet Counter Interrupt Mask is enabled
- **[13] ?TXUFLOWERPIM** - MMC Transmit Underflow Error Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txunderflowerror counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Underflow Error Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Underflow Error Packet Counter Interrupt Mask is enabled
- **[12] TXBCGBPIM** - MMC Transmit Broadcast Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txbroadcastpackets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Broadcast Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Broadcast Good Bad Packet Counter Interrupt Mask is enabled
- **[11] TXMCGBPIM** - MMC Transmit Multicast Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txmulticastpackets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Multicast Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Multicast Good Bad Packet Counter Interrupt Mask is enabled
- **[10] TXUCGBPIM** - MMC Transmit Unicast Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txunicastpackets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Unicast Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Unicast Good Bad Packet Counter Interrupt Mask is enabled
- **[9] TX1024TMAXOCTGBPIM** - MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx1024tomaxoctets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 1024 to Maximum Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[8] TX512T1023OCTGBPIM** - MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx512to1023octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 512 to 1023 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[7] TX256T511OCTGBPIM** - MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx256to511octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 256 to 511 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[6] TX128T255OCTGBPIM** - MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx128to255octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 128 to 255 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[5] TX65T127OCTGBPIM** - MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx65to127octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 65 to 127 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[4] TX64OCTGBPIM** - MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the tx64octets_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit 64 Octet Good Bad Packet Counter Interrupt Mask is enabled
- **[3] TXMCGPIM** - MMC Transmit Multicast Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txmulticastpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Multicast Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Multicast Good Packet Counter Interrupt Mask is enabled
- **[2] TXBCGPIM** - MMC Transmit Broadcast Good Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txbroadcastpackets_g counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Broadcast Good Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Broadcast Good Packet Counter Interrupt Mask is enabled
- **[1] TXGBPKTIM** - MMC Transmit Good Bad Packet Counter Interrupt Mask. Setting this bit masks the interrupt when the txpacketcount_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Good Bad Packet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Good Bad Packet Counter Interrupt Mask is enabled
- **[0] TXGBOCTIM** - MMC Transmit Good Bad Octet Counter Interrupt Mask. Setting this bit masks the interrupt when the txoctetcount_gb counter reaches half of the maximum value or the maximum value.
  - `0b` MMC Transmit Good Bad Octet Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Good Bad Octet Counter Interrupt Mask is enabled

- **Tx_Octet_Count_Good_Bad** @`714h` (§76.17.101, p.4224) Transmit Octet Count Good Bad - [31:0] `TXOCTGB`: This field indicates the number of bytes transmitted, exclusive of preamble and retried bytes, in good and bad packets.
- **Tx_Packet_Count_Good_Bad** @`718h` (§76.17.102, p.4225) Transmit Packet Count Good Bad - [31:0] `TXPKTGB`: This field indicates the number of good and bad packets transmitted, exclusive of retried packets.
- **Tx_Octet_Count_Good** @`764h` (§76.17.121, p.4239) Transmit Octet Count Good - [31:0] `TXOCTG`: This field indicates the number of bytes transmitted, exclusive of preamble, only in good packets.
- **Tx_Packet_Count_Good** @`768h` (§76.17.122, p.4239) Transmit Packet Count Good - [31:0] `TXPKTG`: This field indicates the number of good packets transmitted.
- **Tx_Excessive_Deferral_Error** @`76Ch` (§76.17.123, p.4240) Transmit Excessive Deferral Error - [31:0] `TXEXSDEF`: This field indicates the number of packets aborted because of excessive deferral error (deferred for more than two max-sized packet times).
- **Rx_Octet_Count_Good_Bad** @`784h` (§76.17.128, p.4244) Receive Octet Count Good Bad - [31:0] `RXOCTGB`: This field indicates the number of bytes received, exclusive of preamble, in good and bad packets.
- **Rx_Octet_Count_Good** @`788h` (§76.17.129, p.4244) Receive Octet Count Good - [31:0] `RXOCTG`: This field indicates the number of bytes received, exclusive of preamble, only in good packets.
- **MMC_Tx_Hold_Req_Cntr** @`8ACh` (§76.17.156, p.4265) Transmit Hold Request Counter - [31:0] `TXHRC`: This field indicates count of number of a hold request is given to MAC. Exists when any one of the RX/TX MMC counters are enabled during FPE with AV_EST Enabled configuration.
- **MMC_Rx_Packet_Assembly_Err_Cntr** @`8C8h` (§76.17.159, p.4269) MMC Receive Packet Assembly Error Counter - [31:0] `PAEC`: This field indicates the number of MAC frames with reassembly errors on the Receiver, due to mismatch in the Fragment Count value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
- **MMC_Rx_Packet_SMD_Err_Cntr** @`8CCh` (§76.17.160, p.4270) MMC Receive Packet SMD Error Counter - [31:0] `PSEC`: This field indicates the number of MAC frames rejected due to unknown SMD value and MAC frame fragments rejected due to arriving with an SMD-C when there was no preceding preempted frame. Exists when at least one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
- **MMC_Rx_Packet_Assembly_OK_Cntr** @`8D0h` (§76.17.161, p.4270) MMC Receive Packet Assembly OK Counter - [31:0] `PAOC`: This field indicates the number of MAC frames that were successfully reassembled and delivered to MAC. Exists when at least one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
#### MAC_Indir_Access_Ctrl - MAC Indirect Access Control  <sub>(§76.17.211, PDF p.4336)</sub>
- Offset: `A70h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register provides the Indirect Access control and status for MAC_<MSEl>_<AOFF> registers.

- **[19:16] MSEL** - Mode Select. This field is used in indirect access of MAC_<MSEL>_<AOFF>. This field must be set along with initiation of read/write to MAC_<MSEL>_<AOFF> and should not be changed until the OB is reset. Values: - 0000:Typ_RXQ_ (Type based RXQ mappping) - 0001-1111: Reserved for future use.
- **[15:8] AOFF** - Address Offset. This field is used in indirect access of MAC_<MSEL>_<AOFF>. This field must be set along with initiation of read/write to MAC_<MSEL>_<AOFF> and should not be changed until the OB is reset. Values: - 00000000: IndReg0(Indirect register 0) - 00000001: IndReg1(Indirect register 1) - ... - 00000111: IndReg7(Indirect register 7) - 00001000-11111111: Reserved for future use.
- **[5] AUTO** - Auto increment. - 1: AOFF is incremented by 1. Software should ensure not to cause a wrap condition. Byte wise read/ write is not supported when auto increment is enabled. - 0: AOFF is not incremented automatically. Software should program the correct Address Offset for each access.
- **[1] COM** - Command type. This bit indicates the register access type. - 1: Indicates a read operation. - 0: Indicates a write operation.
  - `0b` Write operation
  - `1b` Read operation
- **[0] OB** - Operation Busy.. This bit is set along with a read or write command for initiating the indirect access to MAC_<MSEL>_<AOFF> register. This bit is reset when the read or write command to MAC_<MSEL>_<AOFF> register is complete. The next indirect register access can be initiated only after this bit is reset. During a write operation, the bit is reset only after the data has been written into MAC_<MSEL>_<AOFF> register. During a read operation, the data should be read from MAC_Indir_Access_Data register only after this bit is reset.
NOTE: This field is not testable by an automated register test.

- **MAC_Indir_Access_Data** @`A74h` (§76.17.212, p.4337) MAC Indirect Access Data - [31:0] `MAC_Indir_Access_CtrlDATAThis`: register. field contains data to read/write for Indirect address access associated with MAC_Indir_Access_Ctrl register.
#### MAC_TMRQ_Regs0 - MAC TMR Queue Regs 0  <sub>(§76.17.213, PDF p.4338)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs1 - MAC TMR Queue Regs 1  <sub>(§76.17.214, PDF p.4339)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs2 - MAC TMR Queue Regs 2  <sub>(§76.17.215, PDF p.4340)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs3 - MAC TMR Queue Regs 3  <sub>(§76.17.216, PDF p.4341)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs4 - MAC TMR Queue Regs 4  <sub>(§76.17.217, PDF p.4342)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs5 - MAC TMR Queue Regs 5  <sub>(§76.17.218, PDF p.4343)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs6 - MAC TMR Queue Regs 6  <sub>(§76.17.219, PDF p.4344)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MAC_TMRQ_Regs7 - MAC TMR Queue Regs 7  <sub>(§76.17.220, PDF p.4345)</sub>
- Offset: `A74h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains the type, associated queue number and paket type (Pre emption/EXpress) related to Type based RXQ mapping.

- **[20] PFEX** - Preemption or Express Packet. This bit indicates if it is a preemption packet or express packet.
- **[18:16] TMRQ** - Type Match Rx Queue Number. Indicates the receive queue number to which the packet needs to be forwarded on detecting a type match.
- **[15:0] TYP** - Type field Value. Indicates the type value of packet that needs to be compared with received Ethernet packet. This field is valid when programmed to a value greater than or equal to 0x0600.

#### MTL_Operation_Mode - MTL Operation Mode  <sub>(§76.17.257, PDF p.4389)</sub>
- Offset: `C00h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Operation Mode register establishes the Transmit and Receive operating modes and commands.

- **[15] FRPE** - Flexible Rx parser Enable. - 1: Enables Programmable Rx Parser - 0: Disables Programmable Rx Parser When the Rx parser is disabled when parsing is in progress, the Rx parser is disabled only after the current packet parsing complete. When the Rx parser is enabled, the parser gets activated for the next packet.
  - `0b` Flexible Rx parser is disabled
  - `1b` Flexible Rx parser is enabled
- **[14] RXPED** - RxParser Software Error/Incomplete Parsing Packet Drop Enable. when this bit is set to 0, packets encountering software programming errors (NPE/NVE/frame offset overflow errors) or incomplete parsing are forwarded to application with the corresponding RxParser status. When this bit is set to 1, backward compatibility is maintained where all the specified packets are dropped (when RA is not set)
  - `0b` Flexible Rx parser, packet drop in case software error is disabled
  - `1b` Flexible Rx parser, packet drop in case software error is enabled
- **[9] CNTCLR** - Counters Reset. When this bit is set, all counters are reset. This bit is cleared automatically after 1 clock cycle. If this bit is set along with CNT_PRESET bit, CNT_PRESET has precedence. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Counters are not reset
  - `1b` All counters are reset
- **[8] CNTPRST** - Counters Preset. When this bit is set, - MTL_TxQ[0-7]_Underflow register is initialized/preset to 12'h7F0. - Missed Packet and Overflow Packet counters in MTL_RxQ[0-7]_Missed_Packet_Overflow_Cnt register is initialized/ preset to 12'h7F0. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Counters Preset is disabled
  - `1b` Counters Preset is enabled
- **[6:5] SCHALG** - Tx Scheduling Algorithm. This field indicates the algorithm for Tx scheduling:
  - `00b` WRR algorithm
  - `01b` WFQ algorithm when DCB feature is selected.Otherwise, Reserved
  - `10b` DWRR algorithm when DCB feature is selected.Otherwise, Reserved
  - `11b` Strict priority algorithm
- **[2] RAA** - Receive Arbitration Algorithm. This field is used to select the arbitration algorithm for the Rx side. - 0: Strict priority (SP). Queue 0 has the lowest priority and the last queue has the highest priority. - 1: Weighted Strict Priority (WSP)
  - `0b` Strict priority (SP)
  - `1b` Weighted Strict Priority (WSP)
- **[1] DTXSTS** - Drop Transmit Status. - 1: Tx packet status received from the MAC is dropped in the MTL - 0: Tx packet status received from the MAC is forwarded to the application
  - `0b` Drop Transmit Status is disabled
  - `1b` Drop Transmit Status is enabled

#### MTL_DBG_CTL - MTL Debus Control  <sub>(§76.17.258, PDF p.4391)</sub>
- Offset: `C08h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The FIFO Debug Access Control and Status register controls the operation mode of FIFO debug access.

- **[18] EIEC** - ECC Inject Error Control for Tx, Rx, TSO and DCACHE memories. When EIEE or EIAEE bit of this register is set, following are the errors inserted based on the value encoded in this field.
  - `0b` Insert 1 bit error
  - `1b` insert 2 bit errors
- **[17] EIAEE** - ECC Inject Address Error for Tx, Rx, TSO and DCACHE memories. - 1: Enables the ECC address error injection feature - 0: Disables the ECC address error injection feature
  - `0b` Disables the ECC address error injection
  - `1b` Enables the ECC address error injection
- **[16] EIEE** - ECC Inject Error Enable for Tx, Rx, TSO and DCACHE memories. - 1: Enables the ECC error injection feature - 0: Disables the ECC error injection feature
  - `0b` ECC Inject Error for Tx, Rx, TSO and DCACHE memories is disabled
  - `1b` ECC Inject Error for Tx, Rx, TSO and DCACHE memories is enabled
- **[15] STSIE** - Transmit Status Available Interrupt Status Enable. When this bit is set, an interrupt is generated when Transmit status is available in slave mode.
  - `0b` Transmit Packet Available Interrupt Status is disabled
  - `1b` Transmit Packet Available Interrupt Status is enabled
- **[14] PKTIE** - Receive Packet Available Interrupt Status Enable. When this bit is set, an interrupt is generated when EOP of received packet is written to the Rx FIFO.
  - `0b` Receive Packet Available Interrupt Status is disabled
  - `1b` Receive Packet Available Interrupt Status is enabled
- **[13:12] FIFOSEL** - FIFO Selected for Access. This field indicates the FIFO selected for debug access.
  - `00b` Tx FIFO
  - `01b` Tx Status FIFO (only read access when SLVMOD is set)/ DC Memory FIFO read-write access when DBGMOD is set
  - `10b` TSO FIFO (cannot be accessed when SLVMOD is set)
  - `11b` Rx FIFO
- **[11] FIFOWREN** - FIFO Write Enable. When this bit is set, it enables the Write operation on selected FIFO when FIFO Debug Access is enabled. This bit must not be written to 1 when FIFO Debug Access is not enabled, that is FDBGEN bit is 0. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` FIFO Write is disabled
  - `1b` FIFO Write is enabled
- **[10] FIFORDEN** - FIFO Read Enable. When this bit is set, it enables the Read operation on selected FIFO when FIFO Debug Access is enabled. This bit must not be written to 1 when FIFO Debug Access is not enabled, that is FDBGEN bit is 0. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` FIFO Read is disabled
  - `1b` FIFO Read is enabled
- **[9] RSTSEL** - Reset Pointers of Selected FIFO. When this bit is set, the pointers of the currently-selected FIFO are reset when FIFO Debug Access is enabled. This bit must not be written to 1 when FIFO Debug Access is not enabled, that is FDBGEN bit is 0. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` Reset Pointers of Selected FIFO is disabled
  - `1b` Reset Pointers of Selected FIFO is enabled
- **[8] RSTALL** - Reset All Pointers. When this bit is set, the pointers of all FIFOs are reset when FIFO Debug Access is enabled. This bit must not be written to 1 when FIFO Debug Access is not enabled, that is FDBGEN bit is 0. Access restriction applies. Self-cleared. Setting 0 clears. Setting 1 sets.
NOTE: This field is not testable by an automated register test.
  - `0b` Reset All Pointers is disabled
  - `1b` Reset All Pointers is enabled
- **[6:5] PKTSTATE** - Encoded Packet State. This field is used to write the control information to the Tx FIFO or Rx FIFO. - Tx FIFO: -- 00: Packet Data -- 01: Control Word -- 10: SOP Data -- 11: EOP Data - Rx FIFO: -- 00: Packet Data -- 01: Normal Status -- 10: Last Status -- 11: EOP
  - `00b` Packet Data
  - `01b` Control Word/Normal Status
  - `10b` SOP Data/Last Status
  - `11b` EOP Data/EOP
- **[3:2] BYTEEN** - Byte Enables. This field indicates the number of data bytes valid in the data register during Write operation. This is valid only when PKTSTATE is 2'b10 (EOP) and Tx FIFO or Rx FIFO is selected.
  - `00b` Byte 0 valid
  - `01b` Byte 0 and Byte 1 are valid
  - `10b` Byte 0, Byte 1, and Byte 2 are valid
  - `11b` All four bytes are valid
- **[1] DBGMOD** - Debug Mode Access to FIFO. - 1: Indicates that the current access to the FIFO is read, write, and debug access. In this mode, the following access types are allowed: -- Read and Write access to Tx FIFO, TSO FIFO, DCACHE FIFO and Rx FIFO -- Read access is allowed to Tx Status FIFO. - 0: Indicates that the current access to the FIFO is slave access bypassing the DMA. In this mode, the following access are allowed: -- Write access to the Tx FIFO -- Read access to the Rx FIFO and Tx Status FIFO
  - `0b` Debug Mode Access to FIFO is disabled
  - `1b` Debug Mode Access to FIFO is enabled
- **[0] FDBGEN** - FIFO Debug Access Enable. - 1: Indicates that the debug mode access to the FIFO is enabled. - 0: Indicates that the FIFO can be accessed only through a master interface.
  - `0b` FIFO Debug Access is disabled
  - `1b` FIFO Debug Access is enabled

#### MTL_DBG_STS - MTL Debus Status  <sub>(§76.17.259, PDF p.4395)</sub>
- Offset: `C0Ch` | Width: 32 | Access: RW | Reset: `0000_0018h`

The FIFO Debug Status register contains the status of FIFO debug access.

- **[31:15] LOCR** - Remaining Locations in the FIFO. - Slave Access Mode: This field indicates the space available in the selected FIFO. - Debug Access Mode: This field contains the Write or Read pointer value of the selected FIFO during Write or Read operation, respectively. - Reset: In single Tx Queue configurations, (DWC_EQOS_TXFIFO_SIZE/ (DWC_EQOS_DATAWIDTH/8)), Otherwise 0000H
- **[9] STSI** - Transmit Status Available Interrupt Status. When set, this bit indicates that the Slave mode Tx packet is transmitted, and the status is available in Tx Status FIFO. This bit is reset when 1 is written to this bit.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Status Available Interrupt Status not detected
  - `1b` Transmit Status Available Interrupt Status detected
- **[8] PKTI** - Receive Packet Available Interrupt Status. When set, this bit indicates that MAC layer has written the EOP of received packet to the Rx FIFO. This bit is reset when 1 is written to this bit.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Packet Available Interrupt Status not detected
  - `1b` Receive Packet Available Interrupt Status detected
- **[4:3] BYTEEN** - Byte Enables. This field indicates the number of data bytes valid in the data register during Read operation. This is valid only when PKTSTATE is 2'b10 (EOP) and Tx FIFO or Rx FIFO is selected.
  - `00b` Byte 0 valid
  - `01b` Byte 0 and Byte 1 are valid
  - `10b` Byte 0, Byte 1, and Byte 2 are valid
  - `11b` All four bytes are valid
- **[2:1] PKTSTATE** - Encoded Packet State. This field is used to get the control or status information of the selected FIFO. - Tx FIFO: -- 00: Packet Data -- 01: Control Word -- 10: SOP Data -- 11: EOP Data - Rx FIFO: -- 00: Packet Data -- 01: Normal Status -- 10: Last Status -- 11: EOP This field is applicable only for Tx FIFO and Rx FIFO during Read operation.
  - `00b` Packet Data
  - `01b` Control Word/Normal Status
  - `10b` SOP Data/Last Status
  - `11b` EOP Data/EOP
- **[0] FIFOBUSY** - FIFO Busy. When set, this bit indicates that a FIFO operation is in progress in the MAC and content of the following fields is not valid: - All other fields of this register - All fields of the MTL_FIFO_Debug_Data register
  - `0b` FIFO Busy not detected
  - `1b` FIFO Busy detected

- **MTL_FIFO_Debug_Data** @`C10h` (§76.17.260, p.4397) MTL FIFO Debug Data - [31:0] `FDBGDATA`: During debug or slave access write operation, this field contains the data to be written to the Tx FIFO, Rx FIFO, or TSO FIFO. During debug or slave access read operation, this field contains the data read from the Tx FIFO, Rx FIFO, TSO FIFO, or Tx Status FIFO. NOTE: This field is not testable by an automated register test.
#### MTL_Interrupt_Status - MTL Interrupt Status  <sub>(§76.17.261, PDF p.4398)</sub>
- Offset: `C20h` | Width: 32 | Access: R | Reset: `0000_0000h`

The software driver (application) reads this register during interrupt service routine or polling to determine the interrupt status of MTL queues and the MAC.

- **[23] MTLPIS** - MTL Rx Parser Interrupt Status. This bit indicates that there is an interrupt from Rx Parser Block. To reset this bit, the application must read the MTL_ Rxp_Interrupt_Status register to get the exact cause of the interrupt and clear its source.
  - `0b` MTL Rx Parser Interrupt status not detected
  - `1b` MTL Rx Parser Interrupt status detected
- **[18] ESTIS** - EST (TAS- 802.1Qbv) Interrupt Status. This bit indicates an interrupt event during the operation of 802.1Qbv. To reset this bit, the application must clear the error/event that has caused the Interrupt.
  - `0b` EST (TAS- 802.1Qbv) Interrupt status not detected
  - `1b` EST (TAS- 802.1Qbv) Interrupt status detected
- **[17] DBGIS** - Debug Interrupt status. This bit indicates an interrupt event during the slave access. To reset this bit, the application must read the FIFO Debug Access Status register to get the exact cause of the interrupt and clear its source.
  - `0b` Debug Interrupt status not detected
  - `1b` Debug Interrupt status detected
- **[2] Q2IS** - Queue 2 Interrupt status. This bit indicates that there is an interrupt from Queue 2. To reset this bit, the application must read the MTL_Q2_Interrupt_Control_Status register to get the exact cause of the interrupt and clear its source.
  - `0b` Queue 2 Interrupt status not detected
  - `1b` Queue 2 Interrupt status detected
- **[1] Q1IS** - Queue 1 Interrupt status. This bit indicates that there is an interrupt from Queue 1. To reset this bit, the application must read the MTL_Q1_Interrupt_Control_Status register to get the exact cause of the interrupt and clear its source.
  - `0b` Queue 1 Interrupt status not detected
  - `1b` Queue 1 Interrupt status detected
- **[0] Q0IS** - Queue 0 Interrupt status. This bit indicates that there is an interrupt from Queue 0. To reset this bit, the application must read Queue 0 Interrupt Control and Status register to get the exact cause of the interrupt and clear its source.
  - `0b` Queue 0 Interrupt status not detected
  - `1b` Queue 0 Interrupt status detected

#### MTL_RxQ_DMA_Map0 - MTL Receive Queue DMA Map 0  <sub>(§76.17.262, PDF p.4400)</sub>
- Offset: `C30h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Receive Queue and DMA Channel Mapping 0 register is reserved in EQOS-CORE and EQOS-MTL configurations.

- **[20] Q2DDMACH** - Queue 2 Enabled for DA-based DMA Channel Selection. When set, this bit indicates that the packets received in Queue 2 are routed to a particular DMA channel as decided in the MAC Receiver based on the DMA channel number programmed in the L3-L4 filter registers, or the Ethernet DA address. When reset, this bit indicates that the packets received in Queue 2 are routed to the DMA Channel programmed in the Q2MDMACH field (Bits[18:16]).
  - `0b` Queue 2 disabled for DA-based DMA Channel Selection
  - `1b` Queue 2 enabled for DA-based DMA Channel Selection
- **[17:16] Q2MDMACH** - Queue 2 Mapped to DMA Channel. This field controls the routing of the received packet in Queue 2 to the DMA channel: - 000: DMA Channel 0 - 001: DMA Channel 1 - 010: DMA Channel 2 - 011: DMA Channel 3 - 100: DMA Channel
  - `4` 101: DMA Channel 5 - 110: DMA Channel 6 - 111: DMA Channel 7 This field is valid when the Q2DDMACH field is reset.
- **[12] Q1DDMACH** - Queue 1 Enabled for DA-based DMA Channel Selection. When set, this bit indicates that the packets received in Queue 1 are routed to a particular DMA channel as decided in the MAC Receiver based on the DMA channel number programmed in the L3-L4 filter registers, or the Ethernet DA address. When reset, this bit indicates that the packets received in Queue 1 are routed to the DMA Channel programmed in the Q1MDMACH field (Bits[10:8]).
  - `0b` Queue 1 disabled for DA-based DMA Channel Selection
  - `1b` Queue 1 enabled for DA-based DMA Channel Selection
- **[9:8] Q1MDMACH** - Queue 1 Mapped to DMA Channel. This field controls the routing of the received packet in Queue 1 to the DMA channel: - 000: DMA Channel 0 - 001: DMA Channel 1 - 010: DMA Channel 2 - 011: DMA Channel 3 - 100: DMA Channel
  - `4` 101: DMA Channel 5 - 110: DMA Channel 6 - 111: DMA Channel 7 This field is valid when the
Q1DDMACH field is reset. The width of this field depends on the number of RX DMA channels and not all the values might be valid in some configurations. For example, if the number of RX DMA channels selected is 2, only 000 and 001 are valid, the other bits are reserved.
- **[4] Q0DDMACH** - Queue 0 Enabled for DA-based DMA Channel Selection. When set, this bit indicates that the packets received in Queue 0 are routed to a particular DMA channel as decided in the MAC Receiver based on the DMA channel number programmed in the L3-L4 filter registers, or the Ethernet DA address. When reset, this bit indicates that the packets received in Queue 0 are routed to the DMA Channel programmed in the Q0MDMACH field.
  - `0b` Queue 0 disabled for DA-based DMA Channel Selection
  - `1b` Queue 0 enabled for DA-based DMA Channel Selection
- **[1:0] Q0MDMACH** - Queue 0 Mapped to DMA Channel. This field controls the routing of the packet received in Queue 0 to the DMA channel: - 000: DMA Channel 0 - 001: DMA Channel 1 - 010: DMA Channel 2 - 011: DMA Channel 3 - 100: DMA Channel
  - `4` 101: DMA Channel 5 - 110: DMA Channel 6 - 111: DMA Channel 7 This field is valid when the Q0DDMACH field is reset. The width of this field depends on the number of RX DMA channels and not all the values might be valid in some configurations. For example, if the number of RX DMA channels selected is 2, only 000 and 001 are valid, the other bits are reserved.

#### MTL_TxQ0_Operation_Mode - MTL Tx Queue 0 Operation Mode  <sub>(§76.17.291, PDF p.4443)</sub>
- Offset: `D00h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ0_Operation_M D00h ; ode

The Queue 0 Transmit Operation Mode register establishes the Transmit queue operating modes and commands.

- **[21:16] TQS** - Transmit Queue Size. This field indicates the size of the allocated Transmit queues in blocks of 256 bytes. The TQS field is read-write only if the number of Tx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program TQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (TQS+1)*256 bytes. When the number of Tx Queues is one, the field is read-only and the configured TX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Tx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[6:4] TTC** - Transmit Threshold Control. These bits control the threshold level of the MTL Tx Queue. The transmission starts when the packet size within the MTL Tx Queue is larger than the threshold. In addition, full packets with length less than the threshold are also transmitted. These bits are used only when the TSF bit is reset.
  - `000b` 32
  - `001b` 64
  - `010b` 96
  - `011b` 128
  - `100b` 192
  - `101b` 256
  - `110b` 384
  - `111b` 512
- **[3:2] TXQEN** - Transmit Queue Enable. This field is used to enable/disable the transmit queue 0. - 2'b00: Not enabled - 2'b01: Reserved - 2'b10: Enabled - 2'b11: Reserved This field is Read Only in Single Queue configurations and Read Write in Multiple Queue configurations. Note: In multiple Tx queues configuration, all the queues are disabled by default. Enable the Tx queue by programming this field.
  - `00b` Not enabled
  - `01b` Enable in AV mode (Reserved in non-AV)
  - `10b` Enabled
  - `11b` Reserved
- **[1] TSF** - Transmit Store and Forward. When this bit is set, the transmission starts when a full packet resides in the MTL Tx queue. When this bit is set, the TTC values specified in Bits[6:4] of this register are ignored. This bit should be changed only when the transmission is stopped.
  - `0b` Transmit Store and Forward is disabled
  - `1b` Transmit Store and Forward is enabled
- **[0] FTQ** - Flush Transmit Queue. When this bit is set, the Tx queue controller logic is reset to its default values. Therefore, all the data in the Tx queue is lost or flushed. This bit is internally reset when the flushing operation is complete. Until this bit is reset, you should not write to the MTL_TxQ1_Operation_Mode register. The data which is already accepted by the MAC transmitter is not flushed. It is scheduled for transmission and results in underflow and runt packet transmission. Note: The flush operation is complete only when the Tx queue is empty and the application has accepted the pending Tx Status of all transmitted packets. To complete this flush operation, the PHY Tx clock (CLK_TX_I) should be active. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Flush Transmit Queue is disabled
  - `1b` Flush Transmit Queue is enabled

#### MTL_TxQ0_Underflow - MTL Tx Queue 0 Underflow  <sub>(§76.17.292, PDF p.4445)</sub>
- Offset: `D04h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 0 Underflow Counter register contains the counter for packets aborted because of Transmit queue underflow and packets missed because of Receive queue packet flush

- **[11] UFCNTOVF** - Overflow Bit for Underflow Packet Counter. This bit is set every time the Tx queue Underflow Packet Counter field overflows, that is, it has crossed the maximum count. In such a scenario, the overflow packet counter is reset to all-zeros and this bit indicates that the rollover happened. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow not detected for Underflow Packet Counter
  - `1b` Overflow detected for Underflow Packet Counter
- **[10:0] UFFRMCNT** - Underflow Packet Counter. This field indicates the number of packets aborted by the controller because of Tx Queue Underflow. This counter is incremented each time the MAC aborts outgoing packet because of underflow. The counter is cleared when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_TxQ0_Debug - MTL Tx Queue 0 Debug  <sub>(§76.17.293, PDF p.4446)</sub>
- Offset: `D08h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 0 Transmit Debug register gives the debug status of various blocks related to the Transmit queue.

- **[22:20] STXSTSF** - Number of Status Words in Tx Status FIFO of Queue. This field indicates the current number of status in the Tx Status FIFO of this queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of status words in Tx Status FIFO.
- **[18:16] PTXQ** - Number of Packets in the Transmit Queue. This field indicates the current number of packets in the Tx Queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of packets in the Transmit queue.
- **[5] TXSTSFSTS** - MTL Tx Status FIFO Full Status. When high, this bit indicates that the MTL Tx Status FIFO is full. Therefore, the MTL cannot accept any more packets for transmission.
  - `0b` MTL Tx Status FIFO Full status is not detected
  - `1b` MTL Tx Status FIFO Full status is detected
- **[4] TXQSTS** - MTL Tx Queue Not Empty Status. When this bit is high, it indicates that the MTL Tx Queue is not empty and some data is left for transmission.
  - `0b` MTL Tx Queue Not Empty status is not detected
  - `1b` MTL Tx Queue Not Empty status is detected
- **[3] TWCSTS** - MTL Tx Queue Write Controller Status. When high, this bit indicates that the MTL Tx Queue Write Controller is active, and it is transferring the data to the Tx Queue.
  - `0b` MTL Tx Queue Write Controller status is not detected
  - `1b` MTL Tx Queue Write Controller status is detected
- **[2:1] TRCSTS** - MTL Tx Queue Read Controller Status. This field indicates the state of the Tx Queue Read Controller:
  - `00b` Idle state
  - `01b` Read state (transferring data to the MAC transmitter)
  - `10b` Waiting for pending Tx Status from the MAC transmitter
  - `11b` Flushing the Tx queue because of the Packet Abort request from the MAC
- **[0] TXQPAUSED** - Transmit Queue in Pause. When this bit is high and the Rx flow control is enabled, it indicates that the Tx Queue is in the Pause condition (in the full-duplex only mode) because of the following: - Reception of the PFC packet for the priorities assigned to the Tx Queue when PFC is enabled - Reception of 802.3x Pause packet when PFC is disabled
  - `0b` Transmit Queue in Pause status is not detected
  - `1b` Transmit Queue in Pause status is detected

#### MTL_TxQ0_Quantum_Weight - MTL Tx Queue 0 Quantum Weight  <sub>(§76.17.295, PDF p.4449)</sub>
- Offset: `D18h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ0_Quantum_W D18h ; eight

The Queue 0 Quantum or Weights register contains the quantum value for Deficit Weighted Round Robin (DWRR), weights for the Weighted Round Robin (WRR), and Weighted Fair Queuing (WFQ) for Queue 0.

- **[20:0] ISCQW** - Quantum or Weights. When the DCB operation is enabled with DWRR algorithm for Queue 0 traffic, this field contains the quantum value in bytes to be added to credit during every queue scanning cycle. The maximum value is 0x1312D0 bytes. When DCB operation is enabled with WFQ algorithm for Queue 0 traffic, this field contains the weight for this queue. The maximum value is 0x3FFF where weight of 0 indicates 100%
bandwidth. Bits[20:14] must be written to zero. The higher the programmed weights lesser the bandwidth allocated for the particular Transmit Queue. This is because the weights are used to compute the packet finish time (weights * packet_size). Lesser the finish time, higher the probability of the packet getting scheduled first and using more bandwidth. When DCB operation or generic queuing operation is enabled with WRR algorithm for Queue 0 traffic, this field contains the weight for this queue. The maximum value is 0x64. Bits [20:7] must be written to zero.

#### MTL_Q0_Interrupt_Control_Status - MTL Queue 0 Interrupt Control Status  <sub>(§76.17.296, PDF p.4450)</sub>
- Offset: `D2Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_Q0_Interrupt_Contr D2Ch ; ol_Status

This register contains the interrupt enable and status bits for the queue 0 interrupts.

- **[24] RXOIE** - Receive Queue Overflow Interrupt Enable. When this bit is set, the Receive Queue Overflow interrupt is enabled. When this bit is reset, the Receive Queue Overflow interrupt is disabled.
  - `0b` Receive Queue Overflow Interrupt is disabled
  - `1b` Receive Queue Overflow Interrupt is enabled
- **[16] RXOVFIS** - Receive Queue Overflow Interrupt Status. This bit indicates that the Receive Queue had an overflow while receiving the packet. If a partial packet is transferred to the application, the overflow status is set in RDES3[21]. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Queue Overflow Interrupt Status not detected
  - `1b` Receive Queue Overflow Interrupt Status detected
- **[9] ABPSIE** - Average Bits Per Slot Interrupt Enable. When this bit is set, the MAC asserts the sbd_intr_o or mci_intr_o interrupt when the average bits per slot status is updated. When this bit is cleared, the interrupt is not asserted for such an event.
  - `0b` Average Bits Per Slot Interrupt is disabled
  - `1b` Average Bits Per Slot Interrupt is enabled
- **[8] TXUIE** - Transmit Queue Underflow Interrupt Enable. When this bit is set, the Transmit Queue Underflow interrupt is enabled. When this bit is reset, the Transmit Queue Underflow interrupt is disabled.
  - `0b` Transmit Queue Underflow Interrupt Status is disabled
  - `1b` Transmit Queue Underflow Interrupt Status is enabled
- **[1] ABPSIS** - Average Bits Per Slot Interrupt Status. When set, this bit indicates that the MAC has updated the ABS value. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Average Bits Per Slot Interrupt Status not detected
  - `1b` Average Bits Per Slot Interrupt Status detected
- **[0] TXUNFIS** - Transmit Queue Underflow Interrupt Status. This bit indicates that the Transmit Queue had an underflow while transmitting the packet. Transmission is suspended and an Underflow Error TDES3[2] is set. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Queue Underflow Interrupt Status not detected
  - `1b` Transmit Queue Underflow Interrupt Status detected

#### MTL_RxQ0_Operation_Mode - MTL Rx Queue 0 Operation Mode  <sub>(§76.17.297, PDF p.4452)</sub>
- Offset: `D30h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RxQ0_Operation_ | D30h ; Mode

The Queue 0 Receive Operation Mode register establishes the Receive queue operating modes and command. The RFA and RFD fields are not backward compatible with the RFA and RFD fields of 4.00a release

- **[25:20] RQS** - Receive Queue Size. This field indicates the size of the allocated Receive queues in blocks of 256 bytes. The RQS field is read-write only if the number of Rx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program RQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (RQS+1)*256 bytes. When the number of Rx Queues is one, the field is read-only and the configured RX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Rx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[18:14] RFD** - Threshold for Deactivating Flow Control (in half-duplex and full-duplex modes). These bits control the threshold (fill-level of Rx queue) at which the flow control is de-asserted after activation: - 0: Full minus 1 KB, that is, FULL 1 KB - 1: Full minus 1.5 KB, that is, FULL 1.5 KB - 2: Full minus 2 KB, that is, FULL 2 KB - 3: Full minus 2.5 KB, that is, FULL 2.5 KB - ... - 30: Full minus 16 KB, that is, FULL 16 KB - 31: Full minus 16.5 KB, that is, FULL 16.5 KB The de-assertion is effective only after flow control is asserted. Note: The value must be programmed in such a way to make sure that the threshold is a positive number. When the EHFC is set high, these values are applicable only when the Rx queue size determined by the RQS field of this register, is equal to or greater than 4 KB. For a given queue size, the values ranges between 0 and the encoding for FULL minus (QSIZE - 0.5 KB) and all other values are illegal. Here the term FULL and QSIZE refers to the queue size determined by the RQS field of this register. The width of this field depends on RX FIFO size selected during the configuration. Remaining bits are reserved and read only.
- **[12:8] RFA** - Threshold for Activating Flow Control (in half-duplex and full-duplex. These bits control the threshold (fill-level of Rx queue) at which the flow control is activated: For more information on encoding for this field, see RFD.
- **[7] EHFC** - Enable Hardware Flow Control. When this bit is set, the flow control signal operation, based on the fill-level of Rx queue, is enabled. When reset, the flow control operation is disabled.
  - `0b` Hardware Flow Control is disabled
  - `1b` Hardware Flow Control is enabled
- **[6] DIS_TCP_EF** - Disable Dropping of TCP/IP Checksum Error Packets. When this bit is set, the MAC does not drop the packets which only have the errors detected by the Receive Checksum Offload engine. Such packets have errors only in the encapsulated payload. There
are no errors (including FCS error) in the Ethernet packet received by the MAC. When this bit is reset, all error packets are dropped if the FEP bit is reset.
  - `0b` Dropping of TCP/IP Checksum Error Packets is enabled
  - `1b` Dropping of TCP/IP Checksum Error Packets is disabled
- **[5] RSF** - Receive Queue Store and Forward. When this bit is set, the DWC_ether_qos reads a packet from the Rx queue only after the complete packet has been written to it, ignoring the RTC field of this register. When this bit is reset, the Rx queue operates in the Threshold (cut-through) mode, subject to the threshold specified by the RTC field of this register.
  - `0b` Receive Queue Store and Forward is disabled
  - `1b` Receive Queue Store and Forward is enabled
- **[4] FEP** - Forward Error Packets. When this bit is reset, the Rx queue drops packets with error status (CRC error, GMII_ER, watchdog timeout, or overflow). However, if the start byte (write) pointer of a packet is already transferred to the read controller side (in Threshold mode), the packet is not dropped. When this bit is set, all packets except the runt error packets are forwarded to the application or DMA. If the RSF bit is set and the Rx queue overflows when a partial packet is written, the packet is dropped irrespective of the setting of this bit. However, if the RSF bit is reset and the Rx queue overflows when a partial packet is written, a partial packet might be forwarded to the application or DMA.
  - `0b` Forward Error Packets is disabled
  - `1b` Forward Error Packets is enabled
- **[3] FUP** - Forward Undersized Good Packets. When this bit is set, the Rx queue forwards the undersized good packets (packets with no error and length less than 64 bytes), including pad-bytes and CRC. When this bit is reset, the Rx queue drops all packets of less than 64 bytes, unless a packet is already transferred because of the lower value of Rx Threshold, for example, RTC = 01.
  - `0b` Forward Undersized Good Packets is disabled
  - `1b` Forward Undersized Good Packets is enabled
- **[1:0] RTC** - Receive Queue Threshold Control. These bits control the threshold level of the MTL Rx queue (in bytes): The received packet is transferred to the application or DMA when the packet size within the MTL Rx queue is larger than the threshold. In addition, full packets with length less than the threshold are automatically transferred. This field is valid only when the RSF bit is zero. This field is ignored when the RSF bit is set to 1.
  - `00b` 64
  - `01b` 32
  - `10b` 96
  - `11b` 128

#### MTL_RxQ0_Missed_Packet_Overflow_Cnt - MTL Rx Queue 0 Missed Packet Overflow Count  <sub>(§76.17.298, PDF p.4455)</sub>
- Offset: `D34h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RxQ0_Missed_Pac | D34h ; ket_Overflow_Cnt

The Queue 0 Missed Packet and Overflow Counter register contains the counter for packets missed because of Receive queue packet flush and packets discarded because of Receive queue overflow.

- **[27] MISCNTOVF** - Missed Packet Counter Overflow Bit. When set, this bit indicates that the Rx Queue Missed Packet Counter crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Missed Packet Counter overflow not detected
  - `1b` Missed Packet Counter overflow detected
- **[26:16] MISPKTCNT** - Missed Packet Counter. This field indicates the number of packets missed by the DWC_ether_qos because the application asserted ari_pkt_flush_i[] for this queue. This counter is reset when this register is read with mci_be_i[0] at 1b1. This counter is incremented by 1 when the DMA discards the packet because of buffer unavailability. Access restriction applies. Clears on read. Self-set to 1 on internal event.
- **[11] OVFCNTOVF** - Overflow Counter Overflow Bit. When set, this bit indicates that the Rx Queue Overflow Packet Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow Counter overflow not detected
  - `1b` Overflow Counter overflow detected
- **[10:0] OVFPKTCNT** - Overflow Packet Counter. This field indicates the number of packets discarded by the DWC_ether_qos because of Receive queue overflow. This counter is incremented each time the DWC_ether_qos discards an incoming packet because of overflow. This counter is reset when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_RxQ0_Debug - MTL Rx Queue 0 Debug  <sub>(§76.17.299, PDF p.4456)</sub>
- Offset: `D38h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 0 Receive Debug register gives the debug status of various blocks related to the Receive queue.

- **[29:16] PRXQ** - Number of Packets in Receive Queue. This field indicates the current number of packets in the Rx Queue. The theoretical maximum value for this field is 256KB/16B = 16K Packets, that is, Max_Queue_Size/Min_Packet_Size.
- **[5:4] RXQSTS** - MTL Rx Queue Fill-Level Status. This field gives the status of the fill-level of the Rx Queue:
  - `00b` Rx Queue empty
  - `01b` Rx Queue fill-level below flow-control deactivate threshold
  - `10b` Rx Queue fill-level above flow-control activate threshold
  - `11b` Rx Queue full
- **[2:1] RRCSTS** - MTL Rx Queue Read Controller State. This field gives the state of the Rx queue Read controller:
  - `00b` Idle state
  - `01b` Reading packet data
  - `10b` Reading packet status (or timestamp)
  - `11b` Flushing the packet data and status
- **[0] RWCSTS** - MTL Rx Queue Write Controller Active Status. When high, this bit indicates that the MTL Rx queue Write controller is active, and it is transferring a received packet to the Rx Queue.
  - `0b` MTL Rx Queue Write Controller Active Status not detected
  - `1b` MTL Rx Queue Write Controller Active Status detected

#### MTL_RxQ0_Control - MTL Tx Queue 0 Control  <sub>(§76.17.300, PDF p.4458)</sub>
- Offset: `D3Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Queue Receive Control register controls the receive arbitration and passing of received packets to the application.

- **[3] RXQ_FRM_ARBIT** - Receive Queue Packet Arbitration. When this bit is set, the DWC_ether_qos drives the packet data to the ARI interface such that the entire packet data of currently-selected queue is transmitted before switching to other queue. When this bit is reset, the DWC_ether_qos drives the packet data to the ARI interface such that the following amount of data of currently-selected queue is transmitted before switching to other queue: - PBL amount of data
(indicated by ari_qN_pbl_i[]) or - Complete data of a packet The status and the timestamp are not a part of the PBL data. Therefore, the DWC_ether_qos drives the complete status (including timestamp status) during first PBL request for the packet (in store-and-forward mode) or the last PBL request for the packet (in Threshold mode).
  - `0b` Receive Queue Packet Arbitration is disabled
  - `1b` Receive Queue Packet Arbitration is enabled
- **[2:0] RXQ_WEGT** - Receive Queue Weight. This field indicates the weight assigned to the Rx Queue 0. This field needs to be programmed with one value less than the required weight, that is, reset value of 0 indicates weight of 1, value of 1 indicates weight of 2, and so on. The weight is used as the number of continuous PBL or packets requests (depending on the RXQ_FRM_ARBIT) allocated to the queue in one arbitration cycle. Note: The change in value of RXQ_WEGT takes effect only after the completion of current service round or when there is change from RAA=SP to RAA=WSP algorithm. This approach is taken so that there is smooth transition. For the RXQ_WEGT value to take effect at the start, the MTL_RxQ(#i)_Control registers must be programmed before the MTL_Operation_Mode register.

#### MTL_TxQ1_Operation_Mode - MTL Tx Queue 1 Operation Mode  <sub>(§76.17.301, PDF p.4459)</sub>
- Offset: `D40h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ1_Operation_M D40h ; ode

The Queue 1 Transmit Operation Mode register establishes the Transmit queue operating modes and commands.

- **[21:16] TQS** - Transmit Queue Size. This field indicates the size of the allocated Transmit queues in blocks of 256 bytes. The TQS field is read-write only if the number of Tx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program TQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (TQS+1)*256 bytes. When the number of Tx Queues is one, the field is read-only and the configured TX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Tx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[6:4] TTC** - Transmit Threshold Control. These bits control the threshold level of the MTL Tx Queue. The transmission starts when the packet size within the MTL Tx Queue is larger than the threshold. In addition, full packets with length less than the threshold are also transmitted. These bits are used only when the TSF bit is reset.
  - `000b` 32
  - `001b` 64
  - `010b` 96
  - `011b` 128
  - `100b` 192
  - `101b` 256
  - `110b` 384
  - `111b` 512
- **[3:2] TXQEN** - Transmit Queue Enable. This field is used to enable/disable the transmit queue 0. - 2'b00: Not enabled - 2'b01: Enable in AV mode - 2'b10: Enabled - 2'b11: Reserved Note: In multiple Tx queues configuration, all the queues are disabled by default. Enable the Tx queue by programming this field.
  - `00b` Not enabled
  - `01b` Enable in AV mode (Reserved in non-AV)
  - `10b` Enabled
  - `11b` Reserved
- **[1] TSF** - Transmit Store and Forward. When this bit is set, the transmission starts when a full packet resides in the MTL Tx queue. When this bit is set, the TTC values specified in Bits[6:4] of this register are ignored. This bit should be changed only when the transmission is stopped.
  - `0b` Transmit Store and Forward is disabled
  - `1b` Transmit Store and Forward is enabled
- **[0] FTQ** - Flush Transmit Queue. When this bit is set, the Tx queue controller logic is reset to its default values. Therefore, all the data in the Tx queue is lost or flushed. This bit is internally reset when the flushing operation is complete. Until this bit is reset, you should not write to the MTL_TxQ1_Operation_Mode register. The data which is already accepted by the MAC transmitter is not flushed. It is scheduled for transmission and results in underflow and runt packet transmission. Note: The flush operation is complete only when the Tx queue is empty and the application has accepted the pending Tx Status of all transmitted packets. To complete this flush operation, the PHY Tx clock (CLK_TX_I) should be active. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Flush Transmit Queue is disabled
  - `1b` Flush Transmit Queue is enabled

#### MTL_TxQ1_Underflow - MTL Tx Queue 1 Underflow  <sub>(§76.17.302, PDF p.4461)</sub>
- Offset: `D44h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 1 Underflow Counter register contains the counter for packets aborted because of Transmit queue underflow and packets missed because of Receive queue packet flush

- **[11] UFCNTOVF** - Overflow Bit for Underflow Packet Counter. This bit is set every time the Tx queue Underflow Packet Counter field overflows, that is, it has crossed the maximum count. In such a scenario, the overflow packet counter is reset to all-zeros and this bit indicates that the rollover happened. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow not detected for Underflow Packet Counter
  - `1b` Overflow detected for Underflow Packet Counter
- **[10:0] UFFRMCNT** - Underflow Packet Counter. This field indicates the number of packets aborted by the controller because of Tx Queue Underflow. This counter is incremented each time the MAC aborts outgoing packet because of underflow. The counter is cleared when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_TxQ1_Debug - MTL Tx Queue 1 Debug  <sub>(§76.17.303, PDF p.4462)</sub>
- Offset: `D48h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 1 Transmit Debug register gives the debug status of various blocks related to the Transmit queue.

- **[22:20] STXSTSF** - Number of Status Words in Tx Status FIFO of Queue. This field indicates the current number of status in the Tx Status FIFO of this queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of status words in Tx Status FIFO.
- **[18:16] PTXQ** - Number of Packets in the Transmit Queue. This field indicates the current number of packets in the Tx Queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of packets in the Transmit queue.
- **[5] TXSTSFSTS** - MTL Tx Status FIFO Full Status. When high, this bit indicates that the MTL Tx Status FIFO is full. Therefore, the MTL cannot accept any more packets for transmission.
  - `0b` MTL Tx Status FIFO Full status is not detected
  - `1b` MTL Tx Status FIFO Full status is detected
- **[4] TXQSTS** - MTL Tx Queue Not Empty Status. When this bit is high, it indicates that the MTL Tx Queue is not empty and some data is left for transmission.
  - `0b` MTL Tx Queue Not Empty status is not detected
  - `1b` MTL Tx Queue Not Empty status is detected
- **[3] TWCSTS** - MTL Tx Queue Write Controller Status. When high, this bit indicates that the MTL Tx Queue Write Controller is active, and it is transferring the data to the Tx Queue.
  - `0b` MTL Tx Queue Write Controller status is not detected
  - `1b` MTL Tx Queue Write Controller status is detected
- **[2:1] TRCSTS** - MTL Tx Queue Read Controller Status. This field indicates the state of the Tx Queue Read Controller:
  - `00b` Idle state
  - `01b` Read state (transferring data to the MAC transmitter)
  - `10b` Waiting for pending Tx Status from the MAC transmitter
  - `11b` Flushing the Tx queue because of the Packet Abort request from the MAC
- **[0] TXQPAUSED** - Transmit Queue in Pause. When this bit is high and the Rx flow control is enabled, it indicates that the Tx Queue is in the Pause condition (in the full-duplex only mode) because of the following: - Reception of the PFC packet for the priorities assigned to the Tx Queue when PFC is enabled - Reception of 802.3x Pause packet when PFC is disabled
  - `0b` Transmit Queue in Pause status is not detected
  - `1b` Transmit Queue in Pause status is detected

#### MTL_TxQ1_Quantum_Weight - MTL Tx Queue 1 Quantum Weight  <sub>(§76.17.306, PDF p.4466)</sub>
- Offset: `D58h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ1_Quantum_W D58h ; eight

The Queue 1 idleSlopeCredit, Quantum or Weights register provides the average traffic transmitted in Queue 1.

- **[20:0] ISCQW** - idleSlopeCredit, Quantum or Weights. - idleSlopeCredit When AV feature is enabled, this field contains the idleSlopeCredit value required for the credit-based shaper algorithm for Queue 1. This is the rate of change of credit in bits per cycle (40 ns for 100 Mbps; 8 ns for 1000 Mbps; 3.2 ns for 2500 Mbps) when the credit is increasing. The software should program this field with computed credit in bits per cycle scaled by 1,024. The maximum value is portTransmitRate, that is, 0x2000 in 1000/2500 Mbps mode and 0x1000 in 100 Mbps mode. Bits[20:14] must be written to zero. - Quantum When the DCB operation is enabled with DWRR algorithm for Queue 1 traffic, this field contains the quantum value in bytes to be added to credit during every queue scanning cycle. The maximum value is 0x1312D0 bytes. - Weights When DCB operation is enabled with WFQ algorithm for Queue 1 traffic, this field contains the weight for this queue. The maximum value is 0x3FFF where weight of 0 indicates 100% bandwidth. Bits[20:14] must be written to zero. When DCB operation or generic queuing operation is enabled with WRR algorithm for Queue 1 traffic, this field contains the weight for this queue. The maximum value is 0x64. Bits [20:7] must be written to zero. - Note 1: In multiple Queue configuration this field in respective per queue register must be programmed to some non-zero value when multiple queues are enabled or single queue other than Q0 is enabled. This field need not be programmed when only Q0 is enabled. In general, when WRR algorithm is selected a non-zero value must be programmed on both Receive and Transmit. In Receive, the register is MTL_Operation_Mode register. - Note 2: For WFQ algorithm, higher the programmed weights lesser the bandwidth allocated for that Transmit Queue. The finish time is not a function of particular packet alone but it is as per the formula: (previous_finish_time of particular Transmit Queue + (weights*packet_size)) - Note 3: The weights programmed do not correspond to the number of packets but the fraction of bandwidth or time allocated for particular queue w.r.t. total BW or time.

#### MTL_Q1_Interrupt_Control_Status - MTL Queue 1 Interrupt Control Status  <sub>(§76.17.310, PDF p.4470)</sub>
- Offset: `D6Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_Q1_Interrupt_Contr D6Ch ; ol_Status

This register contains the interrupt enable and status bits for the queue 1 interrupts.

- **[24] RXOIE** - Receive Queue Overflow Interrupt Enable. When this bit is set, the Receive Queue Overflow interrupt is enabled. When this bit is reset, the Receive Queue Overflow interrupt is disabled.
  - `0b` Receive Queue Overflow Interrupt is disabled
  - `1b` Receive Queue Overflow Interrupt is enabled
- **[16] RXOVFIS** - Receive Queue Overflow Interrupt Status. This bit indicates that the Receive Queue had an overflow while receiving the packet. If a partial packet is transferred to the application, the overflow status is set in RDES3[21]. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Queue Overflow Interrupt Status not detected
  - `1b` Receive Queue Overflow Interrupt Status detected
- **[9] ABPSIE** - Average Bits Per Slot Interrupt Enable. When this bit is set, the MAC asserts the sbd_intr_o or mci_intr_o interrupt when the average bits per slot status is updated. When this bit is cleared, the interrupt is not asserted for such an event.
  - `0b` Average Bits Per Slot Interrupt is disabled
  - `1b` Average Bits Per Slot Interrupt is enabled
- **[8] TXUIE** - Transmit Queue Underflow Interrupt Enable. When this bit is set, the Transmit Queue Underflow interrupt is enabled. When this bit is reset, the Transmit Queue Underflow interrupt is disabled.
  - `0b` Transmit Queue Underflow Interrupt Status is disabled
  - `1b` Transmit Queue Underflow Interrupt Status is enabled
- **[1] ABPSIS** - Average Bits Per Slot Interrupt Status. When set, this bit indicates that the MAC has updated the ABS value. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Average Bits Per Slot Interrupt Status not detected
  - `1b` Average Bits Per Slot Interrupt Status detected
- **[0] TXUNFIS** - Transmit Queue Underflow Interrupt Status. This bit indicates that the Transmit Queue had an underflow while transmitting the packet. Transmission is suspended and an Underflow Error TDES3[2] is set. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Queue Underflow Interrupt Status not detected
  - `1b` Transmit Queue Underflow Interrupt Status detected

#### MTL_RxQ1_Operation_Mode - MTL Rx Queue 1 Operation Mode  <sub>(§76.17.311, PDF p.4472)</sub>
- Offset: `D70h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RxQ1_Operation_ | D70h ; Mode

The Queue 1 Receive Operation Mode register establishes the Receive queue operating modes and command. The RFA and RFD fields are not backward compatible with the RFA and RFD fields of 4.00a release

- **[25:20] RQS** - Receive Queue Size. This field indicates the size of the allocated Receive queues in blocks of 256 bytes. The RQS field is read-write only if the number of Rx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program RQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (RQS+1)*256 bytes. When the number of Rx Queues is one, the field is read-only and the configured RX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Rx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[18:14] RFD** - Threshold for Deactivating Flow Control (in half-duplex and full-duplex modes). These bits control the threshold (fill-level of Rx queue) at which the flow control is de-asserted after activation: - 0: Full minus 1 KB, that is, FULL 1 KB - 1: Full minus 1.5 KB, that is, FULL 1.5 KB - 2: Full minus 2 KB, that is, FULL 2 KB - 3: Full minus 2.5 KB, that is, FULL 2.5 KB - ... - 30: Full minus 16 KB, that is, FULL 16 KB - 31: Full minus 16.5 KB, that is, FULL 16.5 KB The de-assertion is effective only after flow control is asserted. Note: The value must be programmed in such a way to make sure that the threshold is a positive number. When the EHFC is set high, these values are applicable only when the Rx queue size determined by the RQS field of this register, is equal to or greater than 4 KB. For a given queue size, the values ranges between 0 and the encoding for FULL minus (QSIZE - 0.5 KB) and all other values are illegal. Here the term FULL and QSIZE refers to the queue size determined by the RQS
field of this register. The width of this field depends on RX FIFO size selected during the configuration. Remaining bits are reserved and read only.
- **[12:8] RFA** - Threshold for Activating Flow Control (in half-duplex and full-duplex. These bits control the threshold (fill-level of Rx queue) at which the flow control is activated: For more information on encoding for this field, see RFD.
- **[7] EHFC** - Enable Hardware Flow Control. When this bit is set, the flow control signal operation, based on the fill-level of Rx queue, is enabled. When reset, the flow control operation is disabled.
  - `0b` Hardware Flow Control is disabled
  - `1b` Hardware Flow Control is enabled
- **[6] DIS_TCP_EF** - Disable Dropping of TCP/IP Checksum Error Packets. When this bit is set, the MAC does not drop the packets which only have the errors detected by the Receive Checksum Offload engine. Such packets have errors only in the encapsulated payload. There are no errors (including FCS error) in the Ethernet packet received by the MAC. When this bit is reset, all error packets are dropped if the FEP bit is reset.
  - `0b` Dropping of TCP/IP Checksum Error Packets is enabled
  - `1b` Dropping of TCP/IP Checksum Error Packets is disabled
- **[5] RSF** - Receive Queue Store and Forward. When this bit is set, the DWC_ether_qos reads a packet from the Rx queue only after the complete packet has been written to it, ignoring the RTC field of this register. When this bit is reset, the Rx queue operates in the Threshold (cut-through) mode, subject to the threshold specified by the RTC field of this register.
  - `0b` Receive Queue Store and Forward is disabled
  - `1b` Receive Queue Store and Forward is enabled
- **[4] FEP** - Forward Error Packets. When this bit is reset, the Rx queue drops packets with error status (CRC error, GMII_ER, watchdog timeout, or overflow). However, if the start byte (write) pointer of a packet is already transferred to the read controller side (in Threshold mode), the packet is not dropped. When this bit is set, all packets except the runt error packets are forwarded to the application or DMA. If the RSF bit is set and the Rx queue overflows when a partial packet is written, the packet is dropped irrespective of the setting of this bit. However, if the RSF bit is reset and the Rx queue overflows when a partial packet is written, a partial packet might be forwarded to the application or DMA.
  - `0b` Forward Error Packets is disabled
  - `1b` Forward Error Packets is enabled
- **[3] FUP** - Forward Undersized Good Packets. When this bit is set, the Rx queue forwards the undersized good packets (packets with no error and length less than 64 bytes), including pad-bytes and CRC. When this bit is reset, the Rx queue drops all packets of less than 64 bytes, unless a packet is already transferred because of the lower value of Rx Threshold, for example, RTC = 01.
  - `0b` Forward Undersized Good Packets is disabled
  - `1b` Forward Undersized Good Packets is enabled
- **[1:0] RTC** - Receive Queue Threshold Control. These bits control the threshold level of the MTL Rx queue (in bytes): The received packet is transferred to the application or DMA when the packet size within the MTL Rx queue is larger than the threshold. In addition, full packets with length less than the threshold are automatically transferred. This field is valid only when the RSF bit is zero. This field is ignored when the RSF bit is set to 1.
  - `00b` 64
  - `01b` 32
  - `10b` 96
  - `11b` 128

#### MTL_RxQ1_Missed_Packet_Overflow_Cnt - MTL Rx Queue 1 Missed Packet Overflow Counter  <sub>(§76.17.312, PDF p.4475)</sub>
- Offset: `D74h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RxQ1_Missed_Pac | D74h ; ket_Overflow_Cnt

The Queue 1 Missed Packet and Overflow Counter register contains the counter for packets missed because of Receive queue packet flush and packets discarded because of Receive queue overflow.

- **[27] MISCNTOVF** - Missed Packet Counter Overflow Bit. When set, this bit indicates that the Rx Queue Missed Packet Counter crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Missed Packet Counter overflow not detected
  - `1b` Missed Packet Counter overflow detected
- **[26:16] MISPKTCNT** - Missed Packet Counter. This field indicates the number of packets missed by the DWC_ether_qos because the application asserted ari_pkt_flush_i[] for this queue. This counter is reset when this register is read with mci_be_i[0] at 1b1. This counter is incremented by 1 when the DMA discards the packet because of buffer unavailability. Access restriction applies. Clears on read. Self-set to 1 on internal event.
- **[11] OVFCNTOVF** - Overflow Counter Overflow Bit. When set, this bit indicates that the Rx Queue Overflow Packet Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow Counter overflow not detected
  - `1b` Overflow Counter overflow detected
- **[10:0] OVFPKTCNT** - Overflow Packet Counter. This field indicates the number of packets discarded by the DWC_ether_qos because of Receive queue overflow. This counter is incremented each time the DWC_ether_qos discards an incoming packet because of overflow. This counter is reset when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_RxQ1_Debug - MTL Rx Queue 1 Debug  <sub>(§76.17.313, PDF p.4477)</sub>
- Offset: `D78h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 1 Receive Debug register gives the debug status of various blocks related to the Receive queue.

- **[29:16] PRXQ** - Number of Packets in Receive Queue. This field indicates the current number of packets in the Rx Queue. The theoretical maximum value for this field is 256KB/16B = 16K Packets, that is, Max_Queue_Size/Min_Packet_Size.
- **[5:4] RXQSTS** - MTL Rx Queue Fill-Level Status. This field gives the status of the fill-level of the Rx Queue:
  - `00b` Rx Queue empty
  - `01b` Rx Queue fill-level below flow-control deactivate threshold
  - `10b` Rx Queue fill-level above flow-control activate threshold
  - `11b` Rx Queue full
- **[2:1] RRCSTS** - MTL Rx Queue Read Controller State. This field gives the state of the Rx queue Read controller:
  - `00b` Idle state
  - `01b` Reading packet data
  - `10b` Reading packet status (or timestamp)
  - `11b` Flushing the packet data and status
- **[0] RWCSTS** - MTL Rx Queue Write Controller Active Status. When high, this bit indicates that the MTL Rx queue Write controller is active, and it is transferring a received packet to the Rx Queue.
  - `0b` MTL Rx Queue Write Controller Active Status not detected
  - `1b` MTL Rx Queue Write Controller Active Status detected

#### MTL_RxQ1_Control - MTL Rx Queue 1 Control  <sub>(§76.17.314, PDF p.4478)</sub>
- Offset: `D7Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Queue Receive Control register controls the receive arbitration and passing of received packets to the application.

- **[3] RXQ_FRM_ARBIT** - Receive Queue Packet Arbitration. When this bit is set, the DWC_ether_qos drives the packet data to the ARI interface such that the entire packet data of currently-selected queue is transmitted before switching to other queue. When this bit is reset, the DWC_ether_qos drives the packet data to the ARI interface such that the following amount of data of currently-selected queue is transmitted before switching to other queue: - PBL amount of data (indicated by ari_qN_pbl_i[]) or - Complete data of a packet The status and the timestamp are not a part of the PBL data. Therefore, the DWC_ether_qos drives the complete status (including timestamp status) during first PBL request for the packet (in store-and-forward mode) or the last PBL request for the packet (in Threshold mode).
  - `0b` Receive Queue Packet Arbitration is disabled
  - `1b` Receive Queue Packet Arbitration is enabled
- **[2:0] RXQ_WEGT** - Receive Queue Weight. This field indicates the weight assigned to the Rx Queue 0. This field needs to be programmed with one value less than the required weight, that is, reset value of 0 indicates weight of 1, value of 1 indicates weight of 2, and so on. The weight is used as the number of continuous PBL or packets requests (depending on the RXQ_FRM_ARBIT) allocated to the queue in one arbitration cycle. Note: The change in value of RXQ_WEGT takes effect only after the completion of current service round or when there is change from RAA=SP to RAA=WSP algorithm. This approach is taken so that there is smooth transition. For the RXQ_WEGT value to take effect at the start, the MTL_RxQ(#i)_Control registers must be programmed before the MTL_Operation_Mode register.

#### MTL_TxQ2_Operation_Mode - MTL Tx Queue 2 Operation Mode  <sub>(§76.17.315, PDF p.4479)</sub>
- Offset: `D80h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ2_Operation_M D80h ; ode

The Queue 2 Transmit Operation Mode register establishes the Transmit queue operating modes and commands.

- **[21:16] TQS** - Transmit Queue Size. This field indicates the size of the allocated Transmit queues in blocks of 256 bytes. The TQS field is read-write only if the number of Tx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program TQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (TQS+1)*256 bytes. When the number of Tx Queues is one, the field is read-only and the configured TX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Tx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[6:4] TTC** - Transmit Threshold Control. These bits control the threshold level of the MTL Tx Queue. The transmission starts when the packet size within the MTL Tx Queue is larger than the threshold. In addition, full packets with length less than the threshold are also transmitted. These bits are used only when the TSF bit is reset.
  - `000b` 32
  - `001b` 64
  - `010b` 96
  - `011b` 128
  - `100b` 192
  - `101b` 256
  - `110b` 384
  - `111b` 512
- **[3:2] TXQEN** - Transmit Queue Enable. This field is used to enable/disable the transmit queue 0. - 2'b00: Not enabled - 2'b01: Enable in AV mode - 2'b10: Enabled - 2'b11: Reserved Note: In multiple Tx queues configuration, all the queues are disabled by default. Enable the Tx queue by programming this field.
  - `00b` Not enabled
  - `01b` Enable in AV mode (Reserved in non-AV)
  - `10b` Enabled
  - `11b` Reserved
- **[1] TSF** - Transmit Store and Forward. When this bit is set, the transmission starts when a full packet resides in the MTL Tx queue. When this bit is set, the TTC values specified in Bits[6:4] of this register are ignored. This bit should be changed only when the transmission is stopped.
  - `0b` Transmit Store and Forward is disabled
  - `1b` Transmit Store and Forward is enabled
- **[0] FTQ** - Flush Transmit Queue. When this bit is set, the Tx queue controller logic is reset to its default values. Therefore, all the data in the Tx queue is lost or flushed. This bit is internally reset when the flushing operation is complete. Until this bit is reset, you should not write to the MTL_TxQ1_Operation_Mode register. The data which is already accepted by the MAC transmitter is not flushed. It is scheduled for transmission and results in underflow and runt packet transmission. Note: The flush operation is complete only when the Tx queue is empty and the application has accepted the pending Tx Status of all transmitted packets. To complete this flush operation, the PHY Tx clock (CLK_TX_I) should be active. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Flush Transmit Queue is disabled
  - `1b` Flush Transmit Queue is enabled

#### MTL_TxQ2_Underflow - MTL Tx Queue 2 Underflow  <sub>(§76.17.316, PDF p.4481)</sub>
- Offset: `D84h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 2 Underflow Counter register contains the counter for packets aborted because of Transmit queue underflow and packets missed because of Receive queue packet flush

- **[11] UFCNTOVF** - Overflow Bit for Underflow Packet Counter. This bit is set every time the Tx queue Underflow Packet Counter field overflows, that is, it has crossed the maximum count. In such a scenario, the overflow packet counter is reset to all-zeros and this bit indicates that the rollover happened. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow not detected for Underflow Packet Counter
  - `1b` Overflow detected for Underflow Packet Counter
- **[10:0] UFFRMCNT** - Underflow Packet Counter. This field indicates the number of packets aborted by the controller because of Tx Queue Underflow. This counter is incremented each time the MAC aborts outgoing packet because of underflow. The counter is cleared when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_TxQ2_Debug - MTL Tx Queue 2 Debug  <sub>(§76.17.317, PDF p.4482)</sub>
- Offset: `D88h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 2 Transmit Debug register gives the debug status of various blocks related to the Transmit queue.

- **[22:20] STXSTSF** - Number of Status Words in Tx Status FIFO of Queue. This field indicates the current number of status in the Tx Status FIFO of this queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of status words in Tx Status FIFO.
- **[18:16] PTXQ** - Number of Packets in the Transmit Queue. This field indicates the current number of packets in the Tx Queue. When the DTXSTS bit of MTL_Operation_Mode register is set to 1, this field does not reflect the number of packets in the Transmit queue.
- **[5] TXSTSFSTS** - MTL Tx Status FIFO Full Status. When high, this bit indicates that the MTL Tx Status FIFO is full. Therefore, the MTL cannot accept any more packets for transmission.
  - `0b` MTL Tx Status FIFO Full status is not detected
  - `1b` MTL Tx Status FIFO Full status is detected
- **[4] TXQSTS** - MTL Tx Queue Not Empty Status. When this bit is high, it indicates that the MTL Tx Queue is not empty and some data is left for transmission.
  - `0b` MTL Tx Queue Not Empty status is not detected
  - `1b` MTL Tx Queue Not Empty status is detected
- **[3] TWCSTS** - MTL Tx Queue Write Controller Status. When high, this bit indicates that the MTL Tx Queue Write Controller is active, and it is transferring the data to the Tx Queue.
  - `0b` MTL Tx Queue Write Controller status is not detected
  - `1b` MTL Tx Queue Write Controller status is detected
- **[2:1] TRCSTS** - MTL Tx Queue Read Controller Status. This field indicates the state of the Tx Queue Read Controller:
  - `00b` Idle state
  - `01b` Read state (transferring data to the MAC transmitter)
  - `10b` Waiting for pending Tx Status from the MAC transmitter
  - `11b` Flushing the Tx queue because of the Packet Abort request from the MAC
- **[0] TXQPAUSED** - Transmit Queue in Pause. When this bit is high and the Rx flow control is enabled, it indicates that the Tx Queue is in the Pause condition (in the full-duplex only mode) because of the following: - Reception of the PFC packet for the priorities assigned to the Tx Queue when PFC is enabled - Reception of 802.3x Pause packet when PFC is disabled
  - `0b` Transmit Queue in Pause status is not detected
  - `1b` Transmit Queue in Pause status is detected

#### MTL_TxQ2_Quantum_Weight - MTL Tx Queue 2 Quantum Weight  <sub>(§76.17.320, PDF p.4487)</sub>
- Offset: `D98h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ2_Quantum_W D98h ; eight

The Queue 2 idleSlopeCredit, Quantum or Weights register provides the average traffic transmitted in Queue 2.

- **[20:0] ISCQW** - idleSlopeCredit, Quantum or Weights. - idleSlopeCredit When AV feature is enabled, this field contains the idleSlopeCredit value required for the credit-based shaper algorithm for Queue 1. This is the rate of change of credit in bits per cycle (40 ns for 100 Mbps; 8 ns for 1000 Mbps; 3.2 ns for 2500 Mbps) when the credit is increasing. The software should program this field with computed credit in bits per cycle scaled by 1,024. The maximum value is
portTransmitRate, that is, 0x2000 in 1000/2500 Mbps mode and 0x1000 in 100 Mbps mode. Bits[20:14] must be written to zero. - Quantum When the DCB operation is enabled with DWRR algorithm for Queue 1 traffic, this field contains the quantum value in bytes to be added to credit during every queue scanning cycle. The maximum value is 0x1312D0 bytes. - Weights When DCB operation is enabled with WFQ algorithm for Queue 1 traffic, this field contains the weight for this queue. The maximum value is 0x3FFF where weight of 0 indicates 100% bandwidth. Bits[20:14] must be written to zero. When DCB operation or generic queuing operation is enabled with WRR algorithm for Queue 1 traffic, this field contains the weight for this queue. The maximum value is 0x64. Bits [20:7] must be written to zero. - Note 1: In multiple Queue configuration this field in respective per queue register must be programmed to some non-zero value when multiple queues are enabled or single queue other than Q0 is enabled. This field need not be programmed when only Q0 is enabled. In general, when WRR algorithm is selected a non-zero value must be programmed on both Receive and Transmit. In Receive, the register is MTL_Operation_Mode register. - Note 2: For WFQ algorithm, higher the programmed weights lesser the bandwidth allocated for that Transmit Queue. The finish time is not a function of particular packet alone but it is as per the formula: (previous_finish_time of particular Transmit Queue + (weights*packet_size)) - Note 3: The weights programmed do not correspond to the number of packets but the fraction of bandwidth or time allocated for particular queue w.r.t. total BW or time.

#### MTL_Q2_Interrupt_Control_Status - MTL Queue 2 Interrupt Control Status  <sub>(§76.17.324, PDF p.4491)</sub>
- Offset: `DACh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_Q2_Interrupt_Contr DACh ; ol_Status

This register contains the interrupt enable and status bits for the queue 2 interrupts.

- **[24] RXOIE** - Receive Queue Overflow Interrupt Enable. When this bit is set, the Receive Queue Overflow interrupt is enabled. When this bit is reset, the Receive Queue Overflow interrupt is disabled.
  - `0b` Receive Queue Overflow Interrupt is disabled
  - `1b` Receive Queue Overflow Interrupt is enabled
- **[16] RXOVFIS** - Receive Queue Overflow Interrupt Status. This bit indicates that the Receive Queue had an overflow while receiving the packet. If a partial packet is transferred to the application, the overflow status is set in RDES3[21]. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Queue Overflow Interrupt Status not detected
  - `1b` Receive Queue Overflow Interrupt Status detected
- **[9] ABPSIE** - Average Bits Per Slot Interrupt Enable. When this bit is set, the MAC asserts the sbd_intr_o or mci_intr_o interrupt when the average bits per slot status is updated. When this bit is cleared, the interrupt is not asserted for such an event.
  - `0b` Average Bits Per Slot Interrupt is disabled
  - `1b` Average Bits Per Slot Interrupt is enabled
- **[8] TXUIE** - Transmit Queue Underflow Interrupt Enable. When this bit is set, the Transmit Queue Underflow interrupt is enabled. When this bit is reset, the Transmit Queue Underflow interrupt is disabled.
  - `0b` Transmit Queue Underflow Interrupt Status is disabled
  - `1b` Transmit Queue Underflow Interrupt Status is enabled
- **[1] ABPSIS** - Average Bits Per Slot Interrupt Status. When set, this bit indicates that the MAC has updated the ABS value. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Average Bits Per Slot Interrupt Status not detected
  - `1b` Average Bits Per Slot Interrupt Status detected
- **[0] TXUNFIS** - Transmit Queue Underflow Interrupt Status. This bit indicates that the Transmit Queue had an underflow while transmitting the packet. Transmission is suspended and an Underflow Error TDES3[2] is set. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Queue Underflow Interrupt Status not detected
  - `1b` Transmit Queue Underflow Interrupt Status detected

#### MTL_RxQ2_Operation_Mode - MTL Rx Queue 2 Operation Mode  <sub>(§76.17.325, PDF p.4493)</sub>
- Offset: `DB0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RxQ2_Operation_ | DB0h ; Mode

The Queue 2 Receive Operation Mode register establishes the Receive queue operating modes and command. The RFA and RFD fields are not backward compatible with the RFA and RFD fields of 4.00a release

- **[25:20] RQS** - Receive Queue Size. This field indicates the size of the allocated Receive queues in blocks of 256 bytes. The RQS field is read-write only if the number of Rx Queues more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. So, program RQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (RQS+1)*256 bytes. When the number of Rx Queues is one, the field is read-only and the configured RX FIFO size in blocks of 256 bytes is reflected in the reset value. The width of this field depends on the Rx memory size selected in your configuration. For example, if the memory size is 2048, the width of this field is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[18:14] RFD** - Threshold for Deactivating Flow Control (in half-duplex and full-duplex modes). These bits control the threshold (fill-level of Rx queue) at which the flow control is de-asserted after activation: - 0: Full minus 1 KB, that is, FULL 1 KB - 1: Full minus 1.5 KB, that is, FULL 1.5 KB - 2: Full minus 2 KB, that is, FULL 2 KB - 3: Full minus 2.5 KB, that is, FULL 2.5 KB - ... - 30: Full minus 16 KB, that is, FULL 16 KB - 31: Full minus 16.5 KB, that is, FULL 16.5 KB The de-assertion is effective only after flow control is asserted. Note: The value must be programmed in such a way to make sure that the threshold is a positive number. When the EHFC is set high, these values are applicable only when the Rx queue size determined by the RQS field of this register, is equal to or greater than 4 KB. For a given queue size, the values ranges between 0 and the encoding for FULL minus (QSIZE - 0.5 KB) and all other values are illegal. Here the term FULL and QSIZE refers to the queue size determined by the RQS field of this register. The width of this field depends on RX FIFO size selected during the configuration. Remaining bits are reserved and read only.
- **[12:8] RFA** - Threshold for Activating Flow Control (in half-duplex and full-duplex. These bits control the threshold (fill-level of Rx queue) at which the flow control is activated: For more information on encoding for this field, see RFD.
- **[7] EHFC** - Enable Hardware Flow Control. When this bit is set, the flow control signal operation, based on the fill-level of Rx queue, is enabled. When reset, the flow control operation is disabled.
  - `0b` Hardware Flow Control is disabled
  - `1b` Hardware Flow Control is enabled
- **[6] DIS_TCP_EF** - Disable Dropping of TCP/IP Checksum Error Packets. When this bit is set, the MAC does not drop the packets which only have the errors detected by the Receive Checksum Offload engine. Such packets have errors only in the encapsulated payload. There are no errors (including FCS error) in the Ethernet packet received by the MAC. When this bit is reset, all error packets are dropped if the FEP bit is reset.
  - `0b` Dropping of TCP/IP Checksum Error Packets is enabled
  - `1b` Dropping of TCP/IP Checksum Error Packets is disabled
- **[5] RSF** - Receive Queue Store and Forward. When this bit is set, the DWC_ether_qos reads a packet from the Rx queue only after the complete packet has been written to it, ignoring the RTC field of this register. When this bit is reset, the Rx queue operates in the Threshold (cut-through) mode, subject to the threshold specified by the RTC field of this register.
  - `0b` Receive Queue Store and Forward is disabled
  - `1b` Receive Queue Store and Forward is enabled
- **[4] FEP** - Forward Error Packets. When this bit is reset, the Rx queue drops packets with error status (CRC error, GMII_ER, watchdog timeout, or overflow). However, if the start byte (write) pointer of a packet is already transferred to the read controller side (in Threshold mode), the packet is not dropped. When this bit is set, all packets except the runt error packets are forwarded to the application or DMA. If the RSF bit is set and the Rx queue overflows when a partial packet is written, the packet is dropped irrespective of the setting of this bit. However, if the RSF bit is reset and the Rx queue overflows when a partial packet is written, a partial packet might be forwarded to the application or DMA.
  - `0b` Forward Error Packets is disabled
  - `1b` Forward Error Packets is enabled
- **[3] FUP** - Forward Undersized Good Packets. When this bit is set, the Rx queue forwards the undersized good packets (packets with no error and length less than 64 bytes), including pad-bytes and CRC. When this bit is reset, the Rx queue drops all packets of less than 64 bytes, unless a packet is already transferred because of the lower value of Rx Threshold, for example, RTC = 01.
  - `0b` Forward Undersized Good Packets is disabled
  - `1b` Forward Undersized Good Packets is enabled
- **[1:0] RTC** - Receive Queue Threshold Control. These bits control the threshold level of the MTL Rx queue (in bytes): The received packet is transferred to the application or DMA when the packet size within the MTL Rx queue is larger than the threshold. In addition, full packets with length less than the threshold are automatically transferred. This field is valid only when the RSF bit is zero. This field is ignored when the RSF bit is set to 1.
  - `00b` 64
  - `01b` 32
  - `10b` 96
  - `11b` 128

#### MTL_RxQ2_Missed_Packet_Overflow_Cnt - MTL Rx Queue 2 Missed Packet Overflow Counter  <sub>(§76.17.326, PDF p.4496)</sub>
- Offset: `DB4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RxQ2_Missed_Pac | DB4h ; ket_Overflow_Cnt

The Queue 2 Missed Packet and Overflow Counter register contains the counter for packets missed because of Receive queue packet flush and packets discarded because of Receive queue overflow.

- **[27] MISCNTOVF** - Missed Packet Counter Overflow Bit. When set, this bit indicates that the Rx Queue Missed Packet Counter crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Missed Packet Counter overflow not detected
  - `1b` Missed Packet Counter overflow detected
- **[26:16] MISPKTCNT** - Missed Packet Counter. This field indicates the number of packets missed by the DWC_ether_qos because the application asserted ari_pkt_flush_i[] for this queue. This counter is reset when this register is read with mci_be_i[0] at 1b1. This counter is incremented by 1 when the DMA discards the packet because of buffer unavailability. Access restriction applies. Clears on read. Self-set to 1 on internal event.
- **[11] OVFCNTOVF** - Overflow Counter Overflow Bit. When set, this bit indicates that the Rx Queue Overflow Packet Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Overflow Counter overflow not detected
  - `1b` Overflow Counter overflow detected
- **[10:0] OVFPKTCNT** - Overflow Packet Counter. This field indicates the number of packets discarded by the DWC_ether_qos because of Receive queue overflow. This counter is incremented each time the DWC_ether_qos discards an incoming packet because of overflow. This counter is reset when this register is read with mci_be_i[0] at 1'b1. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### MTL_RxQ2_Debug - MTL Rx Queue 2 Debug  <sub>(§76.17.327, PDF p.4497)</sub>
- Offset: `DB8h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 2 Receive Debug register gives the debug status of various blocks related to the Receive queue.

- **[29:16] PRXQ** - Number of Packets in Receive Queue. This field indicates the current number of packets in the Rx Queue. The theoretical maximum value for this field is 256KB/16B = 16K Packets, that is, Max_Queue_Size/Min_Packet_Size.
- **[5:4] RXQSTS** - MTL Rx Queue Fill-Level Status. This field gives the status of the fill-level of the Rx Queue:
  - `00b` Rx Queue empty
  - `01b` Rx Queue fill-level below flow-control deactivate threshold
  - `10b` Rx Queue fill-level above flow-control activate threshold
  - `11b` Rx Queue full
- **[2:1] RRCSTS** - MTL Rx Queue Read Controller State. This field gives the state of the Rx queue Read controller:
  - `00b` Idle state
  - `01b` Reading packet data
  - `10b` Reading packet status (or timestamp)
  - `11b` Flushing the packet data and status
- **[0] RWCSTS** - MTL Rx Queue Write Controller Active Status. When high, this bit indicates that the MTL Rx queue Write controller is active, and it is transferring a received packet to the Rx Queue.
  - `0b` MTL Rx Queue Write Controller Active Status not detected
  - `1b` MTL Rx Queue Write Controller Active Status detected

#### MTL_RxQ2_Control - MTL Rx Queue 2 Control  <sub>(§76.17.328, PDF p.4498)</sub>
- Offset: `DBCh` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Queue Receive Control register controls the receive arbitration and passing of received packets to the application.

- **[3] RXQ_FRM_ARBIT** - Receive Queue Packet Arbitration. When this bit is set, the DWC_ether_qos drives the packet data to the ARI interface such that the entire packet data of currently-selected queue is transmitted before switching to other queue. When this bit is reset, the DWC_ether_qos drives the packet data to the ARI interface such that the following amount of data of currently-selected queue is transmitted before switching to other queue: - PBL amount of data (indicated by ari_qN_pbl_i[]) or - Complete data of a packet The status and the timestamp are not a part of the PBL data. Therefore, the DWC_ether_qos drives the complete status (including timestamp status) during first PBL request for the packet (in store-and-forward mode) or the last PBL request for the packet (in Threshold mode).
  - `0b` Receive Queue Packet Arbitration is disabled
  - `1b` Receive Queue Packet Arbitration is enabled
- **[2:0] RXQ_WEGT** - Receive Queue Weight. This field indicates the weight assigned to the Rx Queue 0. This field needs to be programmed with one value less than the required weight, that is, reset value of 0 indicates weight of 1, value of 1 indicates weight of 2, and so on. The weight is used as the number of continuous PBL or packets requests (depending on the RXQ_FRM_ARBIT) allocated to the queue in one arbitration cycle. Note: The change in value of RXQ_WEGT takes effect only after the completion of current service round or when there is change from RAA=SP to RAA=WSP algorithm. This approach is taken so that there is smooth transition. For the RXQ_WEGT value to take effect at the start, the MTL_RxQ(#i)_Control registers must be programmed before the MTL_Operation_Mode register.

#### DMA_Mode - DMA Mode  <sub>(§76.17.329, PDF p.4500)</sub>
- Offset: `1000h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Bus Mode register establishes the bus operating modes for the DMA.

- **[17:16] INTM** - Interrupt Mode. This field defines the interrupt mode of DWC_ether_qos. The behavior of the following outputs change depending on the following settings: - sbd_perch_tx_intr_o[] (Transmit Per Channel Interrupt)
- sbd_perch_rx_intr_o[] (Receive Per Channel Interrupt) - sbd_intr_o (Common Interrupt) It also changes the behavior of the RI/TI bits in the DMA_CH0_Status. - 00: sbd_perch_* are pulse signals for each TX/RX packet transfer completion events (irrespective of whether corresponding interrupts are enabled) for which IOC bits are enabled in descriptor. sbd_intr_o is also asserted when corresponding interrupts are enabled and cleared only when software clears the corresponding RI/TI status bits. - 01: sbd_perch_* are level signals asserted on TX/RX packet transfer completion event when corresponding interrupts are enabled and de-asserted when the software clears the corresponding RI/TI status bits. The sbd_intr_o is not asserted for these TX/RX packet transfer completion events. - 10: sbd_perch_* are level signals asserted on TX/RX packet transfer completion event when corresponding interrupts are enabled and de- asserted when the software clears the corresponding RI/TI status bits. However, the signal is asserted again if the same event occurred again before it was cleared. The sbd_intr_o is not asserted for these TX/RX packet transfer completion events. - 11: Reserved For more details, see Table "DWC_ether_qos Transfer Complete Interrupt Behavior".
  - `00b` See above description
  - `01b` See above description
  - `10b` See above description
  - `11b` Reserved
- **[14:12] PR** - Priority Ratio. These bits control the priority ratio in weighted round-robin arbitration between the Rx DMA and Tx DMA. These bits are valid only when the DA bit is reset. The priority ratio is Rx:Tx or Tx:Rx depending on whether the TXPR bit is reset or set.
  - `000b` The priority ratio is 1:1
  - `001b` The priority ratio is 2:1
  - `010b` The priority ratio is 3:1
  - `011b` The priority ratio is 4:1
  - `100b` The priority ratio is 5:1
  - `101b` The priority ratio is 6:1
  - `110b` The priority ratio is 7:1
  - `111b` The priority ratio is 8:1
- **[11] TXPR** - Transmit Priority. When set, this bit indicates that the Tx DMA has higher priority than the Rx DMA during arbitration for the system-side bus or Descriptor reads from DCACHE memory when DWC_EQOS_DCEXT is enabled
  - `0b` Transmit Priority is disabled
  - `1b` Transmit Priority is enabled
- **[9] ARBC** - ARBC. ARBC is NXP Reserved, This field must be set to "0". - This field is reserved for NXP Internal use, and must always be set to "0" unless instructed by NXP. - Setting this field to "1" might cause unexpected behavior in the IP.
  - `0b` NXP reserved field disabled
  - `1b` NXP reserved field enabled up on NXP request
- **[4:2] TAA** - Transmit Arbitration Algorithm. This field is used to select the arbitration algorithm for the Transmit side when multiple Tx DMAs are selected.
  - `000b` Fixed priority (Channel 0 has the lowest priority and the last channel has the highest priority)
  - `001b` Weighted Strict Priority (WSP)
  - `010b` Weighted Round-Robin (WRR)
  - `011b` Reserved (for 3'b011 to 3'b111)
- **[1] DA** - DMA Tx or Rx Arbitration Scheme. This bit specifies the arbitration scheme between the Transmit and Receive paths of all channels: - 0: Weighted Round-Robin with Rx:Tx or Tx:Rx The priority between the paths is according to the priority specified in Bits[14:12] and the priority weight is specified in the TXPR bit. - 1: Fixed Priority The Tx path has priority over the Rx path when the TXPR bit is set. Otherwise, the Rx path has priority over the Tx path.
  - `0b` Weighted Round-Robin with Rx:Tx or Tx:Rx
  - `1b` Fixed Priority
- **[0] SWR** - Software Reset. When this bit is set, the MAC and the DMA controller reset the logic and all internal registers of the DMA, MTL, and MAC. This bit is automatically cleared after the reset operation is complete in all DWC_ether_qos clock domains. Before reprogramming any DWC_ether_qos register, a value of zero should be read in this bit. This bit must be read at least 4 CSR clock cycles after it is written to 1. Note: The reset operation is complete only when all resets in all active clock domains are de-asserted. Therefore, it is essential that all PHY inputs clocks (applicable for the selected PHY interface) are present for software reset completion. The time to complete the software reset operation depends on the frequency of the slowest active clock. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Software Reset is disabled
  - `1b` Software Reset is enabled

#### DMA_SysBus_Mode - DMA System Bus Mode  <sub>(§76.17.330, PDF p.4503)</sub>
- Offset: `1004h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The System Bus mode register controls the behavior of the AHB or AXI master. It mainly controls burst splitting and number of outstanding requests.

- **[15] RB** - Rebuild INCRx Burst. When this bit is set high and the AHB master gets SPLIT, RETRY, or Early Burst Termination (EBT) response, the AHB master interface rebuilds the pending beats of any initiated burst transfer with INCRx and SINGLE transfers. By default, the AHB master interface rebuilds the pending beats of an EBT with an unspecified (INCR) burst.
  - `0b` Rebuild INCRx Burst is disabled
  - `1b` Rebuild INCRx Burst is enabled
- **[14] MB** - Mixed Burst. When this bit is high and the FB bit is low, the AHB master performs undefined bursts transfers (INCR) for burst length of 16 or more. For burst length of 16 or less, the AHB master performs fixed burst transfers (INCRx and SINGLE).
  - `0b` Mixed Burst is disabled
  - `1b` Mixed Burst is enabled
- **[12] AAL** - Address-Aligned Beats. When this bit is set to 1, the EQOS-AXI or EQOS-AHB master performs address-aligned burst transfers on Read and Write channels. When this bit is set to 0, the EQOS-AXI or EQOS-AHB master performs burst transfers on Read and Write channels without aligning to address boundaries.
  - `0b` Address-Aligned Beats is disabled
  - `1b` Address-Aligned Beats is enabled
- **[0] FB** - Fixed Burst Length. - 1: AHB master initiates burst transfers of specified length (INCRx or SINGLE). - 0: AHB master initiates transfers of unspecified length (INCR) or SINGLE transfers.
  - `0b` Fixed Burst Length is disabled
  - `1b` Fixed Burst Length is enabled

#### DMA_Interrupt_Status - DMA Interrupt Status  <sub>(§76.17.331, PDF p.4505)</sub>
- Offset: `1008h` | Width: 32 | Access: R | Reset: `0000_0000h`

The application reads this Interrupt Status register during interrupt service routine or polling to determine the interrupt status of DMA channels, MTL queues, and the MAC.

- **[17] MACIS** - MAC Interrupt Status. This bit indicates an interrupt event in the MAC. To reset this bit to 1'b0, the software must read the corresponding register in the MAC to get the exact cause of the interrupt and clear its source.
  - `0b` MAC Interrupt Status not detected
  - `1b` MAC Interrupt Status detected
- **[16] MTLIS** - MTL Interrupt Status. This bit indicates an interrupt event in the MTL. To reset this bit to 1'b0, the software must read the corresponding register in the MTL to get the exact cause of the interrupt and clear its source.
  - `0b` MTL Interrupt Status not detected
  - `1b` MTL Interrupt Status detected
- **[2] DC2IS** - DMA Channel 2 Interrupt Status. This bit indicates an interrupt event in DMA Channel 2. To reset this bit to 1'b0, the software must read the corresponding register in DMA Channel 2 to get the exact cause of the interrupt and clear its source.
  - `0b` DMA Channel 2 Interrupt Status not detected
  - `1b` DMA Channel 2 Interrupt Status detected
- **[1] DC1IS** - DMA Channel 1 Interrupt Status. This bit indicates an interrupt event in DMA Channel 1. To reset this bit to 1'b0, the software must read the corresponding register in DMA Channel 1 to get the exact cause of the interrupt and clear its source.
  - `0b` DMA Channel 1 Interrupt Status not detected
  - `1b` DMA Channel 1 Interrupt Status detected
- **[0] DC0IS** - DMA Channel 0 Interrupt Status. This bit indicates an interrupt event in DMA Channel 0. To reset this bit to 1'b0, the software must read the corresponding register in DMA Channel 0 to get the exact cause of the interrupt and clear its source.
  - `0b` DMA Channel 0 Interrupt Status not detected
  - `1b` DMA Channel 0 Interrupt Status detected

#### DMA_Debug_Status0 - DMA Debug Status 0  <sub>(§76.17.332, PDF p.4507)</sub>
- Offset: `100Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

The Debug Status 0 register gives the Receive and Transmit process status for DMA Channel 0-Channel 2 for debugging purpose.

- **[31:28] TPS2** - DMA Channel 2 Transmit Process State. This field indicates the Tx DMA FSM state for Channel 2. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Transmit Command issued)
  - `0001b` Running (Fetching Tx Transfer Descriptor)
  - `0010b` Running (Waiting for status)
  - `0011b` Running (Reading Data from system memory buffer and queuing it to the Tx buffer (Tx FIFO))
  - `0100b` Timestamp write state
  - `0101b` Reserved for future use
  - `0110b` Suspended (Tx Descriptor Unavailable or Tx Buffer Underflow)
  - `0111b` Running (Closing Tx Descriptor)
- **[27:24] RPS2** - DMA Channel 2 Receive Process State. This field indicates the Rx DMA FSM state for Channel 2. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Receive Command issued)
  - `0001b` Running (Fetching Rx Transfer Descriptor)
  - `0010b` Reserved for future use
  - `0011b` Running (Waiting for Rx packet)
  - `0100b` Suspended (Rx Descriptor Unavailable)
  - `0101b` Running (Closing the Rx Descriptor)
  - `0110b` Timestamp write state
  - `0111b` Running (Transferring the received packet data from the Rx buffer to the system memory)
- **[23:20] TPS1** - DMA Channel 1 Transmit Process State. This field indicates the Tx DMA FSM state for Channel 1. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Transmit Command issued)
  - `0001b` Running (Fetching Tx Transfer Descriptor)
  - `0010b` Running (Waiting for status)
  - `0011b` Running (Reading Data from system memory buffer and queuing it to the Tx buffer (Tx FIFO))
  - `0100b` Timestamp write state
  - `0101b` Reserved for future use
  - `0110b` Suspended (Tx Descriptor Unavailable or Tx Buffer Underflow)
  - `0111b` Running (Closing Tx Descriptor)
- **[19:16] RPS1** - DMA Channel 1 Receive Process State. This field indicates the Rx DMA FSM state for Channel 1. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Receive Command issued)
  - `0001b` Running (Fetching Rx Transfer Descriptor)
  - `0010b` Reserved for future use
  - `0011b` Running (Waiting for Rx packet)
  - `0100b` Suspended (Rx Descriptor Unavailable)
  - `0101b` Running (Closing the Rx Descriptor)
  - `0110b` Timestamp write state
  - `0111b` Running (Transferring the received packet data from the Rx buffer to the system memory)
- **[15:12] TPS0** - DMA Channel 0 Transmit Process State. This field indicates the Tx DMA FSM state for Channel 0. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Transmit Command issued)
  - `0001b` Running (Fetching Tx Transfer Descriptor)
  - `0010b` Running (Waiting for status)
  - `0011b` Running (Reading Data from system memory buffer and queuing it to the Tx buffer (Tx FIFO))
  - `0100b` Timestamp write state
  - `0101b` Reserved for future use
  - `0110b` Suspended (Tx Descriptor Unavailable or Tx Buffer Underflow)
  - `0111b` Running (Closing Tx Descriptor)
- **[11:8] RPS0** - DMA Channel 0 Receive Process State. This field indicates the Rx DMA FSM state for Channel 0. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop Receive Command issued)
  - `0001b` Running (Fetching Rx Transfer Descriptor)
  - `0010b` Reserved for future use
  - `0011b` Running (Waiting for Rx packet)
  - `0100b` Suspended (Rx Descriptor Unavailable)
  - `0101b` Running (Closing the Rx Descriptor)
  - `0110b` Timestamp write state
  - `0111b` Running (Transferring the received packet data from the Rx buffer to the system memory)
- **[0] AXWHSTS** - AHB Master Status. When high, this bit indicates that the AHB master FSMs are in the non-idle state.
  - `0b` AXI Master Write Channel or AHB Master Status not detected
  - `1b` AXI Master Write Channel or AHB Master Status detected

#### DMA_CH0_Control - DMA Channel 0 Control  <sub>(§76.17.338, PDF p.4516)</sub>
- Offset: `1100h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Control register specifies the MSS value for segmentation, length to skip between two descriptors, and also the features such as header splitting and 8xPBL mode.

- **[24] SPH** - Split Headers. When this bit is set, the DMA splits the header and payload in the Receive path. The DMA writes the header to the Buffer Address1 of RDES0. The DMA writes the payload to the buffer to which the Buffer Address2 is pointing. The software must ensure that the header fits into the Receive buffers. If the header length exceeds the receive buffer size, the DMA does not split the header and payload. This bit is available only if Enable Split Header Structure option is selected.
  - `0b` Split Headers feature is disabled
  - `1b` Split Headers feature is enabled
- **[20:18] DSL** - Descriptor Skip Length. This bit specifies the Word, Dword, or Lword number (depending on the 32-bit, 64-bit, or 128-bit bus) to skip between two unchained descriptors. The address skipping starts from the end of the current descriptor to the start of the next descriptor. When the DSL value is equal to zero, the DMA takes the descriptor table as contiguous.
- **[16] PBLx8** - 8xPBL mode. When this bit is set, the PBL value programmed in Bits[21:16] in DMA_CH(#i)_Tx_Control and Bits[21:16] in DMA_CH(#i)_Rx_Control is multiplied by eight times. Therefore, the DMA transfers the data in 8, 16, 32, 64, 128, and 256 beats depending on the PBL value.
  - `0b` 8xPBL mode is disabled
  - `1b` 8xPBL mode is enabled

#### DMA_CH0_Tx_Control - DMA Channel 0 Tx Control  <sub>(§76.17.339, PDF p.4518)</sub>
- Offset: `1104h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Transmit Control register controls the Tx features such as PBL, TCP segmentation, and Tx Channel weights.

- **[30:29] TFSEL** - TBS Fetch Select. Select bits for one of the four DMA_TBS_CTRL register fields (FTOS,FGSN,FTOV) for the channel Values: - 2'b00: DMA_TBS_CTRL0 - 2'b01: DMA_TBS_CTRL1 - 2'b10: DMA_TBS_CTRL2 - 2'b11: DMA_TBS_CTRL3 (Reserved if DWC_EQOS_NUM_DMA_TX_CH=3)
- **[28] EDSE** - Enhanced Descriptor Enable. When this bit is set, the corresponding channel uses Enhanced Descriptors that are 32 Bytes for both Normal and Context Descriptors. When reset, the corresponding channel uses the descriptors that are 16 Bytes.
  - `0b` Enhanced Descriptor is disabled
  - `1b` Enhanced Descriptor is enabled
- **[22] ETIC** - Early Transmit Interrupt Control. When this bit is set, Early Transmit Interrupt (ETI) status is set after completion of transfer of data from buffers of a transmit descriptor in which IOC bit (TDES2[31]) is set. When this bit is reset, ETI is set only after a complete packet is transferred to the MTL TX FIFO memory.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[21:16] TxPBL** - Transmit Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in DMA_CH0_Control register. 2. Set the TxPBL. Note: The maximum value of TxPBL must be less than or equal to half the Tx Queue size (TQS field of MTL_TxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Tx Queue has space to store at least another Tx PBL worth of data while the MTL Tx Queue Controller is transferring data to MAC. For example, in 64-bit data width configurations the total locations in Tx Queue of size 512 bytes is 64, TxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[4] OSF** - Operate on Second Packet. When this bit is set, it instructs the DMA to process the second packet of the Transmit data even before the status for the first packet is obtained.
  - `0b` Operate on Second Packet disabled
  - `1b` Operate on Second Packet enabled
- **[3:1] TCW** - Transmit Channel Weight. This field indicates the weight assigned to the corresponding Transmit channel. When reset is complete, this field is set to 0 for all channels by default, resulting in equal weights to all channels.
- **[0] ST** - Start or Stop Transmission Command. When this bit is set, transmission is placed in the Running state. The DMA checks the Transmit list at the current position for a packet to be transmitted. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the base address of the Transmit list set by the DMA_CH0_TxDesc_List_Address register. - The position at which the transmission was previously stopped If the DMA does not own the current descriptor, the transmission enters the Suspended state and the TBU bit of the DMA_CH0_Status register is set. The Start Transmission command is effective only when the transmission is stopped. If the command is issued before setting the DMA_CH0_TxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the transmission process is placed in the Stopped state after completing the transmission of the current packet. The Next Descriptor position in the Transmit list is saved, and it becomes the current position when the transmission is restarted. To change the list address, you need to program DMA_CH0_TxDesc_List_Address register with a new value when this bit is reset. The new value is considered when this bit is set again. The stop transmission command is effective only when the transmission of the current packet is complete or the transmission is in the Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Transmission Command
  - `1b` Start Transmission Command

#### DMA_CH0_Rx_Control - DMA Channel 0 Rx Control  <sub>(§76.17.340, PDF p.4520)</sub>
- Offset: `1108h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Receive Control register controls the Rx features such as PBL, buffer size, and extended status.

- **[31] RPF** - Rx Packet Flush.. - 1: DWC_ether_qos automatically flushes the packet from the Rx Queues destined to this DMA Rx Channel, when it is stopped. When this bit remains set and the DMA is re-started by the software driver, the packets residing in the Rx Queues that were received when this RxDMA was stopped, are flushed out. The packets that are received by the MAC after the RxDMA is re-started are routed to the RxDMA. The flushing is done on the Read side of the Rx Queue. - 0: DWC_ether_qos does not flush the packet in the Rx Queue destined to this RxDMA Channel when it is in STOP state. This might cause head-of-line blocking in the corresponding RxQueue. Note: The stopping of packet flow from a Rx DMA Channel to the application by setting RPF works only when there is one-to-one mapping of Rx Queue to Rx DMA channels. In Dynamic mapping mode, setting RPF bit in any DMA_CH(#i)_Rx_Control register might flush packets from unintended Rx Queues which are destined to the stopped Rx DMA Channel.
  - `0b` Rx Packet Flush is disabled
  - `1b` Rx Packet Flush is enabled
- **[22] ERIC** - Early Receive Interrupt Control. When this bit is set, Early Receive Interrupt (ERI) status is set after the completion of every burst transfer of data from the Rx DMA to the buffer. When this bit is reset, ERI is set only after a complete buffer is filled up by the RxDMA.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[21:16] RxPBL** - Receive Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in the DMA_CH0_Control register. 2. Set the RxPBL. Note: The maximum value of RxPBL must be less than or equal to half the Rx Queue size (RQS field of MTL_RxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Rx Queue has space to store at least another Rx PBL worth of data while the Rx DMA is transferring a block of data. For example, in 64-bit data width configurations the total locations in Rx Queue of size 512 bytes is 64, so RxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[14:4] RBSZ_13_y** - Receive Buffer size High. RBSZ[13:0] is split into two fields higher RBSZ_13_y and lower RBSZ_x_0. The RBSZ[13:0] field indicates the size of the Rx buffers specified in bytes. The maximum buffer size is limited to 16K bytes. The buffer size is applicable to payload buffers when split headers are enabled. Note: The buffer size must be a multiple of 4, 8, or 16 depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). This is required even if the value of buffer address pointer is not aligned to data bus width. Hence the lower RBSZ_x_0 bits are read-only and the value is considered as all-zero. Thus the RBSZ_13_y indicates the buffer size in terms of locations (with the width same as bus-width).
- **[3:1] RBSZ_x_0** - Receive Buffer size Low. RBSZ[13:0] is split into two fields RBSZ_13_y and RBSZ_x_0. The RBSZ_x_0 is the lower field whose width is based on data bus width of the configuration. This field is of width 2, 3, or 4 bits for 32-bit, 64-bit, or 128-bit data bus width respectively. This field is read-only (RO).
- **[0] SR** - Start or Stop Receive. When this bit is set, the DMA tries to acquire the descriptor from the Receive list and processes the incoming packets. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the address set by the DMA_CH0_RxDesc_List_Address register. - The position at which the Rx process was previously stopped If the DMA does not own the current descriptor, the reception is suspended and the RBU bit of the DMA_CH0_Status register is set. The Start Receive command is effective only when the reception is stopped. If the command is issued before setting the DMA_CH0_RxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the Rx DMA operation is stopped after the transfer of the current packet. The next descriptor position in the Receive list is saved, and it becomes the current position after the Rx process is restarted. The Stop Receive command is effective only when the Rx process is in the Running (waiting for Rx packet) or Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Receive
  - `1b` Start Receive

#### DMA_CH0_TxDesc_List_Address - DMA Channel 0 Tx Descriptor List Address  <sub>(§76.17.341, PDF p.4523)</sub>
- Offset: `1114h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_List_ 1114h ; Address

The Channeli Tx Descriptor List Address register points the DMA to the start of Transmit descriptor list. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LSB to low. You can write to this register only when the Tx DMA has stopped, that is, the ST bit is set to zero in DMA_CH0_Tx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the ST bit to 1, the DMA takes the newly-programmed descriptor base address. If this register is not changed when the ST bit is set to 0, the DMA takes the descriptor address where it was stopped earlier.

- **[31:3] TDESLA** - Start of Transmit List. This field contains the base address of the first descriptor in the Transmit descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH0_RxDesc_List_Address - DMA Channel 0 Rx Descriptor List Address  <sub>(§76.17.342, PDF p.4524)</sub>
- Offset: `111Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_RxDesc_List | 111Ch ; _Address

The Channeli Rx Descriptor List Address register points the DMA to the start of Receive descriptor list. This register points to the start of the Receive Descriptor List. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LS bits low. Writing to this register is permitted only when reception is stopped. When stopped, this register must be written to before the receive Start command is given. You can write to this register only when Rx DMA has stopped, that is, SR bit is set to zero in DMA_CH0_Rx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the SR bit to 1, the DMA takes the newly programmed descriptor base address.

- **[31:3] RDESLA** - Start of Receive List. This field contains the base address of the first descriptor in the Rx Descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH0_TxDesc_Tail_Pointer - DMA Channel 0 Tx Descriptor Tail Pointer  <sub>(§76.17.343, PDF p.4525)</sub>
- Offset: `1120h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_Tail_ 1120h ; Pointer

The Channeli Tx Descriptor Tail Pointer register points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] TDTP** - Transmit Descriptor Tail Pointer. This field contains the tail pointer for the Tx descriptor ring. The software writes the tail pointer to add more descriptors to the Tx channel. The hardware tries to transmit all packets referenced by the descriptors between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH0_RxDesc_Tail_Pointer - DMA Channel 0 Rx Descriptor Tail Pointer  <sub>(§76.17.344, PDF p.4526)</sub>
- Offset: `1128h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_RxDesc_Tail | 1128h ; _Pointer

The Channeli Rx Descriptor Tail Pointer Points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] RDTP** - Receive Descriptor Tail Pointer. This field contains the tail pointer for the Rx descriptor ring. The software writes the tail pointer to add more descriptors to the Rx channel. The hardware tries to write all received packets to the descriptors referenced between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH0_TxDesc_Ring_Length - DMA Channel 0 Tx Descriptor Ring Length  <sub>(§76.17.345, PDF p.4527)</sub>
- Offset: `112Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_Ring 112Ch ; _Length

The Tx Descriptor Ring Length register contains the length of the Transmit descriptor ring.

- **[9:0] TDRL** - Transmit Descriptor Ring Length. Transmit Descriptor Ring Length This field sets the maximum number of Tx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. NXP recommends a minimum ring descriptor length of 4. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH0_Rx_Control2 - DMA Channel 0 Rx Control 2  <sub>(§76.17.346, PDF p.4527)</sub>
- Offset: `1130h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Channeli Receive Control register controls the Rx features such as Rx Descriptor Ring Length and Alternate Rx Buffer Size.

- **[23:17] ARBS** - Alternate Receive Buffer Size. Indicates size in bytes for Buffer 1 when ARBS is programmed to a non-zero value (when split header feature is not enabled). When split header feature is enabled, ARBS indicates the buffer size for header data. The maximum alternate buffer is limited to 1020, 1016 or 1008-bytes depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). When ARBS=0, Rx Buffer1 and Rx Buffer2 sizes are based on RBSZ field of DMA_CH(#i)_Rx_Control. Width of ARBS field is 8, 7 or 6-bits depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively)
- **[9:0] RDRL** - Receive Descriptor Ring Length. This register sets the maximum number of Rx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH0_Interrupt_Enable - DMA Channel 0 Interrupt Enable  <sub>(§76.17.347, PDF p.4528)</sub>
- Offset: `1134h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_Interrupt_Ena 1134h ; ble

The Channeli Interrupt Enable register enables the interrupts reported by the Status register.

- **[15] NIE** - Normal Interrupt Summary Enable. When this bit is set, the normal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt When this bit is reset, the normal interrupt summary is disabled.
  - `0b` Normal Interrupt Summary is disabled
  - `1b` Normal Interrupt Summary is enabled
- **[14] AIE** - Abnormal Interrupt Summary Enable. When this bit is set, the abnormal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 1: Transmit Process Stopped - Bit 7: Rx Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 9: Receive Watchdog Timeout - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error When this bit is reset, the abnormal interrupt summary is disabled.
  - `0b` Abnormal Interrupt Summary is disabled
  - `1b` Abnormal Interrupt Summary is enabled
- **[13] CDEE** - Context Descriptor Error Enable. When this bit is set along with the AIE bit, the Descriptor error interrupt is enabled. When this bit is reset, the Descriptor error interrupt is disabled.
  - `0b` Context Descriptor Error is disabled
  - `1b` Context Descriptor Error is enabled
- **[12] FBEE** - Fatal Bus Error Enable. When this bit is set along with the AIE bit, the Fatal Bus error interrupt is enabled. When this bit is reset, the Fatal Bus Error error interrupt is disabled.
  - `0b` Fatal Bus Error is disabled
  - `1b` Fatal Bus Error is enabled
- **[11] ERIE** - Early Receive Interrupt Enable. When this bit is set along with the NIE bit, the Early Receive interrupt is enabled. When this bit is reset, the Early Receive interrupt is disabled.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[10] ETIE** - Early Transmit Interrupt Enable. When this bit is set along with the AIE bit, the Early Transmit interrupt is enabled. When this bit is reset, the Early Transmit interrupt is disabled.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[9] RWTE** - Receive Watchdog Timeout Enable. When this bit is set along with the AIE bit, the Receive Watchdog Timeout interrupt is enabled. When this bit is reset, the Receive Watchdog Timeout interrupt is disabled.
  - `0b` Receive Watchdog Timeout is disabled
  - `1b` Receive Watchdog Timeout is enabled
- **[8] RSE** - Receive Stopped Enable. When this bit is set along with the AIE bit, the Receive Stopped Interrupt is enabled. When this bit is reset, the Receive Stopped interrupt is disabled.
  - `0b` Receive Stopped is disabled
  - `1b` Receive Stopped is enabled
- **[7] RBUE** - Receive Buffer Unavailable Enable. When this bit is set along with the AIE bit, the Receive Buffer Unavailable interrupt is enabled. When this bit is reset, the Receive Buffer Unavailable interrupt is disabled.
  - `0b` Receive Buffer Unavailable is disabled
  - `1b` Receive Buffer Unavailable is enabled
- **[6] RIE** - Receive Interrupt Enable. When this bit is set along with the NIE bit, the Receive Interrupt is enabled. When this bit is reset, the Receive Interrupt is disabled.
  - `0b` Receive Interrupt is disabled
  - `1b` Receive Interrupt is enabled
- **[2] TBUE** - Transmit Buffer Unavailable Enable. When this bit is set along with the NIE bit, the Transmit Buffer Unavailable interrupt is enabled. When this bit is reset, the Transmit Buffer Unavailable interrupt is disabled.
  - `0b` Transmit Buffer Unavailable is disabled
  - `1b` Transmit Buffer Unavailable is enabled
- **[1] TXSE** - Transmit Stopped Enable. When this bit is set along with the AIE bit, the Transmission Stopped interrupt is enabled. When this bit is reset, the Transmission Stopped interrupt is disabled.
  - `0b` Transmit Stopped is disabled
  - `1b` Transmit Stopped is enabled
- **[0] TIE** - Transmit Interrupt Enable. When this bit is set along with the NIE bit, the Transmit Interrupt is enabled. When this bit is reset, the Transmit Interrupt is disabled.
  - `0b` Transmit Interrupt is disabled
  - `1b` Transmit Interrupt is enabled

#### DMA_CH0_Rx_Interrupt_Watchdog_Timer - DMA Channel 0 Rx Interrupt Watchdog Timer  <sub>(§76.17.348, PDF p.4531)</sub>
- Offset: `1138h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_Rx_Interrupt_ 1138h ; Watchdog_Timer

The Receive Interrupt Watchdog Timer register indicates the watchdog timeout for Receive Interrupt (RI) from the DMA. When this register is written with a non-zero value, it enables the watchdog timer for the RI bit of the DMA_CHi_Status register.

- **[17:16] RWTU** - Receive Interrupt Watchdog Timer Count Units. This fields indicates the number of system clock cycles corresponding to one unit in RWT field. - 2'b00:
  - `256` 2'b01: 512 - 2'b10: 1024 - 2'b11: 2048 For example, when RWT=2 and RWTU=1, the watchdog timer is set for 2*512=1024 system clock cycles.
NOTE: This field is not testable by an automated register test.
- **[7:0] RWT** - Receive Interrupt Watchdog Timer Count. This field indicates the number of system clock cycles, multiplied by factor indicated in RWTU field, for which the watchdog timer is set. The watchdog timer is triggered with the programmed value after the Rx DMA completes the transfer of a packet for which the RI bit is not set in the DMA_CH(#i)_Status register, because of the setting of Interrupt Enable bit in the corresponding descriptor RDES3[30]. When the watchdog timer runs out, the RI bit is set and the timer is stopped. The watchdog timer is reset when the RI bit is set high because of automatic setting of RI as per the Interrupt Enable bit RDES3[30] of any received packet.
NOTE: This field is not testable by an automated register test.

#### DMA_CH0_Slot_Function_Control_Status - DMA Channel 0 Slot Function Control Status  <sub>(§76.17.349, PDF p.4533)</sub>
- Offset: `113Ch` | Width: 32 | Access: RW | Reset: `0000_07C0h`
- Offset table: DMA_CH0_Slot_Functio | 113Ch ; n_Control_Status

The Slot Function Control and Status register contains the control bits for slot function and the status for Transmit path.

- **[19:16] RSN** - Reference Slot Number. This field gives the current value of the reference slot number in the DMA. It is used for slot comparison.
NOTE: This field is not testable by an automated register test.
- **[15:4] SIV** - Slot Interval Value. This field controls the period of the slot interval in which the TxDMA fetches the scheduled packets. A value of 0 specifies the slot interval of 1 us while the maximum value 4095 specifies the slot interval of 4096us. The default/reset value is 0x07C which corresponds to slot interval of 125us
- **[1] ASC** - Advance Slot Check. When set, this bit enables the DMA to fetch the data from the buffer when the slot number (SLOTNUM) programmed in the Tx descriptor is - equal to the reference slot number given in the RSN field or - ahead of the reference slot number by up to two slots This bit is applicable only when the ESC bit is set.
  - `0b` Advance Slot Check is disabled
  - `1b` Advance Slot Check is enabled
- **[0] ESC** - Enable Slot Comparison. When set, this bit enables the checking of the slot numbers programmed in the Tx descriptor with the current reference given in the RSN field. The DMA fetches the data from the corresponding buffer only when the slot number is - equal to the reference slot number or - ahead of the reference slot number by one slot When reset, this bit disables the checking of the slot numbers. The DMA fetches the data immediately after the descriptor is processed. Note: The UFO (UDP Fragmentation over IPv4)/TSO/USO should not be enabled along with TBS/AVB Slot number check. The UFO/TSO/USO involves multiple packets/segments/fragments transmission for single packet received from application and the slot number check are applicable for fetching of only first segment/fragment. As a result it might be difficult for software to specify slot number for subsequent packets.
  - `0b` Slot Comparison is disabled
  - `1b` Slot Comparison is enabled

- **DMA_CH0_Current_App_TxDesc** @`1144h` (§76.17.350, p.4534) DMA Channel 0 Current Application Transmit Descriptor - [31:0] `CURTDESAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH0_Current_App_RxDesc** @`114Ch` (§76.17.351, p.4535) DMA Channel 0 Current Application Receive Descriptor - [31:0] `CURRDESAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
- **DMA_CH0_Current_App_TxBuffer** @`1154h` (§76.17.352, p.4536) DMA Channel 0 Current Application Transmit Buffer - [31:0] `CURTBUFAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH0_Current_App_RxBuffer** @`115Ch` (§76.17.353, p.4536) DMA Channel 0 Current Application Receive Buffer - [31:0] `CURRBUFAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
#### DMA_CH0_Status - DMA Channel 0 Status  <sub>(§76.17.354, PDF p.4537)</sub>
- Offset: `1160h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The software driver (application) reads the Status register during interrupt service routine or polling to determine the status of the DMA. Note: The number of DMA_CH(#i)_Status register in the configuration is the higher of number of Rx DMA Channels and Tx DMA Channels.

- **[21:19] REB** - Rx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 21 -- 1'b1: Error during data transfer by Rx DMA -- 1'b0: No Error during data transfer by Rx DMA - Bit 20 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 19 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[18:16] TEB** - Tx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 18 -- 1'b1: Error during data transfer by Tx DMA -- 1'b0: No Error during data transfer by Tx DMA - Bit 17 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 16 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[15] NIS** - Normal Interrupt Summary. Normal Interrupt Summary bit value is the logical OR of the following bits when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt Only unmasked bits (interrupts for which interrupt enable is set in DMA_CH0_Interrupt_Enable register) affect the Normal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit which causes NIS to be set is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Normal Interrupt Summary status not detected
  - `1b` Normal Interrupt Summary status detected
- **[14] AIS** - Abnormal Interrupt Summary. Abnormal Interrupt Summary bit value is the logical OR of the following when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 1: Transmit Process Stopped - Bit 7: Receive Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error Only unmasked bits affect the Abnormal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit, which causes AIS to be set, is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Abnormal Interrupt Summary status not detected
  - `1b` Abnormal Interrupt Summary status detected
- **[13] CDE** - Context Descriptor Error. This bit indicates that the DMA Tx/Rx engine received a descriptor error, which indicates invalid context in the middle of packet flow ( intermediate descriptor) or all one's descriptor in Tx case and on Rx side it indicates DMA has read a descriptor with either of the buffer address as ones which is considered to be invalid. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Context Descriptor Error status not detected
  - `1b` Context Descriptor Error status detected
- **[12] FBE** - Fatal Bus Error. This bit indicates that a bus error occurred (as described in the EB field). When this bit is set, the corresponding DMA channel engine disables all bus accesses. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Fatal Bus Error status not detected
  - `1b` Fatal Bus Error status detected
- **[11] ERI** - Early Receive Interrupt. This bit when set indicates that the RxDMA has completed the transfer of packet data to the memory. In configurations supporting ERIC, - ERIC = 0: This bit is set only after the Rx DMA has completely filled up a receive buffer with packet data. - ERIC = 1: This bit is set after every burst transfer of data from the Rx DMA to the buffer. The setting of RI bit automatically clears this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Receive Interrupt status not detected
  - `1b` Early Receive Interrupt status detected
- **[10] ETI** - Early Transmit Interrupt. This bit when set indicates that the TxDMA has completed the transfer of packet data to the MTL TXFIFO memory. In configurations supporting ERIC: - ETIC = 0: This bit is set only after the Tx DMA has
transferred a complete packet to MTL. - ETIC = 1: This bit is set after completion of (partial) packet data transfer from buffers in the Transmit descriptor in which IOC = 1. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Transmit Interrupt status not detected
  - `1b` Early Transmit Interrupt status detected
- **[9] RWT** - Receive Watchdog Timeout. This bit is asserted when a packet with length greater than 2,048 bytes (10,240 bytes when Jumbo Packet mode is enabled) is received.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Watchdog Timeout status not detected
  - `1b` Receive Watchdog Timeout status detected
- **[8] RPS** - Receive Process Stopped. This bit is asserted when the Rx process enters the Stopped state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Process Stopped status not detected
  - `1b` Receive Process Stopped status detected
- **[7] RBU** - Receive Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Receive list, and the DMA cannot acquire it. The Rx process is suspended. To resume processing Rx descriptors, the application should change the ownership of the descriptor and issue a Receive Poll Demand command. If this command is not issued, the Rx process resumes when the next recognized incoming packet is received. In ring mode, the application should advance the Receive Descriptor Tail Pointer register of a channel. This bit is set only when the DMA owns the previous Rx descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Buffer Unavailable status not detected
  - `1b` Receive Buffer Unavailable status detected
- **[6] RIThisof** - Receive Interrupt. bit indicates that the packet reception is complete. When packet reception is complete, Bit 31 RDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. The reception remains in the Running state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Interrupt status not detected
  - `1b` Receive Interrupt status detected
- **[2] TBU** - Transmit Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Transmit list, and the DMA cannot acquire it. Transmission is suspended. The TPS0 field of the DMA_Debug_Status0 register explains the Transmit Process state transitions. To resume processing the Transmit descriptors, the application should do the following: - Change the ownership of the descriptor by setting Bit 31 of TDES3. - Issue a Transmit Poll Demand command. For ring mode, the application should advance the Transmit Descriptor Tail Pointer register of a channel. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Buffer Unavailable status not detected
  - `1b` Transmit Buffer Unavailable status detected
- **[1] TPS** - Transmit Process Stopped. This bit is set when the transmission is stopped. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Process Stopped status not detected
  - `1b` Transmit Process Stopped status detected
- **[0] TI** - Transmit Interrupt. This bit indicates that the packet transmission is complete. When transmission is complete, Bit 31 of TDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Interrupt status not detected
  - `1b` Transmit Interrupt status detected

#### DMA_CH0_Miss_Frame_Cnt - DMA Channel 0 Miss Frame Counter  <sub>(§76.17.355, PDF p.4542)</sub>
- Offset: `1164h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH0_Miss_Frame_ 1164h ; Cnt

This register has the number of packet counter that got dropped by the DMA either due to Bus Error or due to programming RPF field in DMA_CH${i}_Rx_Control register.

- **[15] MFCO** - Overflow status of the MFC Counter. When this bit is set then the MFC counter does not get incremented further. The bit gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Miss Frame Counter overflow not occurred
  - `1b` Miss Frame Counter overflow occurred
- **[10:0] MFC** - Dropped Packet Counters. This counter indicates the number of packet counters that are dropped by the DMA either because of bus error or because of programing RPF field in DMA_CH${i}_Rx_Control register. The counter gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### DMA_CH0_RX_ERI_Cnt - DMA Channel 0 Rx ERI Count  <sub>(§76.17.357, PDF p.4544)</sub>
- Offset: `116Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

The DMA_CH(#i)_RX_ERI_Cnt registers provides the count of the number of times ERI was asserted.

- **[11:0] ECNT** - ERI Counter. When ERIC bit of DMA_CH(#i)_RX_Control register is set, this counter increments for burst transfer completed by the Rx DMA from the start of packet transfer. This counter is reset at the start of new packet.

#### DMA_CH1_Control - DMA Channel 1 Control  <sub>(§76.17.358, PDF p.4545)</sub>
- Offset: `1180h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Control register specifies the MSS value for segmentation, length to skip between two descriptors, and also the features such as header splitting and 8xPBL mode.

- **[24] SPH** - Split Headers. When this bit is set, the DMA splits the header and payload in the Receive path. The DMA writes the header to the Buffer Address1 of RDES0. The DMA writes the payload to the buffer to which the Buffer Address2 is pointing. The software must ensure that the header fits into the Receive buffers. If the header length exceeds the receive buffer size, the DMA does not split the header and payload. This bit is available only if Enable Split Header Structure option is selected.
  - `0b` Split Headers feature is disabled
  - `1b` Split Headers feature is enabled
- **[20:18] DSLThisto** - Descriptor Skip Length. bit specifies the Word, Dword, or Lword number (depending on the 32-bit, 64-bit, or 128-bit bus) skip between two unchained descriptors. The address skipping starts from the end of the current descriptor to the start of the next descriptor. When the DSL value is equal to zero, the DMA takes the descriptor table as contiguous.
- **[16] PBLx8** - 8xPBL mode. When this bit is set, the PBL value programmed in Bits[21:16] in DMA_CH(#i)_Tx_Control and Bits[21:16] in DMA_CH(#i)_Rx_Control is multiplied by eight times. Therefore, the DMA transfers the data in 8, 16, 32, 64, 128, and 256 beats depending on the PBL value.
  - `0b` 8xPBL mode is disabled
  - `1b` 8xPBL mode is enabled

#### DMA_CH1_Tx_Control - DMA Channel 1 Tx Control  <sub>(§76.17.359, PDF p.4546)</sub>
- Offset: `1184h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Transmit Control register controls the Tx features such as PBL, TCP segmentation, and Tx Channel weights.

- **[30:29] TFSEL** - TBS Fetch Select. Select bits for one of the four DMA_TBS_CTRL register fields (FTOS,FGSN,FTOV) for the channel Values: - 2'b00: DMA_TBS_CTRL0 - 2'b01: DMA_TBS_CTRL1 - 2'b10: DMA_TBS_CTRL2 - 2'b11: DMA_TBS_CTRL3 (Reserved if DWC_EQOS_NUM_DMA_TX_CH=3)
- **[28] EDSE** - Enhanced Descriptor Enable. When this bit is set, the corresponding channel uses Enhanced Descriptors that are 32 Bytes for both Normal and Context Descriptors. When reset, the corresponding channel uses the descriptors that are 16 Bytes.
  - `0b` Enhanced Descriptor is disabled
  - `1b` Enhanced Descriptor is enabled
- **[22] ETIC** - Early Transmit Interrupt Control. When this bit is set, Early Transmit Interrupt (ETI) status is set after completion of transfer of data from buffers of a transmit descriptor in which IOC bit (TDES2[31]) is set. When this bit is reset, ETI is set only after a complete packet is transferred to the MTL TX FIFO memory.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[21:16] TxPBL** - Transmit Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in DMA_CH0_Control register. 2. Set the TxPBL. Note: The maximum value of TxPBL must be less than or equal to half the Tx Queue size (TQS field of MTL_TxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Tx Queue has space to store at least another Tx PBL worth of data while the MTL Tx Queue Controller is transferring data to MAC. For example, in 64-bit data width configurations the total locations in Tx Queue of size 512 bytes is 64, TxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[4] OSF** - Operate on Second Packet. When this bit is set, it instructs the DMA to process the second packet of the Transmit data even before the status for the first packet is obtained.
  - `0b` Operate on Second Packet disabled
  - `1b` Operate on Second Packet enabled
- **[3:1] TCW** - Transmit Channel Weight. This field indicates the weight assigned to the corresponding Transmit channel. When reset is complete, this field is set to 0 for all channels by default, resulting in equal weights to all channels.
- **[0] ST** - Start or Stop Transmission Command. When this bit is set, transmission is placed in the Running state. The DMA checks the Transmit list at the current position for a packet to be transmitted. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the base address of the Transmit list set by the DMA_CH0_TxDesc_List_Address register. - The position at which the transmission was previously stopped If the DMA does not own the current descriptor, the transmission enters the Suspended state and the TBU bit of the DMA_CH0_Status register is set. The Start Transmission command is effective only when the transmission is stopped. If the command is issued before setting the DMA_CH0_TxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the transmission process is placed in the Stopped state after completing the transmission of the current packet. The Next Descriptor position in the Transmit list is saved, and it becomes the current position when the transmission is restarted. To change the list address, you need to program DMA_CH0_TxDesc_List_Address register with a new value when this bit is reset. The new value is
considered when this bit is set again. The stop transmission command is effective only when the transmission of the current packet is complete or the transmission is in the Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Transmission Command
  - `1b` Start Transmission Command

#### DMA_CH1_Rx_Control - DMA Channel 1 Rx Control  <sub>(§76.17.360, PDF p.4549)</sub>
- Offset: `1188h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Receive Control register controls the Rx features such as PBL, buffer size, and extended status.

- **[31] RPF** - Rx Packet Flush.. - 1: DWC_ether_qos automatically flushes the packet from the Rx Queues destined to this DMA Rx Channel, when it is stopped. When this bit remains set and the DMA is re-started by the software driver, the packets residing in the Rx Queues that were received when this RxDMA was stopped, are flushed out. The packets that are received by the MAC after the RxDMA is re-started are routed to the RxDMA. The flushing is done on the Read side of the Rx Queue. - 0: DWC_ether_qos does not flush the packet in
the Rx Queue destined to this RxDMA Channel when it is in STOP state. This might cause head-of-line blocking in the corresponding RxQueue. Note: The stopping of packet flow from a Rx DMA Channel to the application by setting RPF works only when there is one-to-one mapping of Rx Queue to Rx DMA channels. In Dynamic mapping mode, setting RPF bit in any DMA_CH(#i)_Rx_Control register might flush packets from unintended Rx Queues which are destined to the stopped Rx DMA Channel.
  - `0b` Rx Packet Flush is disabled
  - `1b` Rx Packet Flush is enabled
- **[22] ERIC** - Early Receive Interrupt Control. When this bit is set, Early Receive Interrupt (ERI) status is set after the completion of every burst transfer of data from the Rx DMA to the buffer. When this bit is reset, ERI is set only after a complete buffer is filled up by the RxDMA.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[21:16] RxPBL** - Receive Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in the DMA_CH0_Control register. 2. Set the RxPBL. Note: The maximum value of RxPBL must be less than or equal to half the Rx Queue size (RQS field of MTL_RxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Rx Queue has space to store at least another Rx PBL worth of data while the Rx DMA is transferring a block of data. For example, in 64-bit data width configurations the total locations in Rx Queue of size 512 bytes is 64, so RxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[14:4] RBSZ_13_y** - Receive Buffer size High. RBSZ[13:0] is split into two fields higher RBSZ_13_y and lower RBSZ_x_0. The RBSZ[13:0] field indicates the size of the Rx buffers specified in bytes. The maximum buffer size is limited to 16K bytes. The buffer size is applicable to payload buffers when split headers are enabled. Note: The buffer size must be a multiple of 4, 8, or 16 depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively).
This is required even if the value of buffer address pointer is not aligned to data bus width. Hence the lower RBSZ_x_0 bits are read-only and the value is considered as all-zero. Thus the RBSZ_13_y indicates the buffer size in terms of locations (with the width same as bus-width).
- **[3:1] RBSZ_x_0** - Receive Buffer size Low. RBSZ[13:0] is split into two fields RBSZ_13_y and RBSZ_x_0. The RBSZ_x_0 is the lower field whose width is based on data bus width of the configuration. This field is of width 2, 3, or 4 bits for 32-bit, 64-bit, or 128-bit data bus width respectively. This field is read-only (RO).
- **[0] SR** - Start or Stop Receive. When this bit is set, the DMA tries to acquire the descriptor from the Receive list and processes the incoming packets. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the address set by the DMA_CH0_RxDesc_List_Address register. - The position at which the Rx process was previously stopped If the DMA does not own the current descriptor, the reception is suspended and the RBU bit of the DMA_CH0_Status register is set. The Start Receive command is effective only when the reception is stopped. If the command is issued before setting the DMA_CH0_RxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the Rx DMA operation is stopped after the transfer of the current packet. The next descriptor position in the Receive list is saved, and it becomes the current position after the Rx process is restarted. The Stop Receive command is effective only when the Rx process is in the Running (waiting for Rx packet) or Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Receive
  - `1b` Start Receive

#### DMA_CH1_TxDesc_List_Address - DMA Channel 1 Tx Descriptor List Address  <sub>(§76.17.361, PDF p.4551)</sub>
- Offset: `1194h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_List_ 1194h ; Address

The Channeli Tx Descriptor List Address register points the DMA to the start of Transmit descriptor list. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LSB to low. You can write to this register only when the Tx DMA has stopped, that is, the ST bit is set to zero in DMA_CH0_Tx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the ST bit to 1, the DMA takes the newly-programmed descriptor base address. If this register is not changed when the ST bit is set to 0, the DMA takes the descriptor address where it was stopped earlier.

- **[31:3] TDESLA** - Start of Transmit List. This field contains the base address of the first descriptor in the Transmit descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH1_RxDesc_List_Address - DMA Channel 1 Rx Descriptor List Address  <sub>(§76.17.362, PDF p.4552)</sub>
- Offset: `119Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_RxDesc_List | 119Ch ; _Address

The Channeli Rx Descriptor List Address register points the DMA to the start of Receive descriptor list. This register points to the start of the Receive Descriptor List. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LS bits low. Writing to this register is permitted only when reception is stopped. When stopped, this register must be written to before the receive Start command is given. You can write to this register only when Rx DMA has stopped, that is, SR bit is set to zero in DMA_CH0_Rx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the SR bit to 1, the DMA takes the newly programmed descriptor base address.

- **[31:3] RDESLA** - Start of Receive List. This field contains the base address of the first descriptor in the Rx Descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH1_TxDesc_Tail_Pointer - DMA Channel 1 Tx Descriptor Tail Pointer  <sub>(§76.17.363, PDF p.4553)</sub>
- Offset: `11A0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_Tail_ 11A0h ; Pointer

The Channeli Tx Descriptor Tail Pointer register points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] TDTP** - Transmit Descriptor Tail Pointer. This field contains the tail pointer for the Tx descriptor ring. The software writes the tail pointer to add more descriptors to the Tx channel. The hardware tries to transmit all packets referenced by the descriptors between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH1_RxDesc_Tail_Pointer - DMA Channel 1 Rx Descriptor Tail Pointer  <sub>(§76.17.364, PDF p.4554)</sub>
- Offset: `11A8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_RxDesc_Tail | 11A8h ; _Pointer

The Channeli Rx Descriptor Tail Pointer Points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] RDTP** - Receive Descriptor Tail Pointer. This field contains the tail pointer for the Rx descriptor ring. The software writes the tail pointer to add more descriptors to the Rx channel. The hardware tries to write all received packets to the descriptors referenced between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH1_TxDesc_Ring_Length - DMA Channel 1 Tx Descriptor Ring Length  <sub>(§76.17.365, PDF p.4555)</sub>
- Offset: `11ACh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_Ring 11ACh ; _Length

The Tx Descriptor Ring Length register contains the length of the Transmit descriptor ring.

- **[9:0] TDRL** - Transmit Descriptor Ring Length. Transmit Descriptor Ring Length. This field sets the maximum number of Tx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. NXP recommends a minimum ring descriptor length of 4. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH1_Rx_Control2 - DMA Channel 1 Rx Control 2  <sub>(§76.17.366, PDF p.4556)</sub>
- Offset: `11B0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Channeli Receive Control register controls the Rx features such as Rx Descriptor Ring Length and Alternate Rx Buffer Size.

- **[23:17] ARBS** - Alternate Receive Buffer Size. Indicates size in bytes for Buffer 1 when ARBS is programmed to a non-zero value (when split header feature is not enabled). When split header feature is enabled, ARBS indicates the buffer size for header data. The maximum alternate buffer is limited to 1020, 1016 or 1008-bytes depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). When ARBS=0, Rx Buffer1 and Rx Buffer2 sizes are based on RBSZ field of DMA_CH(#i)_Rx_Control. Width of ARBS field is 8, 7 or 6-bits depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively)
- **[9:0] RDRL** - Receive Descriptor Ring Length. This register sets the maximum number of Rx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH1_Interrupt_Enable - DMA Channel 1 Interrupt Enable  <sub>(§76.17.367, PDF p.4557)</sub>
- Offset: `11B4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_Interrupt_Ena 11B4h ; ble

The Channeli Interrupt Enable register enables the interrupts reported by the Status register.

- **[15] NIE** - Normal Interrupt Summary Enable. When this bit is set, the normal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt When this bit is reset, the normal interrupt summary is disabled.
  - `0b` Normal Interrupt Summary is disabled
  - `1b` Normal Interrupt Summary is enabled
- **[14] AIE** - Abnormal Interrupt Summary Enable. When this bit is set, the abnormal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 1: Transmit Process Stopped - Bit 7: Rx Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 9: Receive Watchdog Timeout - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error When this bit is reset, the abnormal interrupt summary is disabled.
  - `0b` Abnormal Interrupt Summary is disabled
  - `1b` Abnormal Interrupt Summary is enabled
- **[13] CDEE** - Context Descriptor Error Enable. When this bit is set along with the AIE bit, the Descriptor error interrupt is enabled. When this bit is reset, the Descriptor error interrupt is disabled.
  - `0b` Context Descriptor Error is disabled
  - `1b` Context Descriptor Error is enabled
- **[12] FBEE** - Fatal Bus Error Enable. When this bit is set along with the AIE bit, the Fatal Bus error interrupt is enabled. When this bit is reset, the Fatal Bus Error error interrupt is disabled.
  - `0b` Fatal Bus Error is disabled
  - `1b` Fatal Bus Error is enabled
- **[11] ERIE** - Early Receive Interrupt Enable. When this bit is set along with the NIE bit, the Early Receive interrupt is enabled. When this bit is reset, the Early Receive interrupt is disabled.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[10] ETIE** - Early Transmit Interrupt Enable. When this bit is set along with the AIE bit, the Early Transmit interrupt is enabled. When this bit is reset, the Early Transmit interrupt is disabled.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[9] RWTE** - Receive Watchdog Timeout Enable. When this bit is set along with the AIE bit, the Receive Watchdog Timeout interrupt is enabled. When this bit is reset, the Receive Watchdog Timeout interrupt is disabled.
  - `0b` Receive Watchdog Timeout is disabled
  - `1b` Receive Watchdog Timeout is enabled
- **[8] RSE** - Receive Stopped Enable. When this bit is set along with the AIE bit, the Receive Stopped Interrupt is enabled. When this bit is reset, the Receive Stopped interrupt is disabled.
  - `0b` Receive Stopped is disabled
  - `1b` Receive Stopped is enabled
- **[7] RBUE** - Receive Buffer Unavailable Enable. When this bit is set along with the AIE bit, the Receive Buffer Unavailable interrupt is enabled. When this bit is reset, the Receive Buffer Unavailable interrupt is disabled.
  - `0b` Receive Buffer Unavailable is disabled
  - `1b` Receive Buffer Unavailable is enabled
- **[6] RIE** - Receive Interrupt Enable. When this bit is set along with the NIE bit, the Receive Interrupt is enabled. When this bit is reset, the Receive Interrupt is disabled.
  - `0b` Receive Interrupt is disabled
  - `1b` Receive Interrupt is enabled
- **[2] TBUE** - Transmit Buffer Unavailable Enable. When this bit is set along with the NIE bit, the Transmit Buffer Unavailable interrupt is enabled. When this bit is reset, the Transmit Buffer Unavailable interrupt is disabled.
  - `0b` Transmit Buffer Unavailable is disabled
  - `1b` Transmit Buffer Unavailable is enabled
- **[1] TXSE** - Transmit Stopped Enable. When this bit is set along with the AIE bit, the Transmission Stopped interrupt is enabled. When this bit is reset, the Transmission Stopped interrupt is disabled.
  - `0b` Transmit Stopped is disabled
  - `1b` Transmit Stopped is enabled
- **[0] TIE** - Transmit Interrupt Enable. When this bit is set along with the NIE bit, the Transmit Interrupt is enabled. When this bit is reset, the Transmit Interrupt is disabled.
  - `0b` Transmit Interrupt is disabled
  - `1b` Transmit Interrupt is enabled

#### DMA_CH1_Rx_Interrupt_Watchdog_Timer - DMA Channel 1 Rx Interrupt Watchdog Timer  <sub>(§76.17.368, PDF p.4560)</sub>
- Offset: `11B8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_Rx_Interrupt_ 11B8h ; Watchdog_Timer

The Receive Interrupt Watchdog Timer register indicates the watchdog timeout for Receive Interrupt (RI) from the DMA. When this register is written with a non-zero value, it enables the watchdog timer for the RI bit of the DMA_CHi_Status register.

- **[17:16] RWTU** - Receive Interrupt Watchdog Timer Count Units. This fields indicates the number of system clock cycles corresponding to one unit in RWT field. - 2'b00:
  - `256` 2'b01: 512 - 2'b10: 1024 - 2'b11: 2048 For example, when RWT=2 and RWTU=1, the watchdog timer is set for 2*512=1024 system clock cycles.
NOTE: This field is not testable by an automated register test.
- **[7:0] RWT** - Receive Interrupt Watchdog Timer Count. This field indicates the number of system clock cycles, multiplied by factor indicated in RWTU field, for which the watchdog timer is set. The watchdog timer is triggered with the programmed value after the Rx DMA completes the transfer of a packet for which the RI bit is not set in the DMA_CH(#i)_Status register, because of the setting of Interrupt Enable bit in the corresponding descriptor RDES3[30]. When the watchdog timer runs out, the RI bit is set and the timer is stopped. The watchdog timer is reset when the RI bit is set high because of automatic setting of RI as per the Interrupt Enable bit RDES3[30] of any received packet.
NOTE: This field is not testable by an automated register test.

#### DMA_CH1_Slot_Function_Control_Status - DMA Channel 1 Slot Function Control Status  <sub>(§76.17.369, PDF p.4562)</sub>
- Offset: `11BCh` | Width: 32 | Access: RW | Reset: `0000_07C0h`
- Offset table: DMA_CH1_Slot_Functio | 11BCh ; n_Control_Status

The Slot Function Control and Status register contains the control bits for slot function and the status for Transmit path.

- **[19:16] RSN** - Reference Slot Number. This field gives the current value of the reference slot number in the DMA. It is used for slot comparison.
NOTE: This field is not testable by an automated register test.
- **[15:4] SIV** - Slot Interval Value. This field controls the period of the slot interval in which the TxDMA fetches the scheduled packets. A value of 0 specifies the slot interval of 1 us while the maximum value 4095 specifies the slot interval of 4096us. The default/reset value is 0x07C which corresponds to slot interval of 125us
- **[1] ASC** - Advance Slot Check. When set, this bit enables the DMA to fetch the data from the buffer when the slot number (SLOTNUM) programmed in the Tx descriptor is - equal to the reference slot number given in the RSN field or - ahead of the reference slot number by up to two slots This bit is applicable only when the ESC bit is set.
  - `0b` Advance Slot Check is disabled
  - `1b` Advance Slot Check is enabled
- **[0] ESC** - Enable Slot Comparison. When set, this bit enables the checking of the slot numbers programmed in the Tx descriptor with the current reference given in the RSN field. The DMA fetches the data from the corresponding buffer only when the slot number is - equal to the reference slot number or - ahead of the reference slot number by one slot When reset, this bit disables the checking of the slot numbers. The DMA fetches the data immediately after the descriptor is processed. Note: The UFO (UDP Fragmentation over IPv4)/TSO/USO should not be enabled along with TBS/AVB Slot number check. The UFO/TSO/USO involves multiple packets/segments/fragments transmission for single packet received from application and the slot number check are applicable for fetching of only first segment/fragment. As a result it might be difficult for software to specify slot number for subsequent packets.
  - `0b` Slot Comparison is disabled
  - `1b` Slot Comparison is enabled

- **DMA_CH1_Current_App_TxDesc** @`11C4h` (§76.17.370, p.4563) DMA Channel 1 Current Application Transmit Descriptor - [31:0] `CURTDESAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH1_Current_App_RxDesc** @`11CCh` (§76.17.371, p.4564) DMA Channel 1 Current Application Receive Descriptor - [31:0] `CURRDESAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
- **DMA_CH1_Current_App_TxBuffer** @`11D4h` (§76.17.372, p.4565) DMA Channel 1 Current Application Transmit Buffer - [31:0] `CURTBUFAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH1_Current_App_RxBuffer** @`11DCh` (§76.17.373, p.4565) DMA Channel 1 Current Application Receive Buffer - [31:0] `CURRBUFAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
#### DMA_CH1_Status - DMA Channel 1 Status  <sub>(§76.17.374, PDF p.4566)</sub>
- Offset: `11E0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The software driver (application) reads the Status register during interrupt service routine or polling to determine the status of the DMA. Note: The number of DMA_CH(#i)_Status register in the configuration is the higher of number of Rx DMA Channels and Tx DMA Channels.

- **[21:19] REB** - Rx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 21 -- 1'b1: Error during data transfer by Rx DMA -- 1'b0: No Error during data transfer by Rx DMA - Bit 20 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 19 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[18:16] TEB** - Tx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 18 -- 1'b1: Error during data transfer by Tx DMA -- 1'b0: No Error during data transfer by Tx DMA - Bit 17 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 16 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[15] NIS** - Normal Interrupt Summary. Normal Interrupt Summary bit value is the logical OR of the following bits when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt Only unmasked bits (interrupts for which interrupt enable is set in DMA_CH0_Interrupt_Enable register) affect the Normal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit which causes NIS to be set is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Normal Interrupt Summary status not detected
  - `1b` Normal Interrupt Summary status detected
- **[14] AIS** - Abnormal Interrupt Summary. Abnormal Interrupt Summary bit value is the logical OR of the following when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 1: Transmit Process Stopped - Bit 7: Receive Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error Only unmasked bits affect the Abnormal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit, which causes AIS to be set, is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Abnormal Interrupt Summary status not detected
  - `1b` Abnormal Interrupt Summary status detected
- **[13] CDE** - Context Descriptor Error. This bit indicates that the DMA Tx/Rx engine received a descriptor error, which indicates invalid context in the middle of packet flow ( intermediate descriptor) or all one's descriptor in Tx case and on Rx side it indicates DMA has read a descriptor with either of the buffer address as ones which is considered to be invalid. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Context Descriptor Error status not detected
  - `1b` Context Descriptor Error status detected
- **[12] FBE** - Fatal Bus Error. This bit indicates that a bus error occurred (as described in the EB field). When this bit is set, the corresponding DMA channel engine disables all bus accesses. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Fatal Bus Error status not detected
  - `1b` Fatal Bus Error status detected
- **[11] ERI** - Early Receive Interrupt. This bit when set indicates that the RxDMA has completed the transfer of packet data to the memory. In configurations supporting ERIC, - ERIC = 0: This bit is set only after the Rx DMA has completely filled up a receive buffer with packet data. - ERIC = 1: This bit is set after every burst transfer of data from the Rx DMA to the buffer. The setting of RI bit automatically clears this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Receive Interrupt status not detected
  - `1b` Early Receive Interrupt status detected
- **[10] ETI** - Early Transmit Interrupt. This bit when set indicates that the TxDMA has completed the transfer of packet data to the MTL TXFIFO memory. In configurations supporting ERIC: - ETIC = 0: This bit is set only after the Tx DMA has
transferred a complete packet to MTL. - ETIC = 1: This bit is set after completion of (partial) packet data transfer from buffers in the Transmit descriptor in which IOC = 1. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Transmit Interrupt status not detected
  - `1b` Early Transmit Interrupt status detected
- **[9] RWT** - Receive Watchdog Timeout. This bit is asserted when a packet with length greater than 2,048 bytes (10,240 bytes when Jumbo Packet mode is enabled) is received.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Watchdog Timeout status not detected
  - `1b` Receive Watchdog Timeout status detected
- **[8] RPS** - Receive Process Stopped. This bit is asserted when the Rx process enters the Stopped state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Process Stopped status not detected
  - `1b` Receive Process Stopped status detected
- **[7] RBU** - Receive Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Receive list, and the DMA cannot acquire it. The Rx process is suspended. To resume processing Rx descriptors, the application should change the ownership of the descriptor and issue a Receive Poll Demand command. If this command is not issued, the Rx process resumes when the next recognized incoming packet is received. In ring mode, the application should advance the Receive Descriptor Tail Pointer register of a channel. This bit is set only when the DMA owns the previous Rx descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Buffer Unavailable status not detected
  - `1b` Receive Buffer Unavailable status detected
- **[6] RIThisof** - Receive Interrupt. bit indicates that the packet reception is complete. When packet reception is complete, Bit 31 RDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. The reception remains in the Running state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Interrupt status not detected
  - `1b` Receive Interrupt status detected
- **[2] TBU** - Transmit Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Transmit list, and the DMA cannot acquire it. Transmission is suspended. The TPS0 field of the DMA_Debug_Status0 register explains the Transmit Process state transitions. To resume processing the Transmit descriptors, the application should do the following: - Change the ownership of the descriptor by setting Bit 31 of TDES3. - Issue a Transmit Poll Demand command. For ring mode, the application should advance the Transmit Descriptor Tail Pointer register of a channel. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Buffer Unavailable status not detected
  - `1b` Transmit Buffer Unavailable status detected
- **[1] TPS** - Transmit Process Stopped. This bit is set when the transmission is stopped. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Process Stopped status not detected
  - `1b` Transmit Process Stopped status detected
- **[0] TI** - Transmit Interrupt. This bit indicates that the packet transmission is complete. When transmission is complete, Bit 31 of TDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Interrupt status not detected
  - `1b` Transmit Interrupt status detected

#### DMA_CH1_Miss_Frame_Cnt - DMA Channel 1 Miss Frame Counter  <sub>(§76.17.375, PDF p.4571)</sub>
- Offset: `11E4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH1_Miss_Frame_ 11E4h ; Cnt

This register has the number of packet counter that got dropped by the DMA either due to Bus Error or due to programming RPF field in DMA_CH${i}_Rx_Control register.

- **[15] MFCO** - Overflow status of the MFC Counter. When this bit is set then the MFC counter does not get incremented further. The bit gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Miss Frame Counter overflow not occurred
  - `1b` Miss Frame Counter overflow occurred
- **[10:0] MFC** - Dropped Packet Counters. This counter indicates the number of packet counters that are dropped by the DMA either because of bus error or because of programing RPF field in DMA_CH${i}_Rx_Control register. The counter gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### DMA_CH1_RX_ERI_Cnt - DMA Channel 1 Rx ERI Count  <sub>(§76.17.377, PDF p.4573)</sub>
- Offset: `11ECh` | Width: 32 | Access: R | Reset: `0000_0000h`

The DMA_CH(#i)_RX_ERI_Cnt registers provides the count of the number of times ERI was asserted.

- **[11:0] ECNT** - ERI Counter. When ERIC bit of DMA_CH(#i)_RX_Control register is set, this counter increments for burst transfer completed by the Rx DMA from the start of packet transfer. This counter is reset at the start of new packet.

#### DMA_CH2_Control - DMA Channel 2 Control  <sub>(§76.17.378, PDF p.4574)</sub>
- Offset: `1200h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Control register specifies the MSS value for segmentation, length to skip between two descriptors, and also the features such as header splitting and 8xPBL mode.

- **[24] SPH** - Split Headers. When this bit is set, the DMA splits the header and payload in the Receive path. The DMA writes the header to the Buffer Address1 of RDES0. The DMA writes the payload to the buffer to which the Buffer Address2 is pointing. The software must ensure that the header fits into the Receive buffers. If the header length exceeds the receive buffer size, the DMA does not split the header and payload. This bit is available only if Enable Split Header Structure option is selected.
  - `0b` Split Headers feature is disabled
  - `1b` Split Headers feature is enabled
- **[20:18] DSLThisto** - Descriptor Skip Length. bit specifies the Word, Dword, or Lword number (depending on the 32-bit, 64-bit, or 128-bit bus) skip between two unchained descriptors. The address skipping starts from the end of the current descriptor to the start of the next descriptor. When the DSL value is equal to zero, the DMA takes the descriptor table as contiguous.
- **[16] PBLx8** - 8xPBL mode. When this bit is set, the PBL value programmed in Bits[21:16] in DMA_CH(#i)_Tx_Control and Bits[21:16] in DMA_CH(#i)_Rx_Control is multiplied by eight times. Therefore, the DMA transfers the data in 8, 16, 32, 64, 128, and 256 beats depending on the PBL value.
  - `0b` 8xPBL mode is disabled
  - `1b` 8xPBL mode is enabled

#### DMA_CH2_Tx_Control - DMA Channel 2 Tx Control  <sub>(§76.17.379, PDF p.4575)</sub>
- Offset: `1204h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Transmit Control register controls the Tx features such as PBL, TCP segmentation, and Tx Channel weights.

- **[30:29] TFSEL** - TBS Fetch Select. Select bits for one of the four DMA_TBS_CTRL register fields (FTOS,FGSN,FTOV) for the channel Values: - 2'b00: DMA_TBS_CTRL0 - 2'b01: DMA_TBS_CTRL1 - 2'b10: DMA_TBS_CTRL2 - 2'b11: DMA_TBS_CTRL3 (Reserved if DWC_EQOS_NUM_DMA_TX_CH=3)
- **[28] EDSE** - Enhanced Descriptor Enable. When this bit is set, the corresponding channel uses Enhanced Descriptors that are 32 Bytes for both Normal and Context Descriptors. When reset, the corresponding channel uses the descriptors that are 16 Bytes.
  - `0b` Enhanced Descriptor is disabled
  - `1b` Enhanced Descriptor is enabled
- **[22] ETIC** - Early Transmit Interrupt Control. When this bit is set, Early Transmit Interrupt (ETI) status is set after completion of transfer of data from buffers of a transmit descriptor in which IOC bit (TDES2[31]) is set. When this bit is reset, ETI is set only after a complete packet is transferred to the MTL TX FIFO memory.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[21:16] TxPBL** - Transmit Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in DMA_CH0_Control register. 2. Set the TxPBL. Note: The maximum value of TxPBL must be less than or equal to half the Tx Queue size (TQS field of MTL_TxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Tx Queue has space to store at least another Tx PBL worth of data while the MTL Tx Queue Controller is transferring data to MAC. For example, in 64-bit data width configurations the total locations in Tx Queue of size 512 bytes is 64, TxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[4] OSF** - Operate on Second Packet. When this bit is set, it instructs the DMA to process the second packet of the Transmit data even before the status for the first packet is obtained.
  - `0b` Operate on Second Packet disabled
  - `1b` Operate on Second Packet enabled
- **[3:1] TCW** - Transmit Channel Weight. This field indicates the weight assigned to the corresponding Transmit channel. When reset is complete, this field is set to 0 for all channels by default, resulting in equal weights to all channels.
- **[0] ST** - Start or Stop Transmission Command. When this bit is set, transmission is placed in the Running state. The DMA checks the Transmit list at the current position for a packet to be transmitted. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the base address of the Transmit list set by the DMA_CH0_TxDesc_List_Address register. - The position at which the transmission was previously stopped If the DMA does not own the current descriptor, the transmission enters the Suspended state and the TBU bit of the DMA_CH0_Status register is set. The Start Transmission command is effective only when the transmission is stopped. If the command is issued before setting the DMA_CH0_TxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the transmission process is placed in the Stopped state after completing the transmission of the current packet. The Next Descriptor position in the Transmit list is saved, and it becomes the current position when the transmission is restarted. To change the list address, you need to program DMA_CH0_TxDesc_List_Address register with a new value when this bit is reset. The new value is
considered when this bit is set again. The stop transmission command is effective only when the transmission of the current packet is complete or the transmission is in the Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Transmission Command
  - `1b` Start Transmission Command

#### DMA_CH2_Rx_Control - DMA Channel 2 Rx Control  <sub>(§76.17.380, PDF p.4578)</sub>
- Offset: `1208h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The DMA Channeli Receive Control register controls the Rx features such as PBL, buffer size, and extended status.

- **[31] RPF** - Rx Packet Flush.. - 1: DWC_ether_qos automatically flushes the packet from the Rx Queues destined to this DMA Rx Channel, when it is stopped. When this bit remains set and the DMA is re-started by the software driver, the packets residing in the Rx Queues that were received when this RxDMA was stopped, are flushed out. The packets that are received by the MAC after the RxDMA is re-started are routed to the RxDMA. The flushing is done on the Read side of the Rx Queue. - 0: DWC_ether_qos does not flush the packet in
the Rx Queue destined to this RxDMA Channel when it is in STOP state. This might cause head-of-line blocking in the corresponding RxQueue. Note: The stopping of packet flow from a Rx DMA Channel to the application by setting RPF works only when there is one-to-one mapping of Rx Queue to Rx DMA channels. In Dynamic mapping mode, setting RPF bit in any DMA_CH(#i)_Rx_Control register might flush packets from unintended Rx Queues which are destined to the stopped Rx DMA Channel.
  - `0b` Rx Packet Flush is disabled
  - `1b` Rx Packet Flush is enabled
- **[22] ERIC** - Early Receive Interrupt Control. When this bit is set, Early Receive Interrupt (ERI) status is set after the completion of every burst transfer of data from the Rx DMA to the buffer. When this bit is reset, ERI is set only after a complete buffer is filled up by the RxDMA.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[21:16] RxPBL** - Receive Programmable Burst Length. These bits indicate the maximum number of beats to be transferred in one DMA block data transfer. The DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set the 8xPBL mode in the DMA_CH0_Control register. 2. Set the RxPBL. Note: The maximum value of RxPBL must be less than or equal to half the Rx Queue size (RQS field of MTL_RxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the Rx Queue has space to store at least another Rx PBL worth of data while the Rx DMA is transferring a block of data. For example, in 64-bit data width configurations the total locations in Rx Queue of size 512 bytes is 64, so RxPBL and 8xPBL needs to be programmed to less than or equal to 32.
- **[14:4] RBSZ_13_y** - Receive Buffer size High. RBSZ[13:0] is split into two fields higher RBSZ_13_y and lower RBSZ_x_0. The RBSZ[13:0] field indicates the size of the Rx buffers specified in bytes. The maximum buffer size is limited to 16K bytes. The buffer size is applicable to payload buffers when split headers are enabled. Note: The buffer size must be a multiple of 4, 8, or 16 depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively).
This is required even if the value of buffer address pointer is not aligned to data bus width. Hence the lower RBSZ_x_0 bits are read-only and the value is considered as all-zero. Thus the RBSZ_13_y indicates the buffer size in terms of locations (with the width same as bus-width).
- **[3:1] RBSZ_x_0** - Receive Buffer size Low. RBSZ[13:0] is split into two fields RBSZ_13_y and RBSZ_x_0. The RBSZ_x_0 is the lower field whose width is based on data bus width of the configuration. This field is of width 2, 3, or 4 bits for 32-bit, 64-bit, or 128-bit data bus width respectively. This field is read-only (RO).
- **[0] SR** - Start or Stop Receive. When this bit is set, the DMA tries to acquire the descriptor from the Receive list and processes the incoming packets. The DMA tries to acquire descriptor from either of the following positions: - The current position in the list This is the address set by the DMA_CH0_RxDesc_List_Address register. - The position at which the Rx process was previously stopped If the DMA does not own the current descriptor, the reception is suspended and the RBU bit of the DMA_CH0_Status register is set. The Start Receive command is effective only when the reception is stopped. If the command is issued before setting the DMA_CH0_RxDesc_List_Address register, the DMA behavior is unpredictable. When this bit is reset, the Rx DMA operation is stopped after the transfer of the current packet. The next descriptor position in the Receive list is saved, and it becomes the current position after the Rx process is restarted. The Stop Receive command is effective only when the Rx process is in the Running (waiting for Rx packet) or Suspended state.
NOTE: This field is not testable by an automated register test.
  - `0b` Stop Receive
  - `1b` Start Receive

#### DMA_CH2_TxDesc_List_Address - DMA Channel 2 Tx Descriptor List Address  <sub>(§76.17.381, PDF p.4580)</sub>
- Offset: `1214h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_TxDesc_List_ 1214h ; Address

The Channeli Tx Descriptor List Address register points the DMA to the start of Transmit descriptor list. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LSB to low. You can write to this register only when the Tx DMA has stopped, that is, the ST bit is set to zero in DMA_CH0_Tx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the ST bit to 1, the DMA takes the newly-programmed descriptor base address. If this register is not changed when the ST bit is set to 0, the DMA takes the descriptor address where it was stopped earlier.

- **[31:3] TDESLA** - Start of Transmit List. This field contains the base address of the first descriptor in the Transmit descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH2_RxDesc_List_Address - DMA Channel 2 Rx Descriptor List Address  <sub>(§76.17.382, PDF p.4581)</sub>
- Offset: `121Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_RxDesc_List | 121Ch ; _Address

The Channeli Rx Descriptor List Address register points the DMA to the start of Receive descriptor list. This register points to the start of the Receive Descriptor List. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA internally converts it to bus width aligned address by making the corresponding LS bits low. Writing to this register is permitted only when reception is stopped. When stopped, this register must be written to before the receive Start command is given. You can write to this register only when Rx DMA has stopped, that is, SR bit is set to zero in DMA_CH0_Rx_Control register. When stopped, this register can be written with a new descriptor list address. When you set the SR bit to 1, the DMA takes the newly programmed descriptor base address.

- **[31:3] RDESLA** - Start of Receive List. This field contains the base address of the first descriptor in the Rx Descriptor list. The DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration
NOTE: This field is not testable by an automated register test.

#### DMA_CH2_TxDesc_Tail_Pointer - DMA Channel 2 Tx Descriptor Tail Pointer  <sub>(§76.17.383, PDF p.4582)</sub>
- Offset: `1220h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_TxDesc_Tail_ 1220h ; Pointer

The Channeli Tx Descriptor Tail Pointer register points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] TDTP** - Transmit Descriptor Tail Pointer. This field contains the tail pointer for the Tx descriptor ring. The software writes the tail pointer to add more descriptors to the Tx channel. The hardware tries to transmit all packets referenced by the descriptors between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH2_RxDesc_Tail_Pointer - DMA Channel 2 Rx Descriptor Tail Pointer  <sub>(§76.17.384, PDF p.4583)</sub>
- Offset: `1228h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_RxDesc_Tail | 1228h ; _Pointer

The Channeli Rx Descriptor Tail Pointer Points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:3] RDTP** - Receive Descriptor Tail Pointer. This field contains the tail pointer for the Rx descriptor ring. The software writes the tail pointer to add more descriptors to the Rx channel. The hardware tries to write all received packets to the descriptors referenced between the head and the tail pointer registers. The width of this field depends on the configuration: - 31:2 for 32-bit configuration - 31:3 for 64-bit configuration - 31:4 for 128-bit configuration

#### DMA_CH2_TxDesc_Ring_Length - DMA Channel 2 Tx Descriptor Ring Length  <sub>(§76.17.385, PDF p.4584)</sub>
- Offset: `122Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_TxDesc_Ring 122Ch ; _Length

The Tx Descriptor Ring Length register contains the length of the Transmit descriptor ring.

- **[9:0] TDRL** - Transmit Descriptor Ring Length. Transmit Descriptor Ring Length. This field sets the maximum number of Tx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. NXP recommends a minimum ring descriptor length of 4. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH2_Rx_Control2 - DMA Channel 2 Rx Control 2  <sub>(§76.17.386, PDF p.4585)</sub>
- Offset: `1230h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Channeli Receive Control register controls the Rx features such as Rx Descriptor Ring Length and Alternate Rx Buffer Size.

- **[23:17] ARBS** - Alternate Receive Buffer Size. Indicates size in bytes for Buffer 1 when ARBS is programmed to a non-zero value (when split header feature is not enabled). When split header feature is enabled, ARBS indicates the buffer size for header data. The maximum alternate buffer is limited to 1020, 1016 or 1008-bytes depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). When ARBS=0, Rx Buffer1 and Rx Buffer2 sizes are based on RBSZ field of DMA_CH(#i)_Rx_Control. Width of ARBS field is 8, 7 or 6-bits depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively)
- **[9:0] RDRL** - Receive Descriptor Ring Length. This register sets the maximum number of Rx descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. For example, You can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. If you want to have 10 descriptors, program it to a value of 0x9.

#### DMA_CH2_Interrupt_Enable - DMA Channel 2 Interrupt Enable  <sub>(§76.17.387, PDF p.4586)</sub>
- Offset: `1234h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_Interrupt_Ena 1234h ; ble

The Channeli Interrupt Enable register enables the interrupts reported by the Status register.

- **[15] NIE** - Normal Interrupt Summary Enable. When this bit is set, the normal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt When this bit is reset, the normal interrupt summary is disabled.
  - `0b` Normal Interrupt Summary is disabled
  - `1b` Normal Interrupt Summary is enabled
- **[14] AIE** - Abnormal Interrupt Summary Enable. When this bit is set, the abnormal interrupt summary is enabled. This bit enables the following interrupts in the DMA_CH0_Status register: - Bit 1: Transmit Process Stopped - Bit 7: Rx Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 9: Receive Watchdog Timeout - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error When this bit is reset, the abnormal interrupt summary is disabled.
  - `0b` Abnormal Interrupt Summary is disabled
  - `1b` Abnormal Interrupt Summary is enabled
- **[13] CDEE** - Context Descriptor Error Enable. When this bit is set along with the AIE bit, the Descriptor error interrupt is enabled. When this bit is reset, the Descriptor error interrupt is disabled.
  - `0b` Context Descriptor Error is disabled
  - `1b` Context Descriptor Error is enabled
- **[12] FBEE** - Fatal Bus Error Enable. When this bit is set along with the AIE bit, the Fatal Bus error interrupt is enabled. When this bit is reset, the Fatal Bus Error error interrupt is disabled.
  - `0b` Fatal Bus Error is disabled
  - `1b` Fatal Bus Error is enabled
- **[11] ERIE** - Early Receive Interrupt Enable. When this bit is set along with the NIE bit, the Early Receive interrupt is enabled. When this bit is reset, the Early Receive interrupt is disabled.
  - `0b` Early Receive Interrupt is disabled
  - `1b` Early Receive Interrupt is enabled
- **[10] ETIE** - Early Transmit Interrupt Enable. When this bit is set along with the AIE bit, the Early Transmit interrupt is enabled. When this bit is reset, the Early Transmit interrupt is disabled.
  - `0b` Early Transmit Interrupt is disabled
  - `1b` Early Transmit Interrupt is enabled
- **[9] RWTE** - Receive Watchdog Timeout Enable. When this bit is set along with the AIE bit, the Receive Watchdog Timeout interrupt is enabled. When this bit is reset, the Receive Watchdog Timeout interrupt is disabled.
  - `0b` Receive Watchdog Timeout is disabled
  - `1b` Receive Watchdog Timeout is enabled
- **[8] RSE** - Receive Stopped Enable. When this bit is set along with the AIE bit, the Receive Stopped Interrupt is enabled. When this bit is reset, the Receive Stopped interrupt is disabled.
  - `0b` Receive Stopped is disabled
  - `1b` Receive Stopped is enabled
- **[7] RBUE** - Receive Buffer Unavailable Enable. When this bit is set along with the AIE bit, the Receive Buffer Unavailable interrupt is enabled. When this bit is reset, the Receive Buffer Unavailable interrupt is disabled.
  - `0b` Receive Buffer Unavailable is disabled
  - `1b` Receive Buffer Unavailable is enabled
- **[6] RIE** - Receive Interrupt Enable. When this bit is set along with the NIE bit, the Receive Interrupt is enabled. When this bit is reset, the Receive Interrupt is disabled.
  - `0b` Receive Interrupt is disabled
  - `1b` Receive Interrupt is enabled
- **[2] TBUE** - Transmit Buffer Unavailable Enable. When this bit is set along with the NIE bit, the Transmit Buffer Unavailable interrupt is enabled. When this bit is reset, the Transmit Buffer Unavailable interrupt is disabled.
  - `0b` Transmit Buffer Unavailable is disabled
  - `1b` Transmit Buffer Unavailable is enabled
- **[1] TXSE** - Transmit Stopped Enable. When this bit is set along with the AIE bit, the Transmission Stopped interrupt is enabled. When this bit is reset, the Transmission Stopped interrupt is disabled.
  - `0b` Transmit Stopped is disabled
  - `1b` Transmit Stopped is enabled
- **[0] TIE** - Transmit Interrupt Enable. When this bit is set along with the NIE bit, the Transmit Interrupt is enabled. When this bit is reset, the Transmit Interrupt is disabled.
  - `0b` Transmit Interrupt is disabled
  - `1b` Transmit Interrupt is enabled

#### DMA_CH2_Rx_Interrupt_Watchdog_Timer - DMA Channel 2 Rx Interrupt Watchdog Timer  <sub>(§76.17.388, PDF p.4589)</sub>
- Offset: `1238h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH2_Rx_Interrupt_ 1238h ; Watchdog_Timer

The Receive Interrupt Watchdog Timer register indicates the watchdog timeout for Receive Interrupt (RI) from the DMA. When this register is written with a non-zero value, it enables the watchdog timer for the RI bit of the DMA_CHi_Status register.

- **[17:16] RWTU** - Receive Interrupt Watchdog Timer Count Units. This fields indicates the number of system clock cycles corresponding to one unit in RWT field. - 2'b00:
  - `256` 2'b01: 512 - 2'b10: 1024 - 2'b11: 2048 For example, when RWT=2 and RWTU=1, the watchdog timer is set for 2*512=1024 system clock cycles.
NOTE: This field is not testable by an automated register test.
- **[7:0] RWT** - Receive Interrupt Watchdog Timer Count. This field indicates the number of system clock cycles, multiplied by factor indicated in RWTU field, for which the watchdog timer is set. The watchdog timer is triggered with the programmed value after the Rx DMA completes the transfer of a packet for which the RI bit is not set in the DMA_CH(#i)_Status register, because of the setting of Interrupt Enable bit in the corresponding descriptor RDES3[30]. When the watchdog timer runs out, the RI bit is set and the timer is stopped. The watchdog timer is reset when the RI bit is set high because of automatic setting of RI as per the Interrupt Enable bit RDES3[30] of any received packet.
NOTE: This field is not testable by an automated register test.

#### DMA_CH2_Slot_Function_Control_Status - DMA Channel 2 Slot Function Control Status  <sub>(§76.17.389, PDF p.4591)</sub>
- Offset: `123Ch` | Width: 32 | Access: RW | Reset: `0000_07C0h`
- Offset table: DMA_CH2_Slot_Functio | 123Ch ; n_Control_Status

The Slot Function Control and Status register contains the control bits for slot function and the status for Transmit path.

- **[19:16] RSN** - Reference Slot Number. This field gives the current value of the reference slot number in the DMA. It is used for slot comparison.
NOTE: This field is not testable by an automated register test.
- **[15:4] SIV** - Slot Interval Value. This field controls the period of the slot interval in which the TxDMA fetches the scheduled packets. A value of 0 specifies the slot interval of 1 us while the maximum value 4095 specifies the slot interval of 4096us. The default/reset value is 0x07C which corresponds to slot interval of 125us
- **[1] ASC** - Advance Slot Check. When set, this bit enables the DMA to fetch the data from the buffer when the slot number (SLOTNUM) programmed in the Tx descriptor is - equal to the reference slot number given in the RSN field or - ahead of the reference slot number by up to two slots This bit is applicable only when the ESC bit is set.
  - `0b` Advance Slot Check is disabled
  - `1b` Advance Slot Check is enabled
- **[0] ESC** - Enable Slot Comparison. When set, this bit enables the checking of the slot numbers programmed in the Tx descriptor with the current reference given in the RSN field. The DMA fetches the data from the corresponding buffer only when the slot number is - equal to the reference slot number or - ahead of the reference slot number by one slot When reset, this bit disables the checking of the slot numbers. The DMA fetches the data immediately after the descriptor is processed. Note: The UFO (UDP Fragmentation over IPv4)/TSO/USO should not be enabled along with TBS/AVB Slot number check. The UFO/TSO/USO involves multiple packets/segments/fragments transmission for single packet received from application and the slot number check are applicable for fetching of only first segment/fragment. As a result it might be difficult for software to specify slot number for subsequent packets.
  - `0b` Slot Comparison is disabled
  - `1b` Slot Comparison is enabled

- **DMA_CH2_Current_App_TxDesc** @`1244h` (§76.17.390, p.4592) DMA Channel 2 Current Application Transmit Descriptor - [31:0] `CURTDESAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH2_Current_App_RxDesc** @`124Ch` (§76.17.391, p.4593) DMA Channel 2 Current Application Receive Descriptor - [31:0] `CURRDESAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
- **DMA_CH2_Current_App_TxBuffer** @`1254h` (§76.17.392, p.4594) DMA Channel 2 Current Application Transmit Buffer - [31:0] `CURTBUFAPTR`: The DMA updates this pointer during Tx operation. This pointer is cleared on reset.
- **DMA_CH2_Current_App_RxBuffer** @`125Ch` (§76.17.393, p.4594) DMA Channel 2 Current Application Receive Buffer - [31:0] `CURRBUFAPTR`: The DMA updates this pointer during Rx operation. This pointer is cleared on reset.
#### DMA_CH2_Status - DMA Channel 2 Status  <sub>(§76.17.394, PDF p.4595)</sub>
- Offset: `1260h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The software driver (application) reads the Status register during interrupt service routine or polling to determine the status of the DMA. Note: The number of DMA_CH(#i)_Status register in the configuration is the higher of number of Rx DMA Channels and Tx DMA Channels.

- **[21:19] REB** - Rx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 21 -- 1'b1: Error during data transfer by Rx DMA -- 1'b0: No Error during data transfer by Rx DMA - Bit 20 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 19 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[18:16] TEB** - Tx DMA Error Bits. This field indicates the type of error that caused a Bus Error. For example, error response on the AHB or AXI interface. - Bit 18 -- 1'b1: Error during data transfer by Tx DMA -- 1'b0: No Error during data transfer by Tx DMA - Bit 17 -- 1'b1: Error during descriptor access -- 1'b0: Error during data buffer access - Bit 16 -- 1'b1: Error during read transfer -- 1'b0: Error during write transfer This field is valid only when the FBE bit is set. This field does not generate an interrupt.
NOTE: This field is not testable by an automated register test.
- **[15] NIS** - Normal Interrupt Summary. Normal Interrupt Summary bit value is the logical OR of the following bits when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 0: Transmit Interrupt - Bit 2: Transmit Buffer Unavailable - Bit 6: Receive Interrupt - Bit 11: Early Receive Interrupt Only unmasked bits (interrupts for which interrupt enable is set in DMA_CH0_Interrupt_Enable register) affect the Normal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit which causes NIS to be set is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Normal Interrupt Summary status not detected
  - `1b` Normal Interrupt Summary status detected
- **[14] AIS** - Abnormal Interrupt Summary. Abnormal Interrupt Summary bit value is the logical OR of the following when the corresponding interrupt bits are enabled in the DMA_CH0_Interrupt_Enable register: - Bit 1: Transmit Process Stopped - Bit 7: Receive Buffer Unavailable - Bit 8: Receive Process Stopped - Bit 10: Early Transmit Interrupt - Bit 12: Fatal Bus Error - Bit 13: Context Descriptor Error Only unmasked bits affect the Abnormal Interrupt Summary bit. This is a sticky bit. You must clear this bit (by writing 1 to this bit) each time a corresponding bit, which causes AIS to be set, is cleared. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Abnormal Interrupt Summary status not detected
  - `1b` Abnormal Interrupt Summary status detected
- **[13] CDE** - Context Descriptor Error. This bit indicates that the DMA Tx/Rx engine received a descriptor error, which indicates invalid context in the middle of packet flow ( intermediate descriptor) or all one's descriptor in Tx case and on Rx side it indicates DMA has read a descriptor with either of the buffer address as ones which is considered to be invalid. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Context Descriptor Error status not detected
  - `1b` Context Descriptor Error status detected
- **[12] FBE** - Fatal Bus Error. This bit indicates that a bus error occurred (as described in the EB field). When this bit is set, the corresponding DMA channel engine disables all bus accesses. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Fatal Bus Error status not detected
  - `1b` Fatal Bus Error status detected
- **[11] ERI** - Early Receive Interrupt. This bit when set indicates that the RxDMA has completed the transfer of packet data to the memory. In configurations supporting ERIC, - ERIC = 0: This bit is set only after the Rx DMA has completely filled up a receive buffer with packet data. - ERIC = 1: This bit is set after every burst transfer of data from the Rx DMA to the buffer. The setting of RI bit automatically clears this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Receive Interrupt status not detected
  - `1b` Early Receive Interrupt status detected
- **[10] ETI** - Early Transmit Interrupt. This bit when set indicates that the TxDMA has completed the transfer of packet data to the MTL TXFIFO memory. In configurations supporting ERIC: - ETIC = 0: This bit is set only after the Tx DMA has
transferred a complete packet to MTL. - ETIC = 1: This bit is set after completion of (partial) packet data transfer from buffers in the Transmit descriptor in which IOC = 1. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Early Transmit Interrupt status not detected
  - `1b` Early Transmit Interrupt status detected
- **[9] RWT** - Receive Watchdog Timeout. This bit is asserted when a packet with length greater than 2,048 bytes (10,240 bytes when Jumbo Packet mode is enabled) is received.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Watchdog Timeout status not detected
  - `1b` Receive Watchdog Timeout status detected
- **[8] RPS** - Receive Process Stopped. This bit is asserted when the Rx process enters the Stopped state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Process Stopped status not detected
  - `1b` Receive Process Stopped status detected
- **[7] RBU** - Receive Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Receive list, and the DMA cannot acquire it. The Rx process is suspended. To resume processing Rx descriptors, the application should change the ownership of the descriptor and issue a Receive Poll Demand command. If this command is not issued, the Rx process resumes when the next recognized incoming packet is received. In ring mode, the application should advance the Receive Descriptor Tail Pointer register of a channel. This bit is set only when the DMA owns the previous Rx descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Buffer Unavailable status not detected
  - `1b` Receive Buffer Unavailable status detected
- **[6] RIThisof** - Receive Interrupt. bit indicates that the packet reception is complete. When packet reception is complete, Bit 31 RDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. The reception remains in the Running state. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Receive Interrupt status not detected
  - `1b` Receive Interrupt status detected
- **[2] TBU** - Transmit Buffer Unavailable. This bit indicates that the application owns the next descriptor in the Transmit list, and the DMA cannot acquire it. Transmission is suspended. The TPS0 field of the DMA_Debug_Status0 register explains the Transmit Process state transitions. To resume processing the Transmit descriptors, the application should do the following: - Change the ownership of the descriptor by setting Bit 31 of TDES3. - Issue a Transmit Poll Demand command. For ring mode, the application should advance the Transmit Descriptor Tail Pointer register of a channel. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Buffer Unavailable status not detected
  - `1b` Transmit Buffer Unavailable status detected
- **[1] TPS** - Transmit Process Stopped. This bit is set when the transmission is stopped. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Process Stopped status not detected
  - `1b` Transmit Process Stopped status detected
- **[0] TI** - Transmit Interrupt. This bit indicates that the packet transmission is complete. When transmission is complete, Bit 31 of TDES3 is reset in the last descriptor, and the specific packet status information is updated in the descriptor. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Transmit Interrupt status not detected
  - `1b` Transmit Interrupt status detected

#### DMA_CH2_Miss_Frame_Cnt - DMA Channel 2 Miss Frame Count  <sub>(§76.17.395, PDF p.4600)</sub>
- Offset: `1264h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH2_Miss_Frame_ 1264h ; Cnt

This register has the number of packet counter that got dropped by the DMA either due to Bus Error or due to programming RPF field in DMA_CH${i}_Rx_Control register.

- **[15] MFCO** - Overflow status of the MFC Counter. When this bit is set then the MFC counter does not get incremented further. The bit gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Miss Frame Counter overflow not occurred
  - `1b` Miss Frame Counter overflow occurred
- **[10:0] MFC** - Dropped Packet Counters. This counter indicates the number of packet counters that are dropped by the DMA either because of bus error or because of programing RPF field in DMA_CH${i}_Rx_Control register. The counter gets cleared when this register is read. Access restriction applies. Clears on read. Self-set to 1 on internal event.

#### DMA_CH2_RX_ERI_Cnt - DMA Channel 2 Rx ERI Count  <sub>(§76.17.397, PDF p.4602)</sub>
- Offset: `126Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

The DMA_CH(#i)_RX_ERI_Cnt registers provides the count of the number of times ERI was asserted.

- **[11:0] ECNT** - ERI Counter. When ERIC bit of DMA_CH(#i)_RX_Control register is set, this counter increments for burst transfer completed by the Rx DMA from the start of packet transfer. This counter is reset at the start of new packet.
