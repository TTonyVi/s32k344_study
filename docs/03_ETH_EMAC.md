# S32K3xx - Ethernet MAC (EMAC, 10/100 Mbps class)

> Source: **S32K3xx Reference Manual, Rev. 11, 2025-07-11** (NXP), PDF pages 3288-3877, chapter 75.
> Auto-extracted for driver development. Section numbers (`§`) and `PDF p.N` match the manual so you can open the original for figures/diagrams (figures are NOT extracted).

## 75.1 Chip-specific EMAC information  <sub>(PDF p.3288)</sub>

### 75.1.1 EMAC instance and configuration  <sub>(PDF p.3288)</sub>

This chip supports up to 1 instance of EMAC IP.

**Table 549. EMAC instance**

```text
Instance   S32K322/S32K342/S32K341/S32K314/   S32K310/S32K311/S32K312/S32K358/
                               S32K324/S32K344   S32K356/S32K348/S32K338/S32K328/
                                                                                          S32K388/S32K389

EMAC   Yes   No
```

NOTE
- DWC_EQOS refer to the Synopsys Ethernet MAC IP.

- EMAC receives only octet aligned preamble.

- The description for some EMAC registers include references to configurations of the Synopsis Ethernet MAC IP. Refer to MAC_HW_Feature registers for the specific features available in this chip.

- EMAC operates only in Clock options A and B, since the module clock becomes lower than the protocol clock (RMII/MII clocks) in other modes.

Following key features are supported:
- This chip supports only MII/RMII interfaces
- 4 bit MII interface operating at 2.5/25/50Mhz, MII can run at 10/100/200 Mbps.
- 2 bit RMII interface operating at 50Mhz, RMII can run at 10/100Mbps
- 4 bit MII-Lite interface operating at 2.5/25Mhz
- 4 PPS are supported using DMA trigger
- 200Mbps data rate is supported on Ethernet MII interface
- MTL Receive FIFO size 8192bytes
- MTL Transmit FIFO size 8192bytes

NOTE The DMA referred within EMAC chapter refers to the internal EMAC DMA engine and not the device AXBS master DMA.

NOTE Register access beyond 8k address space is not supported and will generate a transfer error.

NOTE Always use store and forward mode if possible. In cut through mode, if multiple masters are active then there is chance (even in round robin arbitration mode) that EMAC DMA may starve for data resulting in insufficient data in TX FIFO leading to Tx underflow. To avoid this, increase MTL_TxQ0_Operation_Mode[TTC] value as needed.

The following diagram depicts EMAC-Memory interfaces

The table below provides the information on the specific configuration utilized for the S32K344/S32K324/S32K314 and S32K342/ S32K322/S32K341 devices.

**Table 550. Specific configuration information**

Application Interface

```text
                                          Application interface configuration   EQOS-AHB

                                          Data width   32

                                          Endian mode   Little Endian

                                          Address width   32

                                          CSR interfcae   APB3 interface
```

General feature

```text
                                          Mode of operation   10/100

                                          Enable double VLAN processing   Yes

                                          Enable Que/channel based VLAN tag   Yes
                                          inertion on Tx

                                          Enable SA and VLAN insertion on Tx   Enabled by default
```

Buffer managemnet

```text
                                          MTL Receive FIFO size in bytes   8192

                                          MTL Receive FIFO size in bytes   8192

                                          Enable debug memory access   Yes

                                          Use single port memory   Yes
```

PHY interface

```text
                                          Enable RGMII, RMII only   Enable RMII, MII default

                                          Enabled single phy interface   No

                                          Enable MDIO interface   Yes
```

Filtering

```text
                                          Enable Additional 1-31 MAC   2
                                          address registers

                                          Enable Address Filter Hash Table   Yes

                                          Hash Table Size   64

                                          Enable VLAN Hash table based filtering   Yes

                                          Extended Rx VLAN Filter Enable   Yes

                                          Number of VLAN tag Filters   4

                                          Enable Layer3 and Layer4 Packet Filter   Yes

                                          Number of layer3 and Layer 4   4
                                          packet filters
```

**Table 550. Specific configuration information (continued)**

```text
                                           Enable Flexible Programmable   Yes
                                           Receive Parser

                                           Maximum Packet Header Size   128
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

                                           Add IEEE 1588 Auxilary snapshot   No

                                           Enable Flexible Pulse Per   Yes
                                           Seconds Output

                                           Number of pulse per Second outputs   4

                                           Enable PTP Timestamp offload feature   No
```

Enable One Step timestamp for PTP over No UDP/IP feature

```text
Enable One Step timestamp feature   Yes
```

Multiple queue support

```text
                                           Number of transmit Queue   2

                                           Number of receive Queue   2

                                           Enable data center Bridging   No

                                           Enable Audo Video Bridging   Yes

                                           Enable support for AV in Tx queue 1   No

                                           Number of DMA Channel on the   2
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

**Table 550. Specific configuration information (continued)**

```text
Enable time based Scheduling   Yes
```

TCP/IP offloading features

Enable receive TCP/IP Checksum Check Enabled by default

```text
Enable transmit TCP/IP   Enabled by default
Checksum offload
```

Enable support for Tx COE in Tx queue 0 Yes

Enable support for Tx COE in Tx queue 1 No

Enable TCP Segmentation offloading for No TCP/IP

```text
                                           Enable Split Header Feature   No

                                           Enable IPv4 ARP offload   No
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

### 75.1.2 Impact of MAC flush commands on MAC_PPSx_Target_Time_Seconds register  <sub>(PDF p.3291)</sub>

If the software discards the media clock generation request by configuring the PPSCTRL_PPSCMD (or PPSCMD#i) field of MAC_PPS_Control register to 0, the MAC does not flush the captured presentation time, i.e., the MAC_PPSx_Target_Time_Seconds register contents don't get changed.

## 75.2 Overview  <sub>(PDF p.3291)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. EMAC:
- Supports the 10/100 Mbps application in compliance with IEEE802.3-2015 specifications
- Can support advanced applications such as time-sensitive networking and AVB
- Supports a MAC core that has prominent features such as a flexible receive parser, media clock recovery and generation, and safety

### 75.2.1 Features  <sub>(PDF p.3291)</sub>

EMAC supports these features in addition to the default feature defined in the IEEE802.3 specification:
- MII (10/100 Mbps), RMII (10/100 Mbps)
- Time-aware shaper (IEEE802.1bv), time synchronization (IEEE802.1AS-rev), and frame preemption (IEEE802.1Qbu) for time-sensitive networking
- Media clock recovery and generation for AVB
- AMBA 2.0 for AHB master and APB3 interface

- RMII specification version 1.2 from RMII consortium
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
- Flexible address filtering modes that allow: — Up to two additional 48-bit perfect DA filters with masks for each byte — Up to two 48-bit SA comparison checks with masks for each byte — 64-bit hash filter for multicast and unicast DA addresses — Option to pass all multi-cast addressed packets — Promiscuous mode to pass all packets without any filtering for network monitoring — Passing of all incoming packets (according to filter) with a status report
- Additional packet filtering that is based on: — Virtual local area network (VLAN) tag—perfect match and hash-based filtering, which is based on either outer or inner VLAN tag, is possible — Layer 3 and layer 4—TCP or UDP over IPv4 or IPv6 — Extended VLAN tag—filtering based on four filter selections

NOTE The DCB feature discussed in the following section(s) is not supported.

### 75.2.2 Block diagram  <sub>(PDF p.3292)</sub>

This figure shows the EMAC block diagram. EMAC has four main blocks to perform all the functions.
- The AHB interface is connected to all DMA channels.
- The DMA arbiter helps in the arbitration of all paths (transmit and receive) in DMA channels.

- Each channel has a separate set of control and status registers (CSRs) for managing the transmit and receive functions, descriptor handling, and interrupt handling.

Transmit memory

```text
                                                 Transmit   MTL transmit
                                                                                          MAC   RGMII/RMII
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

**Figure 419. System-level block diagram**

## 75.3 Architecture  <sub>(PDF p.3293)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. The section describes EMAC interfaces, protocols, and functionality. These are its main blocks:
- AHB master and APB3 slave interface
- DMA controller
- MTL
- MAC
- Interrupts

### 75.3.1 AHB master and CSR slave (APB3) interface  <sub>(PDF p.3293)</sub>

The 32-bit APB3 slave interface:
- Provides access to DMA, MTL, and MAC control and status registers (CSRs)
- Supports the 32-bit write and read transfers to these CSRs
- Supports single- and all-burst transfers, and an OKAY response The DMA block uses the AHB master interface to interact with the external world. The AHB master interface:
- Controls data transfer

- Is AMBA 2.0-compliant with no restrictions
- Supports 32-bit data transfer
- Supports single and INCR transfers
- Supports burst-length modes such as Fixed, Unspecified, and Mixed

### 75.3.2 DMA inclusions  <sub>(PDF p.3294)</sub>

DMA controller:
- Includes independent transmit (Tx) and receive (Rx) engines, and a CSR space. The transmit engine transfers data from the system memory to the MTL interface, whereas the receive engine transfers data from the MTL interface to the system memory.
- Is designed for packet-oriented data transfers such as packets in Ethernet.
- Communicates with the host through CSR, descriptor lists, and data buffers. DMA descriptors DMA supports up to two transmit and two receive descriptor lists (or DMA channels). The base address of each list is written to the respective transmit and receive descriptor list address registers. A descriptor list is forward linked and the next descriptor is always considered at a fixed offset to the current one, and DMA_CH0_Control[DSL] controls the offset. The number of descriptors in the list is programmed using the respective DMA Channel 0 Tx Descriptor Ring Length (DMA_CH0_TxDesc_Ring_Length) and DMA Channel 0 Rx Descriptor Ring Length (DMA_CH0_RxDesc_Ring_Length) registers. After the DMA processes the last descriptor in the list, it automatically jumps to the descriptor in the list address register to create a descriptor ring. EMAC supports the ring structure for DMA descriptors. For more information, see Descriptors . The DMA engine uses descriptors to efficiently move data from source to destination with minimal host intervention, and the DMA controller can be programmed to interrupt the host in certain situations. These situations may include packet transmit and receive transfer completion and other normal or error conditions. The descriptor lists reside in the physical memory address space of the application. Each descriptor can point to a maximum of two buffers in the system memory, enabling two buffers to be used and physically addressed rather than contiguous buffers in the memory. Data buffers A data buffer resides in the application physical memory space and consists of an entire packet or part of a packet but cannot exceed a single packet. Buffers contain only data. The buffer status is maintained in the descriptor. Data chaining refers to packets that span multiple data buffers. However, a single descriptor cannot span multiple packets. The DMA skips to the data buffer of the next packet when an EOP is detected. The next few sections discuss DMA controller.

#### 75.3.2.1 DMA controller bus burst access  <sub>(PDF p.3294)</sub>

DMA engines attempt to transfer data in a burst of the maximum size programmed using DMA_CH0_Tx_Control[TxPBL] and DMA_CH0_Rx_Control[RxPBL] of the respective DMAs, which always access the receive and transmit descriptors in the maximum possible (limited by PBL or 16 * 8/bus width) burst length for 16 bytes to be read. The burst transfers that the DMA initiates can be split into multiple burst transfers according to the AHB requirements and settings specified in DMA System Bus Mode (DMA_SysBus_Mode). The transmit DMA initiates a data transfer only when sufficient space is available in the MTL transmit queue to accommodate either of these:
- Bytes corresponding to the configured burst (PBL * bus_width/8)
- Remaining bytes in the transmit buffer without EOP
- Number of bytes till EOP The receive DMA initiates a data transfer in these conditions:

- Sufficient data is available in the MTL receive queue to accommodate the configured burst
- EOP (when it is less than the configured burst length) is detected in the receive queue DMA indicates the start address and the number of transfers required to the AHB master interface. When the interface is configured for fixed-length burst, it transfers data by using the best combination of the INCR4, INCR8, or INCR16 and SINGLE transactions. If EOP is reached before the fixed burst ends on the AHB interface, DMA performs dummy transfers to complete the fixed burst. Otherwise, DMA_SysBus_Mode[FB] becomes 0. The DMA transfers the data using undefined length (INCR) and SINGLE transactions. When the AHB interface is configured for address-aligned beats, both DMA engines ensure that the first-burst transfer that AHB initiates is less than or equal to the size of the configured PBL value, and the subsequent beats start at an address aligned to this value. The DMA can only align the address for beats up to size 16 (for PBL > 16) for the AHB interface because it does not support more than INCR16.

#### 75.3.2.2 DMA application data buffer alignment  <sub>(PDF p.3295)</sub>

The transmit and receive data buffers do not have any restrictions on start address alignment. For example, in systems with 32-bit memory, the start address for buffers can be aligned to any of the four bytes. However, the DMA always initiates write transfers with an address aligned to the bus width and dummy data (old data) in the invalid byte lanes. The process of write transfer typically happens during the beginning or end of an Ethernet packet transfer. The software driver must discard the dummy bytes based on the start address of the buffer and size of the packet.

**Table 551. Data buffer alignment examples**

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

#### 75.3.2.3 DMA buffer size calculations  <sub>(PDF p.3295)</sub>

DMA does not update the size fields in the transmit and receive descriptors. It updates only the status fields (RDES and TDES) of the descriptors. The driver performs the size calculations. The transmit DMA transfers the exact number of bytes (as the buffer size field of TDES2 indicates) to MAC. If a descriptor is marked as first (TDES3[FD] = 1), the DMA marks the first transfer from the buffer as SOP, and if the descriptor is marked as last (TDES3[LD]), the DMA marks the last transfer from that data buffer as EOP to the MTL. The receive DMA transfers data to a buffer until the buffer is full or MTL sends the end of packet. When TDES3[FD] = 1, the amount of valid data in a buffer is accurately indicated by the buffer size fields in DMA Channel Rx Control (DMA_CH0_Rx_Control) minus the data buffer pointer offset. The offset is 0 when the data buffer pointer is aligned to the data bus width. If a descriptor is marked as last, the buffer may not be full (as indicated by DMA_CH0_Rx_Control[RBSZ_13_y] and DMA_CH0_Rx_Control[RBSZ_x_0]). To compute the amount of valid data in this final buffer, the driver must read the packet length (PL fields of RDES3[14:0]) and subtract the sum of the buffer sizes of the preceding buffers in this packet. The receive DMA always transfers the start of the next packet with a new descriptor.

#### 75.3.2.4 DMA arbiter  <sub>(PDF p.3296)</sub>

The arbiter inside the DMA module performs the arbitration between the transmit and receive channel accesses to the AHB master interface. These two types of arbitrations are supported:
- Round-robin: If DMA_Mode[DA] = 0 and both transmit and receive DMAs simultaneously request access, the arbiter allocates the data bus in ratio sets defined in DMA_Mode[PR].
- Fixed-priority: If DMA_Mode[DA] = 1, receive DMA is always prioritized over transmit DMA for data access by default. If DMA_Mode[TXPR] = 1, transmit DMA is prioritized over receive DMA as explained in Table 568.

### 75.3.3 MTL  <sub>(PDF p.3296)</sub>

MTL provides the FIFO memory interface to buffer and regulate the packets between system memory and MAC. It also enables data to be transferred between the system clock and MAC clock domains. The MTL layer has two data paths: transmit path and receive path. MTL communicates with the host through ATI on the transmit path and through ARI on the receive path.

#### 75.3.3.1 Transmit path  <sub>(PDF p.3296)</sub>

The internal DMA:
- Handles all transactions for the transmit path through ATI.
- Pushes the Ethernet packet reads from system memory to the corresponding queue. The Ethernet packet, then, pops out and is transferred to MAC when the queue reaches its threshold (Threshold mode) or if the complete packet is in the queue (Store-and-Forward mode). When EOP is transferred, the status of the transmission is taken from MAC and transferred back to the internal DMA.

##### 75.3.3.1.1 Transmit control word  <sub>(PDF p.3296)</sub>

This control information related to packet transmission is provided as part of the control word through the ATI interface:
- Packet length (if DCB is enabled with WFQ scheduling algorithm)
- CRC pad control
- Source address insertion control
- VLAN insertion and replacement control and VLAN tag for outer and inner VLAN tags
- TCP/IP checksum insertion control
- One-step timestamping control correction
- Transmit timestamp enable

##### 75.3.3.1.2 Transmit operation  <sub>(PDF p.3296)</sub>

These two modes of operation trigger data read towards MAC:
- Threshold (or cut-through) mode: This is the default mode. In this mode, as soon as the number of bytes in the queue crosses the configured threshold level (or when the end of packet is written before the threshold is crossed), the data is ready to be popped out and forwarded to MAC. The threshold level is configured by using MTL_TxQ0_Operation_Mode[TTC].
- Store-and-Forward mode: In this mode, MTL pops the packet out to MAC only when one or more of the following conditions are true: — A complete packet is stored in the queue. — The transmit FIFO becomes almost full. — The ATI watermark becomes low.

The watermark becomes low when the requested queue is not spacious enough to accommodate the requested burst length on ATI. Therefore, MTL, when operating in Store-and-Forward mode, allows packet transmission even if the packet length is bigger than the transmit queue size. You can flush the complete content of the transmit queue by writing 1 to MTL_TxQ0_Operation_Mode[FTQ] or MTL_TxQ1_Operation_Mode[FTQ], depending on the queue. Doing so initializes the queue pointers to the default state. The FTQ field returns to 0 by itself. If you write 1 to the FTQ field during a packet transfer from MTL to MAC, MTL stops further transfers because MTL considers the queue to be empty. Therefore, an underflow event occurs at the MAC transmitter.

##### 75.3.3.1.3 Initialization flow  <sub>(PDF p.3297)</sub>

After reset, MTL is ready to manage the data flow between DMA and MAC.
- With single-transmit queue configurations, there are no initialization requirements for enabling MTL.
- With multiple-transmit queue configurations, initialize the queue size for each of the queues by programming MTL_TxQ0_Operation_Mode[TQS] corresponding to a transmit queue. Also, initialize the MAC block. Internal DMA controllers must be individually enabled through their respective CSRs.

#### 75.3.3.2 Receive path  <sub>(PDF p.3297)</sub>

MAC sends packets to the MTL receive module and pushes them into the receive queue. MTL indicates the status (fill level) of the queue to the application or DMA when it crosses the configured receive threshold (MTL_RxQ0_Operation_Mode[RTC]), or when the MTL receive module receives the complete packet in Store-and-Forward mode. MTL also indicates the fill level of the queue so that DMA can initiate preconfigured burst transfers to the AHB interface.

##### 75.3.3.2.1 Receive operation  <sub>(PDF p.3297)</sub>

During a receive operation, MTL is MAC's slave. This is the general sequence of events:
1. When MAC receives a packet, it indicates the availability of receive data.
2. MAC indicates the SOP and EOP delimiters.
3. MTL accepts the data and pushes it into the corresponding receive queue.
4. When MAC transfers EOP to the MTL receive module, MAC also drives the status word that MTL pushes into the corresponding receive queue.
5. MTL takes the data out of the queue and sends it to DMA depending on these modes:
- Threshold mode
- Store-and-Forward mode The sections that follow discuss these modes.

###### 75.3.3.2.1.1 Threshold mode  <sub>(PDF p.3297)</sub>

In Threshold (default) mode, MTL reads the data and indicates its availability to the application or DMA when one of these occurs:
- Data bytes equal to the threshold amount are written to the receive queue (to MTL_RxQ0_Operation_Mode[RTC] and MTL_RxQ1_Operation_Mode[RTC]).
- A full packet of data is received into the queue.

###### 75.3.3.2.1.2 Store-and-Forward mode  <sub>(PDF p.3297)</sub>

In this mode (when MTL_RxQ0_Operation_Mode[RSF] = 1), the initial receive queue locations are reserved for the status words before writing the SOP. A packet is read out only after it is completely written into the receive queue. In this mode, all error packets are dropped (if configured through MTL_RxQ0_Operation_Mode[FEP]) in such a way that only valid packets are read and forwarded to the application.

##### 75.3.3.2.2 Multi-packet receive operation  <sub>(PDF p.3298)</sub>

In Threshold mode, the packet status is available immediately after the packet data. In Store-and-Forward mode, the packet data is available after the packet status. MTL is capable of storing any number of packets in the queue as long as it is not full. If MAC receives a packet when the corresponding receive queue is full, MTL ignores that packet and overflow pulse generates on the corresponding receive queue. In addition, MTL increments the overflow counter in MTL Rx Queue Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt) for the corresponding queue.

##### 75.3.3.2.3 Error handling in receive operation  <sub>(PDF p.3298)</sub>

MTL performs these actions if the MTL receive queue is full before it receives the EOP data from MAC:
1. Declares an overflow
2. Drops the whole packet (including the status word)
3. Increments the overflow counter in DMA (MTL Rx Queue Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt)) This is true even if MTL_RxQ0_Operation_Mode[FEP] is 1. If the start address of such a packet is already transferred to the read controller, the rest of the packet is dropped and a dummy EOP is written to the queue along with the status word with overflow status. The status indicates a partial packet because of overflow. In such packets, the Packet Length field is invalid. If the MTL receive queue is configured to operate in the Store-and-Forward mode and the length of the received packet is more than the queue size, overflow occurs and all such packets are dropped. The MTL receive control logic can filter errors and undersized packets, if enabled by using MTL_RxQ0_Operation_Mode[FEP] and MTL_RxQ0_Operation_Mode[FUP]. If the start address of one such packet is already transferred to the receive queue read controller, the packet is not filtered. The start address of the packet is transferred to the read controller after the packet crosses the receive threshold defined using MTL_RxQ0_Operation_Mode[RTC]. If the MTL receive queue is configured to operate in Store-and-Forward mode, all error packets can be filtered and dropped. For the application or DMA to flush the error packet being read from the queue, it must assert the flush signal. MTL then stops transferring data to the application (DMA). It internally reads the rest of the packet and drops it. MTL then starts transferring the next packet, if it's available.

### 75.3.4 MAC  <sub>(PDF p.3298)</sub>

MAC can support the MII and RMII PHY interface and it consists of:
- MTI
- MRI
- MCI

#### 75.3.4.1 MAC transmission  <sub>(PDF p.3298)</sub>

The MAC transmission process is as follows:
1. The transmission initiates when MTL pushes in data with the SOP signal asserted.
2. After the SOP signal is detected, MAC accepts the data and begins transmitting to RMII or MII.
3. After the EOP signal is transferred to MAC, it performs one of these steps:
- Completes normal packet transmission and sends the transmission status to MTL
- Sends retry requests if a normal collision (in Half-Duplex mode) occurs during transmission, and until one of the following is true: — Packet is successfully transmitted.

— Maximum retry requests have expired. When this happens, MAC aborts the packet transmission with "excessive collision transmit" status. MAC accepts and drops all further data until it receives the next SOP. The MTL block must retransmit the same packet from SOP on observing a retry request (in the status) from MAC.
- If any one of the following happens, MAC aborts the packet transmission: — No carrier (Half-Duplex mode) — Loss of carrier (Half-Duplex mode) — Excessive deferral (Half-Duplex mode) — Late collisions (Half-Duplex mode) — Jabber — MAC accepts and drops all further data until it receives the next SOP
4. MAC issues an underflow status if MTL is not able to provide data continuously during transmission. Until the next SOP is received, MAC accepts and drops all further data.
5. During the normal transfer of a packet from MTL, if MAC receives an SOP without getting an EOP for the previous packet, it ignores the SOP and considers the new packet as a continuation of the previous packet.

#### 75.3.4.2 MAC reception  <sub>(PDF p.3299)</sub>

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

### 75.3.5 Interrupts  <sub>(PDF p.3299)</sub>

EMAC supports interrupt coalescing, which reduces the number of interrupts generated by the module and reduces the CPU load. MAC Interrupt Status (MAC_Interrupt_Status) captures various interrupt events. If the interrupt enable field of an interrupt is 1, the corresponding interrupt generates based on the event status in the Status registers. The Interrupt mode (INTM) field decides whether the interrupt signal is a level signal or pulse signal. See the following table and interrupt map file attached to this document for details.

**Table 552. Interrupt request**

```text
Interrupt request   Interrupt Enable / Mask Register   Interrupt Flag Register

Common interrupt   MAC Interrupt Enable (MAC_Interrupt_Enable)   MAC Interrupt
                                                                                           Status (MAC_Interrupt_Status)

                                  MMC Receive Interrupt   MMC Receive
                                  Mask (MMC_Rx_Interrupt_Mask)   Interrupt (MMC_Rx_Interrupt)
```

**Table 552. Interrupt request (continued)**

```text
Interrupt request   Interrupt Enable / Mask Register   Interrupt Flag Register

                               MMC Transmit Interrupt   MMC Transmit
                               Mask (MMC_Tx_Interrupt_Mask)   Interrupt (MMC_Tx_Interrupt)

                               MMC FPE Transmit Interrupt   MMC Transmit FPE
                               Mask (MMC_FPE_Tx_Interrupt_Mask)   Fragment Counter Interrupt
                                                                                       Status (MMC_FPE_Tx_Interrupt)

                               MMC FPE Receive Interrupt   MMC Receive Packet Assembly
                               Mask (MMC_FPE_Rx_Interrupt_Mask)   Error Counter Interrupt
                                                                                       Status (MMC_FPE_Rx_Interrupt)

                               MTL Debug Control (MTL_DBG_CTL)   MTL Debug Status (MTL_DBG_STS)
```

MTL EST Interrupt Enable (MTL_EST_Intr_Enable) MTL EST Status (MTL_EST_Status)

```text
                               MTL Rx Parser Interrupt Control   MTL Rx Parser Interrupt Control Status
                               Status (MTL_RXP_Interrupt_Control_Status)   (MTL_RXP_Interrupt_Control_Status)

                               MTL Queue 0 Interrupt Control   MTL Queue 0 Interrupt Control Status
                               Status (MTL_Q0_Interrupt_Control_Status)   (MTL_Q0_Interrupt_Control_Status)

                               MTL Queue 1 Interrupt Control   MTL Queue 1 Interrupt Control Status
                               Status (MTL_Q1_Interrupt_Control_Status)   (MTL_Q1_Interrupt_Control_Status)

                               DMA Channel 0 Interrupt Enable   DMA_CH0_Interrupt_Status
                               (DMA_CH0_Interrupt_Enable)(transfer complete
                               interrupts only)

                               DMA Channel 1 Interrupt Enable   DMA_CH1_Interrupt_Status
                               (DMA_CH1_Interrupt_Enable)(transfer complete
                               interrupts only)
```

DMA Interrupt Status (DMA_Interrupt_Status) (First level status. Indicates major block event source: DMA channel, MTL or MAC)

MTL Interrupt Status (MTL_Interrupt_Status) (Status summary for MTL block interrupts: Rx Parser, EST, FIFO Debug, Queue 1/Queue 0)

```text
Tx interrupt 0/1   DMA Channel Tx Control (DMA_CH0_Tx_Control)   DMA Channel 0
                                                                                       Status (DMA_CH0_Status)
                               DMA Channel 0 Interrupt
                               Enable (DMA_CH0_Interrupt_Enable)
```

DMA Channel 1 Tx Control (DMA_CH1_Tx_Control) DMA Channel 1 Status (DMA_CH1_Status) DMA Channel 1 Interrupt Enable (DMA_CH1_Interrupt_Enable)

```text
Rx interrupt 0/1   DMA Channel Rx Control (DMA_CH0_Rx_Control)   DMA Channel 0
                                                                                       Status (DMA_CH0_Status)
```

**Table 552. Interrupt request (continued)**

```text
Interrupt request   Interrupt Enable / Mask Register   Interrupt Flag Register
```

DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable)

DMA Channel 1 Rx Control (DMA_CH1_Rx_Control) DMA Channel 1 Status (DMA_CH1_Status) DMA Channel 1 Interrupt Enable (DMA_CH1_Interrupt_Enable)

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

NOTE max_dma_ch = number of transmit/receive queues, which is 2

The sbd_intr_o common interrupt is a level signal. When it is asserted, a corresponding interrupt event source can be found in DMA Interrupt Status (DMA_Interrupt_Status), which is a read-only register that contains the event source fields corresponding to each DMA channel (transmit and receive queue pair), MAC transaction layer, and MAC blocks. You must then read the following registers and look for the fields that are 1:
- MAC Interrupt Status (MAC_Interrupt_Status)
- MTL Interrupt Status (MTL_Interrupt_Status)
- DMA Channel 0 Status (DMA_CH0_Status) The sbd_intr_o interrupt deasserts only when all the enabled interrupt events are clear in their respective status registers, and correspondingly, all the fields in DMA Interrupt Status (DMA_Interrupt_Status) are 0. DMA Channel 0 Status (DMA_CH0_Status) captures all the interrupt events of that transmit DMA and receive DMA channel pair. DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable) contains the corresponding enable fields for each of the interrupt events. These are the two groups of interrupts in the DMA channel:
- Normal—DMA_CH0_Status[NIS] indicates this interrupt, which is used for events that occur during the normal transfer of packets (TI, RI, TBU).
- Abnormal—DMA_CH0_Status[AIS] indicates this interrupt, which is used for error events. Interrupts are not queued. If the same interrupt event occurs again before the driver responds to the previous one, no additional interrupts generate. The common sbd_intr_o output signal asserts for the transfer complete interrupts only when the corresponding interrupts are enabled in DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable). EMAC also supports these per-channel transfer-complete interrupt signals:
- sbd_perch_tx_intr_o[max_dma_ch] (transmit per channel interrupts)
- sbd_perch_rx_intr_o[max_dma_ch] (receive per channel interrupts)

The behavior of the RI/TI/sbd_perch_tx_intr_o[]/sbd_perch_rx_intr_o[] changes depends on the configuration specified in DMA_Mode[INTM]. This table explains the transfer complete interrupt behavior.

**Table 553. Transfer complete interrupt behavior**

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
                                                                                                  EMAC automatically writes 1
                                                                                                  to these fields again. The
                                                                                                  generation of the sbd_intr_o
                                                                                                  signal; however, is not based
                                                                                                  on DMA_CH0_Status[RI]
                                                                                                  or DMA_CH0_Status[TI].
```

## 75.4 External signals  <sub>(PDF p.3302)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

### 75.4.1 Module signals  <sub>(PDF p.3302)</sub>

This table provides port/signal names and their descriptions. See the IOMUX file attached to this document for details.

**Table 554. Module signals**

```text
Port name (clock/signal)   I/O   Description

MII_RMII_TXCLK (Clock)   I   MII: The external PHY provides this
                                                                                        transmission clock, which operates at a
                                                                                        frequency of 25 MHz in 100 Mbps mode
                                                                                        and at 2.5 MHz in 10 Mbps mode. All
                                                                                        transmission signals that MAC generates
                                                                                        are synchronous to this clock, which is
                                                                                        required for all PHY interfaces.
```

**Table 554. Module signals (continued)**

```text
Port name (clock/signal)   I/O   Description
```

RMII: The RMII interface uses this 50 MHz clock. If you select RMII mode, MII_RX_CLK (25 MHz or 2.5 MHz) must be derived from the RMII reference clock.

```text
MII_RX_CLK (Clock)   I   The external PHY provides this receive
                                                                                    clock for the MII and RMII interfaces.
                                                                                    The clock operates at a frequency of
                                                                                    25 MHz in 100 Mbps mode and at
                                                                                    2.5 MHz in 10 Mbps mode. All MII
                                                                                    receive signals that MAC receives are
                                                                                    synchronous to MII_RX_CLK. The clock's
                                                                                    input is required for all PHY interfaces.

EMAC_PPS[3:0] (Signals)   I/O   This group of signals is used as pulse
                                                                                    per second in Output mode and as
                                                                                    media clock generation trigger in Input
                                                                                    mode. The signals trigger input to DUT to
                                                                                    capture presentation time. Based on the
                                                                                    presentation control value of MAC PPS
                                                                                    Control (MAC_PPS_Control), the signals
                                                                                    can be defined as pulse or level signals.

MII_RMII_TX_EN (Signal)   O   MAC drives this signal, which performs
                                                                                    multiple functions depending on the
                                                                                    selected PHY interface as described in
                                                                                    this list:
                                                                                        • MII: When high, indicates that
                                                                                          valid data is being transmitted
                                                                                          to the PHY_TXD_O bus.
                                                                                          MII_RMII_TX_EN is synchronous
                                                                                          to MII_RMII_TX_CLK.
                                                                                        • RMII: When high, indicates
                                                                                          that valid data is being
                                                                                          transmitted to the PHY_TXD_O bus.
                                                                                          MII_RMII_TX_EN is synchronous
                                                                                          to MII_RMII_RX_CLK.

MII_RMII_TXD[3:0] (Signals)   O   This is a group of transmit data signals
                                                                                    driven by MAC. These signals perform
                                                                                    multiple functions depending on the
                                                                                    selected PHY interface as described in
                                                                                    this list:
                                                                                        • MII: Bits[3:0] provide the MII transmit
                                                                                          data nibble. The data is valid
                                                                                          only when the MII_RMII_TX_EN
                                                                                          signal is high. MII_RMII_TXD[3:0] is
                                                                                          synchronous to MII_MII_TX_CLK.
```

**Table 554. Module signals (continued)**

```text
Port name (clock/signal)   I/O   Description
```

- RMII: Bits[1:0] provide the RMII transmit data. The data is valid only when the MII_RMII_TX_EN signal is high. MII_RMII_TXD[3:0] is synchronous to MII_RMII_TX_CLK.

```text
MII_CRS (Signal)   I   This signal is valid only in MII mode.
                                                                                    The PHY drives this signal high when
                                                                                    the transmit or receive medium is not
                                                                                    idle, and drives the signal low when both
                                                                                    these mediums are idle. The signal is not
                                                                                    synchronous to any clock.

MII_COL (Signal)   I   This signal is valid only in MII mode.
                                                                                    The PHY drives this signal high when a
                                                                                    collision is detected on the medium. The
                                                                                    signal is not synchronous to any clock.

MII_RMII_RX_DV (Signal)   I   The PHY drives this signal. It performs
                                                                                    multiple functions depending on the
                                                                                    selected PHY interface as described in
                                                                                    this list:
                                                                                        • MII: Indicates that the data on the
                                                                                          MII_RXD bus is valid. It remains high
                                                                                          continuously from the first recovered
                                                                                          byte or nibble of the packet through
                                                                                          the final recovered byte or nibble
                                                                                          of the packet. MII_RMII_RX_DV is
                                                                                          synchronous to MII_RX_CLK.
                                                                                        • RMII: Contains the CRS and data
                                                                                          valid information of the receive
                                                                                          interface. MII_RMII_RX_DV is
                                                                                          synchronous to MII_RMII_TX_CLK.

MII_RMII_RX_ER (Signal)   I   The PHY drives this signal. It performs
                                                                                    multiple functions depending on the
                                                                                    selected PHY interface as described in
                                                                                    this list:
                                                                                        • MII: Indicates an error or
                                                                                          carrier extension in the received
                                                                                          packet of the MII_RXD[3:0] bus.
                                                                                          MII_RMII_RX_ER is synchronous
                                                                                          to MII_RX_CLK.
                                                                                        • RMII: Is not used.

MII_RMII_RXD[3:0] (Signals)   I   This is a group of data signals received
                                                                                    from the PHY. These signals perform
                                                                                    multiple functions depending on the
```

**Table 554. Module signals (continued)**

```text
Port name (clock/signal)   I/O   Description
```

selected PHY interface as described in this list:
- MII: Bits [3:0] provide the MII receive data nibble. The data is valid only when the MII_RMII_RX_DV signals are high. MII_RMII_RXD[3:0] is synchronous to MII_RX_CLK.
- RMII: Bits [1:0] provide the RMII receive data. The data is valid only when the MII_RMII_RX_DV signal is high. MII_RMII_RXD[3:0] is synchronous to MII_RMII_TX_CLK.

```text
MII_RMII_MDC   O   MAC provides timing reference
                                                                                             for MII_RMII_MDIO or MII
                                                                                             through this periodic clock. The
                                                                                             application clock generates this
                                                                                             clock through a clock divider that
                                                                                             MAC_MDIO_Address[CR] controls.

MII_RMII_MDIO (Signal)   I/O   MDIO uses this signal to transfer control
                                                                                             and data information to PHY.
```

## 75.5 Using PHY interfaces  <sub>(PDF p.3305)</sub>

This section is Synopsys Proprietary. Used with permission. This module support the following modes:
- RMII 10/100 Mbps interface
- MII 10/100 Mbps interface Phy_intf_sel input signal decides which mode is selected. Samples the Phy_intf_sel signal at reset. See External signals for more information. MAC_Configuration[PS] and MAC_Configuration[FES] selects the mode's speed. The module supports the IEEE802.3-2015 specification for MII and RMII specification version 1.2 from RMII consortium.

NOTE RMII reference clock (50 MHz) can be fed to IP from an external source or internally from PLL on SoC.

The module supports the access of the phy registers through SMA. It is a two wire Station management interface (MIM):
1. MDC
2. MDIO According to IEEE 802.3 specification, maximum operating frequency of MDC is 2.5 Mhz which system clock derives using a divider. MAC_MDIO_Address[CR] programs to generate different MDC clock frequency. SMA supports MDIO clause 45 and clause 22 frame structure per the IEEE802.3 specification. Writing 1 to MAC_MDIO_Address[C45E] enables the clause 45 frame structure. The MII interface reduces the accuracy of the 1588 timestamp if it is overclocked to run at 200 Mbps. This happens because the MAC logic uses the MII interface speed,to adjust or compensate for the timestamps taken at MII, as compared to the time generated in the PTP clock domain as specified in MAC_Configuration[FES].

## 75.7 Packet Filtering  <sub>(PDF p.3308)</sub>

This section and all its sub-sections are Synopsys proprietary. Used with permission. MAC receiver contains various packet filtering scheme. Figure 420 shows the filtering sequence in their precedence order of received packet.

Receive packet

Ethernet SA or DA filter

Pass Fail Layer 2

VLAN filter

```text
        Pass
 Fail
IP SA or   Layer 3
DA filter
```

Pass Fail

```text
TCP, UDP SP,
      or   Layer 4
  DP filter
           Pass
    Fail
```

Discard Deliver to the host packet

**Figure 420. Packet filtering sequence**

If you do not enable any of the layer filters, then that filter is bypassed and the subsequent filter is applied. Discard the packet that fails any of the filters. However, you can forward the discarded packet to the host on the basis of the register control.

### 75.7.1 Source address or destination address filtering  <sub>(PDF p.3309)</sub>

The address filtering module of MAC checks the SA and DA fields of each incoming packet. Programming of different types of address filtering is described in the sections that follows.

#### 75.7.1.1 Unicast destination address filtering  <sub>(PDF p.3309)</sub>

MAC supports up to three MAC addresses for unicast perfect filtering. If perfect filtering is selected (MAC_Packet_Filter[HUC] resets), MAC compares all 48 bits of received unicast address with the programmed MAC address for any match. Default MacAddr0 is always enabled. MAC selects the MacAddr1 to MacAddr2 addresses with an individual enable field. Each byte of MacAddr1 to MacAddr2 can be masked when you compare them with corresponding received DA byte by writing 1 to the corresponding Mask byte control field in the register. This enables group address filtering for the DA. In hash filtering mode (when you write 1 to HUC bit), MAC performs imperfect filtering by using a 64-bit hash table for unicast addresses . For hash filtering, MAC uses the upper 6 bits CRC of the received destination address to index the content of the hash table. A value of 00000 selects bit 0 of selected register, and a value of 11111 selects bit 63 of hash table register. If the value of

the corresponding bit (indicated by the 6-bit CRC) is 1, the unicast packet is considered to have passed the hash filter, otherwise, the packet is considered to have failed the hash filter.

#### 75.7.1.2 Multicast destination address filtering  <sub>(PDF p.3310)</sub>

Enable MAC_Packet_Filter[PM] to pass all the multicast packets or disable to do multicast addresses filtering on the basis of MAC_Packet_Filter[HMC]. Compare the multicast address with the configured MAC destination address registers (1–2), also supports the group address filtering. In Hash filtering mode, MAC performs imperfect filtering using a 64-bit hash table. MAC uses the upper 6-bits CRC of received multicast address to index the content of the hash table. A value of 000000 selects bit 0 of selected register and a value of 111111 selects bit 63 of the hash table register. The multicast packet is considered to have passed the hash filter if the value of the corresponding bit is equal to 1. Otherwise, the packet is considered to have failed the hash filter.

#### 75.7.1.3 Hash or perfect address filtering  <sub>(PDF p.3310)</sub>

Configure MAC_Packet_Filter[HPF] to enable or disable the destination address filtering either by hash filter or perfect filter. Also configure MAC_Packet_Filter[HUC] and MAC_Packet_Filter[HMC] to select the hash filtering or perfect filtering for unicast or multicast packet.

#### 75.7.1.4 Broadcast address filtering  <sub>(PDF p.3310)</sub>

MAC does not filter any broadcast packets by default. You must write 1 to MAC_Packet_Filter[DBF] to reject the broadcast packets.

#### 75.7.1.5 Unicast source address filtering  <sub>(PDF p.3310)</sub>

MAC by default compares the source address field with the value configured in the source address registers. Configure bit 30 of MAC address register [1-2] to use it for source address instead of destination address comparison. MAC also supports group filtering with SA. You can filter a group of addresses by masking one or more bytes of the address. MAC drop the packets that fail the SA filter if you write 1 to MAC_Packet_Filter[SAF] field. Otherwise, the result of the SA filter is given as a status bit in the receive status word. When you write 1 to the SAF field, the SA filter and DA filter results ends to decide whether you can forward the packets. This means that the packet is dropped if either filter fails. The packet is forwarded to the application only if the packet passes both filters in-order.

#### 75.7.1.6 Inverse filtering  <sub>(PDF p.3310)</sub>

For DA and SA filtering, you can invert the filter-match result at the final output by writing 1 to the DAIF and SAIF fields of MAC_Packet_Filter register. The DAIF field is applicable for both the unicast and multicast DA packets. The unicast or multicast destination address filter result is inverted in this mode. Similarly, writing 1 to the SAIF field reverses the result of unicast SA filter. Table 558 and Table 559 summarize the DA and SA filtering on the basis of the type of packets received.

**Table 558. Destination address filtering**

```text
Packet type PR   HPF   HUC   DAIF   HMC   PM   DBF   DA filter operation

Broadcast   1   X   X   X   X   X   X   Pass

                0   X   X   X   X   X   0   Pass

                0   X   X   X   X   X   1   Fail

Unicast   1   X   X   X   X   X   X   All packets pass

                0   X   0   0   X   X   X   Pass on perfect or group filter match
```

**Table 558. Destination address filtering (continued)**

```text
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

**Table 559. Source address filtering**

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

## 75.9 Multiple channels and queues support  <sub>(PDF p.3334)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. IP support two queues and channel on Tx and Rx paths. Figure 427 shows the architecture of IP with two queues and channel.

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
                                                                         MTL receive   or RevMll)
                                                    ·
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

**Figure 427. Module with multiple channels and queues block diagram**

The above block diagram, support only two queues. IP DMA arbiter support two types of arbitration scheme, fixed priority and weighted round-robin. The DMA arbiter performs the arbitration between the Tx and Rx paths of DMA channels to access descriptors and data buffers. DMA_Mode[DA] specifies the arbitration scheme (fixed or weighted round-robin) between the channel Tx and Rx DMA.

DMA_Mode[TXPR] sets the priority between the corresponding Tx DMA and Rx DMA. Writing 1 to DMA_Mode[PR] specifies the weighted priority between the Tx DMA and Rx DMA in round robin arbitration scheme. Table 568 provides an information about the priority scheme between Tx DMA and Rx DMA.

**Table 568. Priority scheme for Tx DMA and Rx DMA**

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

### 75.9.1 Multiple queues and channels support in the transmit path  <sub>(PDF p.3335)</sub>

IP support two transmit queues and two channels. Fixed priority scheme is the default priority scheme for the DMA channels and channel with highest priority always wins the arbitration when it requests for the bus. Channel 0 is always of lowest priority and channel 1 is always of highest priority. In weighted strict priority (WSP), the weight corresponds to the number of burst transfers given to a channel in one arbitration cycle. Reallocate the unused burst transfers of one or more channels on the basis of the priority. The channel with highest priority receives the unused burst transfer time before it is allocated to a channel with the next highest priority. You can process the next lower priority, when a channel uses the allocated burst transfers. After processing the allocated bandwidth of all the channels that have packets to transmit, allocate any unused burst transfer time to the channel of the highest priority (if required), and then next highest priority (if required), and so on.

In weighted round robin (WRR) priority scheme, program the weight through TCW field of DMA_CH#_Tx_Control register. IN WRR scheme, service all channels in round-robin order according to the weights settings. Table 569 shows that the TCW field of DMA_CH#_Tx_Control register provides the weight for each transmit channel.

**Table 569. Weight for DMA channels**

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

### 75.9.2 Multiple queues and channels support in the receive path  <sub>(PDF p.3336)</sub>

IP support two receive channels and two queues. In the receive direction, the MTL Rx controller selects the Rx DMA for which it transfers or reads the data from the receive FIFO memory. This scheduling is based on the programming done in the respective MTL_RxQ[x]_Control register. Each Rx DMA indicates when it is ready to transfer data and the size of the burst-length (number of beats) that it will transfer. The scheduler checks whether sufficient data (of requested burst length) is available to transfer to these DMAs and then selects the receive DMA that is serviced using the programmed priorities. See Programming guidelines for multi-channel multi-queuing for more information.

### 75.9.3 Rx queue to DMA mapping  <sub>(PDF p.3336)</sub>

You can program MTL_RxQ_DMA_Map0 (for queues 0 and 1) to route the packets in the MTL receive queues to any one of the multiple DMA channels. The following types of receive queue to DMA mapping is possible through programming.

#### 75.9.3.1 Static mapping  <sub>(PDF p.3336)</sub>

In this mode, you can connect all the packets of the receive queue to a specific DMA channel. For example, all the packets from the receive queue 0 program MTL_RxQ_DMA_Map0[Q0MDMACH] (bit[3:0]) and MTL_RxQ_DMA_Map0[Q0DDMACH] (bit[7] = 0) to route to a DMA channel. Similarly, packets from other receive queues program register fields corresponding to each queue to route to any DMA channel.

#### 75.9.3.2 Dynamic (per packet) mapping  <sub>(PDF p.3337)</sub>

In this mode, the destination DMA channel of a packet read from a Rx queue is not constant but it is decided independently for each packet. For example, if you write 1 to MTL_RxQ_DMA_Map0[Q1DDMACH], it indicates that the static mapping disables for receive queue 1 and ignores the value in MTL_RxQ_DMA_Map0[Q1MDMACH]. The MAC receiver decides the destination DMA channel for each packet, depending on the following in decreasing order of priority:
1. L3-L4 filter based DMA selection: The TCP/UDP and IP header fields of the received packet are matched against the corresponding values programmed and enabled for comparison in the MAC_L3_L4_Address_Control register. If the match is successful, the DMA channel number programmed in the DMCHN field of the MAC_L3_L4_Address_Control register is selected as the destination DMA channel number, if DMCHEN field of the same register is 1. If none of the L3-L4 registers give a comparison match, then the module proceeds to the next step below.
2. Extended VLAN based DMA selection: Extended routing is applicable only if the VLAN filter has passed. Routing is done only on the basis of the perfect filter result. Each perfect filter has a DMA channel enable and a DMA channel number field which you can program. Routing is applicable for a filter, only if the DMA channel enable field is 1. The frame routes to the smallest matching filter's DMA channel, if it is enabled. If the filter's DMA channel number is not enabled, the frame route to channel 0. For example, if a frame's VLAN tag matches filters 7, 3, and 1, then the MAC checks if DMA channel number of filter 1 is enabled through programming. If yes, the frame route to the programmed value; otherwise it route to DMA. When the inverse filter is enabled; is routed to the least mismatched filter's DMA channel number provided it is enabled. If the DMA Channel enable bit is not set, then the frame routes on the basis of the DA based addressing or to channel 0. If hash filter is also enabled, it is determines the filter result only. Routing will still depends on the enabled perfect filters. Routing based on the VLAN filter will not occur if none of the perfect filters are enabled or if all of them are bypassed. The frame will route via DA based addressing or to channel 0. If all the perfect filters fails and the hash filter has passed, then the VLAN filter result is a pass but routing will be based on DA based addressing or to channel 0. Similar behavior is seen when you enables inverse filtering as well.
3. Ethernet DA-based DMA selection: The DA address of the received packet is compared against the programmed DA values in MAC address registers. If the address matches any of the programmed values, the corresponding DCS field (when enabled) determines the destination DMA channel number. If none of the above operations make a successful match or decision, then the packet routes to the DMA channel 0 by default.

##### 75.9.3.2.1 Broadcast/multicast packet duplication  <sub>(PDF p.3337)</sub>

This feature provides a mechanism to send the received broadcast or multicast packets to multiple DMA channels. MAC_Address0_High[DCS] and other optional MAC_Address(#i)_High (i=1 to 2) registers determines the DMA channel number to which the received packet (that matches the MAC address present in that register) must route. DMA channel routing mechanisms such as extended VLAN, or L3-L4 based routing does not support the packet duplication. The packet duplication feature is supported only on the highest MTL queue configured. Therefore, you must program MAC_RxQ_Ctrl1[MCBCQ] to the highest RxQ present in the configuration for the packet duplication for broadcast or multicast packets.

### 75.9.4 Selection of tag priorities assigned to receive queues  <sub>(PDF p.3337)</sub>

Program the PSRQ field in the corresponding MAC_RxQ_Ctrl2 to assign the VLAN tag priorities to receive queues. The bit corresponding to the VLAN tag priority can be set in the PSRQ field for assigning that priority to the receive queue. For example, if you want to assign VLAN tag priority of 3 to receive queue 0, write 1 to bit [3] in PSRQ field of MAC_RxQ_Ctrl2. The VLAN tag priority assigned to particular receive queue must be unique, that is, you cannot assign more than one receive queue to the same VLAN tag priority. However, more than one VLAN tag priorities can be assigned to same receive queue. The settings in the PSRQ field is used for VLAN tagged receive packet routing to receive queues as well as for PFC based transit flow control. The received VLAN tagged receive packet route to receive queue that has the VLAN tag priority match. In PFC based transit flow control, PSRQ field corresponding to a particular receive queue enables VLAN tag priorities in the PFC packet transmitted when corresponding receive queue reach the threshold level.

### 75.9.5 Receive side routing from MAC to queues  <sub>(PDF p.3338)</sub>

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

### 75.9.6 Receive side arbitration between DMA and MTL  <sub>(PDF p.3339)</sub>

IP controller supports receive side arbitration between DMA and MTL. After the current packet processing completes, the DMA channel controller fetches the next descriptor and after the descriptor fetching completes, the DMA channel controller evaluates the amount of data to transfer to the Rx buffer on the basis of the programmed PBL and receive buffer length. Accordingly, it requests the MTL to transfer the data. After servicing the current request, the MTL receive queue arbitration scheme selects receive queue on the basis of the arbitration scheme (MTL_Operation_Mode[RAA]) and the weights programmed in queue <n> receive control register. The arbitration is done among queues for which DMA is ready to service. After the receive queue is selected, PBL amount of data is read out from that queue and route to the receive DMA channel on the basis of the receive channel selection criteria. The arbitration occur after every PBL data transfer completes and descriptors are ready for processing from at least one DMA channel.

### 75.9.7 Transit side arbitration between DMA and MTL  <sub>(PDF p.3339)</sub>

IP supports transit side arbitration between DMA and MTL. Transit DMA channels and transit queues are always mapped directly because the number of transit DMA channels are always equal to the number of transit queues in MTL. For instance, each transit DMA pushes data into its respective transit queue assigned to it. The data inside each transit queue is stored in packets. Therefore, if two DMAs are allowed to transfer data into the same queue, when a transit DMA starts a packet transfer, the other DMA cannot transfer data unless the previous packet is completely pushed-in. This means that the second DMA remains idle until the first packet is transferred. Hence, each DMA is always connected directly to its corresponding transit queue.

### 75.9.9 Queue modes  <sub>(PDF p.3339)</sub>

Transit and receive queues both handles the AV traffic. Queueing is based on WRR (Weighted round robin) or WSP (Weighted strict priority) algorithm for generic traffic. It is based on CBS (Credit Base Shaper) and SP (Strict Priority) algorithm for AV traffic.

The receive queue is configured for generic or AV based routing, which depends on the RXQ#EN field of corresponding queue. Queueing is done on the basis of the VLAN tag priority. The VLAN tag priority must match the PSRQ field of MAC_RxQ_Ctrl2. The receive packets can route to a particular DMA channel on the basis of the DCS field of perfectly-matched MAC address register. By default, the untagged packets in a generic traffic route to the receive queue specified in MAC_RxQ_Ctrl1[UPQ]. Queue 0 is the default value of MAC_RxQ_Ctrl1[UPQ]. You can override the default value with any other value, for the MAC_RxQ_Ctrl1[UPQ]. The AV control packets (tagged or untagged) route on the basis of MAC_RxQ_Ctrl1[AVCPQ]. The PTP over Ethernet packets route on the basis of MAC_RxQ_Ctrl1[PTPQ].

### 75.9.10 Queue priorities  <sub>(PDF p.3340)</sub>

You can program the priority of an receive queue in the corresponding field of MAC_RxQ_Ctrl2. Also, you must program the AV queue (high priority) as an higher priority than the best-effort queue (low priority).

## 75.10 TCP/IP Offloading Features  <sub>(PDF p.3362)</sub>

This section and all other sections, along with respective sub-sections are Synopsys Proprietary. Used with permission.

### 75.10.1 Transmit Checksum Offload Engine  <sub>(PDF p.3362)</sub>

The MAC has a Checksum Offload Engine (COE) to support checksum calculation and insertion in the Transmit path, using which, the software can offload the task of checksum insertion to the hardware. In the transmit path MAC calculates the checksum and inserts it in the Tx packet. This feature helps in reducing the load on the software and can improve the overall throughput of the system. This feature is supported for only Q0 queue. The checksum offload engine module supports two types of checksum calculation and insertion. The checksum engine can be controlled for each packet by setting the CIC bits (TDES3 Bits[17:16]). Note: The checksum for TCP, UDP, or ICMP is calculated over a complete packet, and then inserted into its corresponding header field. Because of this requirement, when this function is enabled, the Tx FIFO automatically operates in the store-and-forward mode even if IP is configured for Threshold (cut-through) mode.

#### 75.10.1.1 IP Header Checksum Engine  <sub>(PDF p.3362)</sub>

In IPv4 datagrams, the integrity of the header fields is indicated by the 16-bit Header Checksum field (the eleventh and twelfth bytes of the IPv4 datagram). The COE detects an IPv4 datagram when the Type field of Ethernet packet has the value 0x0800 and the Version field of IP datagram has the value 0x4. The checksum field of the input packet is ignored during calculation and replaced with the calculated value.

NOTE IPv6 headers do not have a checksum field. Therefore, the COE does not modify the IPv6 header fields.

The result of this IP header checksum calculation is indicated by the IP Header Error status bit in the Transmit status (Bit 0 in Table 19-12 on page 1330). This status bit is set whenever the values of the Ethernet Type field and the Version field of IP header are not consistent, or when the Ethernet packet does not have enough data, as indicated by the IP header Length field. In other words, this bit is set when an IP header error is asserted under the following circumstances:

- For IPv4 datagrams: — The received Ethernet type is 0x0800, but the Version field of IP header is not equal to 0x4. — The IPv4 Header Length field indicates a value less than 0x5 (20 bytes). — The total packet length is less than the value given in the IPv4 Header Length field.
- For IPv6 datagrams: — The Ethernet type is 0x86dd but the IP header Version field is not equal to 0x6. — The packet ends before the IPv6 header (40 bytes) or extension header (as given in the corresponding Header Length field in an extension header) is completely received.

#### 75.10.1.2 TCP/UDP/ICMP Checksum Engine  <sub>(PDF p.3363)</sub>

The TCP/UDP/ICMP Checksum Engine processes the IPv4 or IPv6 header (including extension headers) and determines whether the encapsulated payload is TCP, UDP, or ICMP. The checksum is calculated for the TCP, UDP, or ICMP payload and inserted into its corresponding field in the header. The Tx COE can work in the following two modes:
- The TCP, UDP, or ICMPv6 pseudo-header is not included in the checksum calculation and is assumed to be present in the Checksum field of the input packet. This engine includes the Checksum field in the checksum calculation, and then replaces the Checksum field with the final calculated checksum.
- The engine ignores the Checksum field, includes the TCP, UDP, or ICMPv6 pseudo-header data into the checksum calculation, and overwrites the checksum field with the final calculated value.

NOTE For ICMP-over-IPv4 packets, the Checksum field in the ICMP packet must always be 16'h0000 in both modes, because pseudo-headers are not defined for such packets. If it does not equal 16’h0000, an incorrect checksum may be inserted into the packet.

The result of this operation is indicated by the Payload Checksum Error status bit in the Transmit Status vector (Bit 12 in Table 19-3 on page 1324). This engine sets the Payload Checksum Error status bit when it detects that the packet has been forwarded to the MAC Transmitter engine in the store-and-forward mode without the end of packet (EOP) being written to the FIFO, or when the packet ends before the number of bytes indicated by the Payload Length field in the IP Header is received. When the packet is longer than the indicated payload length, the COE ignores them as stuff bytes, and no error is reported. When this engine detects the first type of error, it does not modify the TCP, UDP, or ICMP header. For the second error type, it still inserts the calculated checksum into the corresponding header field. Following table describes the functions supported by Transmit Checksum Offload engine based on the packet type. When the MAC does not insert the checksum, it is indicated as "No" in the table.

NOTE You should not enable checksum insertion for IPv4 or IPv6 packets that are greater than the frame size constraint specified in Description of Transmit Checksum Offload Engine because it may result in incorrect checksum insertion or unexpected behavior.

**Table 584. Transmit Checksum Offload Engine Functions for Different Packet Types**

```text
                                                                       Hardware IP   Hardware TCP/
Packet Type   headerchecksum insertion   UDPchecksum insertion

Non-IPv4 or IPv6 packet   No   No

IPv4 packet is greater than 1,522 bytes (2,000 bytes when   Yes   Yes
IEEE 802.3ad Support for 2K Packets is enabled in MAC) but
less than or equal to the frame size constraint specified in
Transmit Checksum Offload Engine.
```

**Table 584. Transmit Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                Hardware IP   Hardware TCP/
Packet Type   headerchecksum insertion   UDPchecksum insertion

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

IPv4 packet has 802.3ac tag (with C-VLAN Tag or S-VLAN Tag Yes   Yes
when enabled).

IPv6 packet has 802.3ac tag (with C-VLAN Tag or S-VLAN Tag Not applicable   Yes
when enabled).

IPv4 frames with security features (such as encapsulated   Yes   No
security payload)

IPv6 frames with security features (such as encapsulated   Not applicable   No
security payload)
```

### 75.10.2 Receive Checksum Offload Engine  <sub>(PDF p.3365)</sub>

IP provides the Checksum Offload Engine that is used to detect any error in an IPv4 or IPv6 packet in the receive path. The MAC verifies the checksum field of the received packet with the internally calculated checksum and provides the status. The Receive Checksum Offload engine is used to detect errors in IP packets by calculating the header checksum and further matching it with the received header checksum. This engine also identifies a TCP, UDP, or ICMP payload in received IP packets and calculates the checksum of such payloads appropriately. Here, both IPv4 and IPv6 packet in the received Ethernet packets are detected and processed for data integrity. The MAC receiver identifies IPv4 or IPv6 packets by checking for value 0x0800 or 0x86DD, respectively, in the Type field of the received Ethernet packet. This identification is applicable to single VLAN-tagged packets. It is also applicable to double VLAN-tagged packets when the Enable Double VLAN Processing option is selected and the EDVLP bit of the MAC_VLAN_Tag register is set. The Rx COE calculates the IPv4 header checksums and checks that they match the received IPv4 header checksums. The result of this operation (pass or fail) is given to the RFC module for insertion into the receive status word. The IP Header Error bit is set for any mismatch between the indicated payload type (Ethernet Type field) and the IP header version, or when the received packet does not have enough bytes, as indicated by the Length field of the IPv4 header (or when fewer than 20 bytes are available in an IPv4 or IPv6 header). This engine also identifies a TCP, UDP, or ICMP payload in the received IP datagrams (IPv4 or IPv6) and calculates the checksum of such payloads properly, as defined in the TCP, UDP, or ICMP specifications. This engine includes the TCP, UDP, or ICMPv6 pseudo-header bytes for checksum calculation and checks whether the received checksum field matches the calculated value. The result of this operation is given as a Payload Checksum Error bit in the receive status word. This status bit is also set if the length of the TCP, UDP, or ICMP payload does not match the expected payload length given in the IP header. Following table describes the functions supported by the Rx COE based on the packet type. When the payload of an IP packet is not processed (indicated as "No" in the table), the information (whether the checksum engine is bypassed or not) is given in the receive status.

NOTE The MAC does not append any payload checksum bytes to the received Ethernet packets.

**Table 585. Receive Checksum Offload Engine Functions for Different Packet Types**

```text
                                                                                           Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking

Non-IPv4 or IPv6   No   No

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
```

**Table 585. Receive Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                                  Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking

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
  • IPv4 packet in an IPv6 tunnel   • Not Applicable   • No
  • IPv6 packet in an IPv6 tunnel

IPv4 packet has 802.3ac tag (with   Yes   Yes
C-VLAN Tag or S-VLAN Tag
when enabled)

IPv6 packet has 802.3ac tag (with   Not Applicable   Yes
C-VLAN Tag or S-VLAN Tag
when enabled)

IPv4 frames with security   Yes   No
features (such as encapsulated
security payload)
```

**Table 585. Receive Checksum Offload Engine Functions for Different Packet Types (continued)**

```text
                                                                                      Hardware TCP/UDP/ICMP
Packet type   Hardware IP header checksum checking   checksum checking

IPv6 frames with security   Not Applicable   No
features (such as encapsulated
security payload)
```

Set the IPC bit of the MAC_Configuration register for enabling Receive Checksum offload.

## 75.11 MAC Management Counters  <sub>(PDF p.3367)</sub>

This section is Synopsys Proprietary. Used with permission. IP supports storing the statistics about the received and transmitted packets in registers that are accessible through the application/software. The MMC module maintains a set of registers for gathering statistics on the received and transmitted packets. The MMC counters are free running. For MMC register details, see registers "MMC_Control" to "MMC_Rx_FPE_Fragment_Cntr" in EMAC register descriptions.

## 75.12 Flow Control  <sub>(PDF p.3367)</sub>

This section and its sub-sections are Synopsys Proprietary. Used with permission.

### 75.12.1 Transmit Flow Control  <sub>(PDF p.3367)</sub>

The Transmit Flow Control involves transmitting Pause packets in full-duplex mode and backpressure in half-duplex mode to control the flow of packets from the remote end.

#### 75.12.1.1 Flow control in Full duplex mode  <sub>(PDF p.3367)</sub>

IP supports the IEEE802.3x Pause Packets. Pause packet structure is shown in the following table.

**Table 586. Pause Packet Fields**

```text
Field   Description

DA   Contains the special multicast address

SA   Contains the MAC address 0

Type   Contains 8808

MAC Control opcode   Contains 0001 for IEEE 802.3x Pause Control packets; 0101 for PFC packets

PT   Contains Pause time specified in the PT field of the MAC_Q#_Tx_Flow_Ctrl register
```

#### 75.12.1.2 Pause Packet Control  <sub>(PDF p.3367)</sub>

When the FCB bit is set, the MAC generates and transmits a single Pause packet. If the FCB bit is set again after the Pause packet transmission is complete, the MAC sends another Pause packet irrespective of whether the pause time is complete or not. To extend the pause or terminate the pause prior to the time specified in the previously-transmitted Pause packet, the application should program the Pause Time register with appropriate value and then again set the FCB bit.

#### 75.12.1.3 Flow Control in Half-Duplex Mode  <sub>(PDF p.3368)</sub>

In half-duplex mode, the MAC uses the deferral mechanism for the flow control (backpressure). When the application requests to stop receiving packets, the MAC sends a JAM pattern of 32 bytes when it senses a packet reception, provided the transmit flow control is enabled. This results in a collision and the remote station backs off. If the application requests a packet to be transmitted, it is scheduled and transmitted even when the backpressure is activated. If the backpressure is kept activated for a long time (and more than 16 consecutive collision events occur), the remote stations abort the transmission because of excessive collisions. Following table describes the flow control in the Tx path for Queue 0 based on the setting of the following bits:
- EHFC bit of MTL_RxQ0_Operation_Mode register
- TFE bit of MAC_Q0_Tx_Flow_Ctrl register
- DM bit of MAC_Configuration register Flow control is similar for all queues.

**Table 587. Tx MAC Flow Control**

```text
EHF
C   TFE   DM   Description

x   0   x   The MAC transmitter does not perform the flow control or backpressure operation.

0   1   0   The MAC transmitter performs back-pressure when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                        sideband signal sbd_flowctrl_i is 1.

1   1   0   The MAC transmitter performs back-pressure when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                        sideband signal sbd_flowctrl_i is 1. In addition, the MAC Tx performs back-pressure when Rx Queue level
                        crosses the threshold set by Bits[10:8] of MTL_RxQ0_Operation_Mode register.

0   1   1   The MAC transmitter sends the Pause packet when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                        sideband signal sbd_flowctrl_i is 1.

1   1   1   The MAC transmitter sends the Pause packet when Bit 0 of MAC_Q0_Tx_Flow_Ctrl register is set or the
                        sideband signal sbd_flowctrl_i is 1. In addition, the MAC Tx sends a Pause packet when Rx Queue level
                        crosses the threshold set by Bits[10:8] of MTL_RxQ0_Operation_Mode register.
```

#### 75.12.1.4 Enabling Transmit Flow Control  <sub>(PDF p.3368)</sub>

To independently enable Transmit Flow Control for each Tx queue, set the TFE bit in the MAC_Q#_Tx_Flow_Ctrl register.

### 75.12.2 Receive Flow Control  <sub>(PDF p.3368)</sub>

In the Receive path, the Flow Control is functional only in the full-duplex mode. If any Pause packet is received in the half-duplex mode, the packet is considered as a normal control packet.

NOTE Receive pause packets should have a frame size of 64 bytes.

The Receive Flow Control is implemented by the MAC based on the bit value of the respective register, and the destination address and different fields of the received packet. Following table describes the flow control in the Rx path based on the setting of the following bits:
- RFE bit of MAC_Rx_Flow_Ctrl register
- DM bit of MAC_Configuration register

**Table 588. Rx MAC Flow Control**

```text
RFE   DM   Description

0   x   The MAC receiver does not detect the received Pause packets.

1   0   The MAC receiver does not detect the received Pause packets but recognizes such packets as
                       Control packets.

1   1   The MAC receiver detects or processes the Pause packets and responds to such packets by stopping the
                       MAC transmitter.
```

#### 75.12.2.1 Enabling Receive Flow Control  <sub>(PDF p.3369)</sub>

To enable Pause Flow Control, set the RFE bit in the MAC_Rx_Flow_Ctrl register.

## 75.13 Loopback Mode  <sub>(PDF p.3369)</sub>

This section is Synopsys Proprietary. Used with permission. The MAC supports Loopback of transmitted packets to its receiver. The following are some guidelines for using the loopback mode:
- Enable loopback only with the full-duplex mode. In half-duplex mode, the carrier sense signal (crs) or collision (col) signal inputs get sampled which may result into issues such as packet dropping.
- If the loopback mode is enabled without connecting a PHY chip (for example, in FPGA setup), you should externally generate the Tx and Rx clocks and provide these clocks to the MAC.
- Do not loop back big packets. Big packets (>1522 bytes) may get corrupted in the loopback FIFO. To enable this feature, program the LM bit of the MAC_Configuration register. You can enable loopback for all PHY interfaces. The data is always looped back through internal asynchronous FIFO on to the internal Receive MII or GMII interface, irrespective of which PHY interface is selected. The loopback data is also passed through the corresponding transmit PHY interface block, on to the Ethernet line.

## 75.15 Descriptors  <sub>(PDF p.3373)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

### 75.15.1 Overview  <sub>(PDF p.3373)</sub>

The DMA in the Ethernet subsystem transfers data based on a linked list of descriptors. The application creates the descriptors in the system memory. The module supports the following two types of descriptors:
- Normal Descriptor: Normal descriptors are used for packet data and to provide control information applicable to the packets to be transmitted.
- Context Descriptor: Context descriptors are used to provide control information applicable to the packet to be transmitted. Each normal descriptor contains two buffers and two address pointers. These buffers enable the adapter port to be compatible with various types of memory management schemes.

NOTE There is no limit for the number of descriptors that can be used for a single packet.

### 75.15.2 Descriptor Structure  <sub>(PDF p.3373)</sub>

The module supports the ring structure for DMA descriptor as shown in the following figure.

Ring structure

Buffer 1 Descriptor 0 Buffer 2

Buffer 1 Descriptor 1 Buffer 2

Buffer 1 Descriptor 2 Buffer 2

Buffer 1 Descriptor n Buffer 2

**Figure 442. Descriptor Ring Structure**

In Ring structure, descriptors are separated by the Word, DWord, or LWord number programmed in the DSL field of the DMA_CH#_Control register. The application needs to program the total ring length, that is, the total number of descriptors in ring span in the following registers of a DMA channel:
- Transmit Descriptor Ring Length Register (DMA_CH#_TxDesc_Ring_Length)
- Receive Descriptor Ring Length Register (DMA_CH#_RxDesc_Ring_Length) The Descriptor Tail Pointer Register contains the pointer to the descriptor address (N). The base address and the current descriptor pointer decide the address of the current descriptor that the DMA can process. The descriptors up to one location less than the one indicated by the descriptor tail pointer (N – 1) are owned by the DMA. The DMA continues to process the descriptors until the following condition occurs: Current Descriptor Pointer == Descriptor Tail Pointer; The DMA goes into the Suspend mode when this condition occurs. The application must perform a write to the Descriptor Tail pointer register and update the tail pointer so that the following condition is true: Current Descriptor Pointer < Descriptor Tail Pointer; The DMA automatically wraps around the base address when the end of ring is reached, as shown in the following figure.

Descriptor base address

Current descriptor pointer

Wrap around the base address

(number of descriptors = 10) Descriptor ring length to start the ring Last descriptor that DMA owns Descriptor tail pointer

```text
Application owns   DMA owns
```

**Figure 443. DMA Descriptor Ring**

For descriptors owned by the application, the OWN bit of DES3 is reset to 0. For descriptors owned by the DMA, the OWN bit is set to 1. If the application has only one descriptor in the beginning, the application sets the last descriptor address (tail pointer) to Descriptor Base Address + 1. The DMA processes the first descriptor and then waits for the application to advance the tail pointer.

### 75.15.3 Transmit Descriptor  <sub>(PDF p.3375)</sub>

The DMA in the module requires at least one descriptor for a transmit packet. In addition to two buffers, two byte-count buffers, and two address pointers, the transmit descriptor has control fields which can be used to control the MAC operation on per-transmit packet basis. The Transmit Normal descriptor has two formats: Read format and Write-Back format

NOTE TSO Split header is not supported.

Software must not write same tail pointer addresses when DMA is in Suspended state before setting new descriptor(s) for further processing.

#### 75.15.3.1 Transmit Normal Descriptor (Read Format)  <sub>(PDF p.3375)</sub>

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

**Figure 444. Transmit Descriptor Read Format**

##### 75.15.3.1.1 TDES0 Normal Descriptor (Read Format)  <sub>(PDF p.3376)</sub>

**Table 589. TDES0 Normal Descriptor (Read Format)**

```text
Bit   Name   Description

31:0   BUF1AP   Buffer 1 Address Pointer or TSO Header Address Pointer
                      These bits indicate the physical address of Buffer 1. These bits indicate the TSO Header Address pointer
                      when the following bits are set:
                        • TSE bit of TDES3
                        • FD bit of TDES3
```

##### 75.15.3.1.2 TDES1 Normal Descriptor (Read Format)  <sub>(PDF p.3376)</sub>

**Table 590. TDES1 Normal Descriptor (Read Format)**

```text
Bit   Name   Description

31:0 BUF2AP   Buffer 2 or Buffer 1 Address Pointer
                     This bit indicates the physical address of Buffer 2 when a descriptor ring structure is used. There is no
                     limitation for the buffer address alignment.
                     In 40- or 48-bit addressing mode, these bits indicate the most-significant 8- or 16- bits of the Buffer 1
                     Address Pointer.
```

##### 75.15.3.1.3 TDES2 Normal Descriptor (Read Format)  <sub>(PDF p.3376)</sub>

**Table 591. TDES2 Normal Descriptor (Read Format)**

```text
31   30   29-16   15:14   13:0

IOC   TTSE/ TMWD   B2L   VTIR   HL or B1L
```

**Table 592. TDES2 Normal Descriptor (Read Format)**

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

##### 75.15.3.1.4 TDES3 Normal Descriptor (Read Format)  <sub>(PDF p.3377)</sub>

**Table 593. TDES2 Normal Descriptor (Read Format)**

```text
31   30   29   28   27:26   25:23   22:19   18   17:16   15   14:0

OWN   CTXT   FD   LD   CPC   SAIC   SLOTNUM or THL   TSE   CIC/TPL   TPL   FL/TPL
```

**Table 594. TDES3 Normal Descriptor (Read Format)**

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

**Table 594. TDES3 Normal Descriptor (Read Format) (continued)**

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

**Table 594. TDES3 Normal Descriptor (Read Format) (continued)**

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

##### 75.15.3.1.5 Transmit normal descriptor (write-back format)  <sub>(PDF p.3380)</sub>

The transmit descriptor write-back format includes timestamp low, timestamp high, OWN, and Status bits. The write-back format is applicable only for the last descriptor of the corresponding packet. Write 1 to the LD bit (TDES3[28]) in the descriptor where DMA writes back the status and timestamp information for the corresponding transmit packet. Figure 445 shows the transmit descriptor write-back format.

```text
                                           31   0

                                   TDES0   Timestamp low

                                   TDES1   Timestamp high

                                   TDES2   Reserved

                                                O
                                   TDES3   W   Status [30:0]
                                                N
```

**Figure 445. Transmit descriptor write-back format**

TDES0 normal descriptor (write-back format) Table 595 shows that this format is only applicable to the last descriptor of a packet.

**Table 595. TDES0 normal descriptor (write-back format)TDES0 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:0 TTSL   Transmit Packet Timestamp Low
                    DMA updates this field with least significant 32 bits of the timestamp captured for the corresponding transmit
                    packet. DMA writes the timestamp only if TTSE bit of TDES2 is 1 in the first descriptor of the packet. This field
                    has the timestamp only if you write 1 to the Last Segment bit (LS) in the descriptor and the Timestamp status
                    (TTSS) bit.
```

TDES1 normal descriptor (write-back format) Table 596 shows that this format is only applicable to the last descriptor of a packet.

**Table 596. TDES1 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:0 TTSH   Transmit Packet Timestamp High
                DMA updates this field with the most significant 32 bits of the timestamp captured for a corresponding transmit
                packet. DMA writes the timestamp only if the TTSE bit of TDES2 is 1 in the first descriptor of the packet. This
                field has the timestamp only if you write 1 to the Last Segment bit (LS) in the descriptor and Timestamp status
                (TTSS) bit.
```

TDES2 Normal Descriptor (Write-Back Format) This format is applicable only to the last descriptor of a packet.

**Table 597. TDES2 normal descriptor (write-back format)**

```text
Bit   Description

31:0   Reserved
```

TDES3 Normal Descriptor (Write-Back Format) This format is applicable only to the last descriptor of a packet.

**Table 598. TDES3 normal descriptor (write-back format)**

```text
31   30   29   28   27:18   17   16   15   14   13   12   11   10   9   8   7:4 3   2   1   0

OWN CTXT   FD LD Rsvd   TTSS   EUE   ES JT   FF   PCE   LoC NC   LC EC CC ED UF DB   IHE
```

**Table 599. TDES3 normal descriptor (write-back format)**

```text
Bit   Name   Description

31   OWN   Own Bit
                         When this field is 1, it indicates that the module DMA owns the descriptor. DMA write 0 to this field when
                         it completes the packet transmission. After the write-back is complete, this field is set to 'b0.

30   CTXT   Context Type
```

**Table 599. TDES3 normal descriptor (write-back format) (continued)**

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

**Table 599. TDES3 normal descriptor (write-back format) (continued)**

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

**Table 599. TDES3 normal descriptor (write-back format) (continued)**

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

#### 75.15.3.2 Transmit context descriptor  <sub>(PDF p.3384)</sub>

The transmit context descriptor can provide any time before a packet descriptor. The context is valid for the current packet and subsequent packets. The context descriptor provide the timestamps for one-step timestamp correction and VLAN tag ID for VLAN insertion feature. Write back is done on a context descriptor only to write 0 to OWN bit.

NOTE DMA internally store the VLAN tag IDs and MSS values which the application provides in a context descriptor with their corresponding valid bits set. DMA always passes the last valid VLAN tag to the MTL, when the outer or inner VLAN tag is provided with the valid bit set. The application cannot invalidate the valid VLAN tag which DMA stores. The VLAN tag is inserted or replaced based on the control inputs provided for the packet.

The inner VLAN tag control input is used only for the next packet that immediately follows the context descriptor. The application must provide a context descriptor before the normal descriptor of each packet for which DMA must use the inner VLAN tag control input.

Figure 446 shows the transmit context descriptor format.

```text
                                          31   0

                                  TDES0   Timestamp low [31:0]

                                  TDES1   Timestamp high [31:0]

                                  TDES2   Inner VLAN tag [31:16]   Reserved   Maximum segment

                                               O
                                  TDES3   W   Control [30:16]   VLAN tag [15:0]
                                               N
```

**Figure 446. Transmit context descriptor format**

##### 75.15.3.2.1 TDES0 context descriptor  <sub>(PDF p.3385)</sub>

Table 600 describes the TDES0 context descriptor format.

**Table 600. TDES0 context descriptor**

```text
Bit   Name   Description

31:0 TTSL   Transmit Packet Timestamp Low
                    For one-step correction, the driver can provide the lower 32 bits of timestamp in this descriptor word. DMA
                    uses this value as the low word for doing one-step timestamp correction. This field is valid only if the OSTC
                    and TCMSSV bits of TDES3 context descriptor are 1.
```

##### 75.15.3.2.2 TDES1 context descriptor  <sub>(PDF p.3385)</sub>

Table 601 describes the TDES1 context descriptor format.

**Table 601. TDES1 context descriptor**

```text
Bit   Name   Description

31:0 TTSH   Transmit Packet Timestamp High
                   For one-step correction, the driver can provide the upper 32 bits of timestamp in this descriptor. DMA uses this
                   value as the high word for doing one-step timestamp correction. This field is valid only if the OSTC and TCMSSV
                   bits of TDES3 context descriptor are 1.
```

##### 75.15.3.2.3 TDES2 context descriptor  <sub>(PDF p.3386)</sub>

Table 602 shows the TDES2 context descriptor format.

**Table 602. TDES2 context descriptor**

```text
Bit   Name   Description

31:16   IVT   Inner VLAN Tag
                     When the IVLTV bit of TDES3 context descriptor is 1 and the TCMSSV and OSTC bits of TDES3 context
                     descriptor becomes 0, it indicates that the TDES2[31:16] contains the inner VLAN tag to insert in the
                     subsequent transmit packets.

15:14   Rsvd   Reserved

13:0   MSS   TSO split header is not supported. The value of this bit is always zero.
```

##### 75.15.3.2.4 TDES3 context descriptor  <sub>(PDF p.3386)</sub>

**Table 603. TDES3 context descriptor**

```text
31   30   29:28   27   26   25:24   23   22:18   17   16   15:0

OWN   CTXT   Rsvd   OSTC   TCMSSV   Rsvd   CDE   Rsvd   IVLTV   VLTV   VT
```

Table 604 shows the TDES3 context descriptor format.

**Table 604. TDES3 context descriptor**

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

**Table 604. TDES3 context descriptor (continued)**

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

**Table 604. TDES3 context descriptor (continued)**

```text
Bit   Name   Description

16   VLTV   VLAN Tag Valid
                   When this field is 1, it indicates that VT field of TDES3 is valid.

15:0   VT   VLAN Tag
                   Contains the VLAN tag to insert or replace in the packet. This field is used as VLAN tag only when
                   MAC_VLAN_Incl[VLTI] becomes 0.
```

### 75.15.4 Receive descriptor  <sub>(PDF p.3388)</sub>

DMA in the module reads a descriptor only if the tail pointer is different from the base pointer or current pointer. It is recommended to have a descriptor ring with a length that accommodates at least two complete packets which MAC receives. Otherwise, the performance of DMA is impacted because of the unavailability of the descriptors. In such situations, the RxFIFO in MTL becomes full and starts dropping packets. The following receive descriptors are present:
- Normal descriptors
- Context descriptors You can prepare all the receive descriptors and give to DMA as normal descriptors with the content as shown in receive normal descriptor (read format). DMA reads this descriptor and the receive DMA closes the descriptor with the corresponding packet status after transferring a received packet (or part of) to the buffers indicated by the descriptor. The receive normal descriptor (write-back format) describes the format of this status. For some packets, only the normal descriptor bits cannot write the complete status. For such packets, the receive DMA writes the extended status to the next descriptor (without processing or using the buffers or pointers embedded in that descriptor). Receive context descriptor describes the descriptor write back format and content.

#### 75.15.4.1 Receive normal descriptor (read format)  <sub>(PDF p.3388)</sub>

The read format for a receive normal descriptor is made up of the following:
- A header or buffer 1 address
- Reserved field
- Payload or buffer 2 or next descriptor address
- A 30-bit reserved field
- OWN bit
- An interrupt field Figure 447 shows the read format for a receive normal descriptor.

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

**Figure 447. Receive normal descriptor read format**

NOTE In the receive descriptor (read format), if the buffer address field is all zeros, the module does not transfer data to that buffer and skips to the next buffer or next descriptor.

##### 75.15.4.1.1 RDES0 normal descriptor (read format)  <sub>(PDF p.3389)</sub>

Table 605 shows the RDES0 normal descriptor read format.

**Table 605. RDES0 normal descriptor (read format)**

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

##### 75.15.4.1.2 RDES1 normal descriptor (read format)  <sub>(PDF p.3389)</sub>

Table 606 shows the RDES1 normal descriptor read format.

**Table 606. RDES1 normal descriptor (read format)**

```text
Bit   Name   Description

31:0 Reserved   Contains the most-significant 32 bits of the buffer 1 address pointer in 64-bit Addressing mode. Otherwise,
     or   this field is reserved.
     BUF1AP
```

##### 75.15.4.1.3 RDES2 normal descriptor (read format)  <sub>(PDF p.3389)</sub>

Table 607 shows the RDES2 normal descriptor read format.

**Table 607. RDES2 normal descriptor (read format)**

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

##### 75.15.4.1.4 RDES3 normal descriptor (read format)  <sub>(PDF p.3390)</sub>

Following table describes the RDES3 normal descriptor read format.

```text
31   30   19-26   25   24   23:0

OWN   IOC   Rsvd   BUF2V   BUF1V   Rsvd
```

**Table 608. RDES3 normal descriptor (read format)**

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

**Table 608. RDES3 normal descriptor (read format) (continued)**

```text
Bit   Name   Description
```

The application must write 1 to this field, if DMA uses the address to which the buffer 1 address in RDES1 points to write the received packet data.

```text
23:0   Rsvd   Reserved
```

##### 75.15.4.1.5 Receive normal descriptor (write-back format)  <sub>(PDF p.3391)</sub>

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

**Figure 448. Receive normal descriptor (write-back format)**

NOTE When you enables the flexible receive parser, RDES2[31:16] indicates the parser status, and not the MAC filter status. The MAC filter status is not available when flexible receive parser is enabled.

###### 75.15.4.1.5.1 RDES0 normal descriptor (write-back format)  <sub>(PDF p.3391)</sub>

Table 609 shows the write-back format for the RDES0 normal descriptor.

**Table 609. RDES0 normal descriptor (write-back format)**

```text
Bit   Name   Description

31:16 IVT   Inner VLAN Tag
                   Contains the inner VLAN tag of the received packet if the RS0V bit of RDES3 = 1.
                   This field is valid only when you enables the double VLAN tag processing and VLAN tag stripping.

15:0   OVT   Outer VLAN Tag
                   Contains the outer VLAN tag of the received packet if the RS0V bit of RDES3 = 1.
```

###### 75.15.4.1.5.2 RDES1 normal descriptor (write-back format)  <sub>(PDF p.3391)</sub>

The status fields in the write-back format are valid only for the last descriptor (RDES3[28] = 1). Following table provide the details of the write-back format for RDES1 normal descriptor.

```text
31:16   15   14   13   12   11:8   7   6   5   4   3   2:0

OPC   TD   TSA   PV   PFT   PMT   IPCE   IPCB   IPV6   IPV4   IPHE   PT
```

**Table 610. RDES1 normal descriptor (write-back format)**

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

**Table 610. RDES1 normal descriptor (write-back format) (continued)**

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

**Table 610. RDES1 normal descriptor (write-back format) (continued)**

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

###### 75.15.4.1.5.3 RDES2 normal descriptor (Write-back format)  <sub>(PDF p.3394)</sub>

```text
31:29   28   27   26:19   18   17   16   15   14   13:11   10   9:0

L3L4FM   L4FM   L3FM   MADRM   HF   DAF   SAF   OTS   ITS   Rsvd   ARPNR   HL
```

**Table 611. RDES2 normal descriptor (Write-back format)**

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

**Table 611. RDES2 normal descriptor (Write-back format) (continued)**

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

**Table 611. RDES2 normal descriptor (Write-back format) (continued)**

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

###### 75.15.4.1.5.4 RDES3 normal descriptor (Write-back format)  <sub>(PDF p.3396)</sub>

Following table describes the write-back format for the RDES3 normal descriptor.

```text
31   30   29   28   27   26   25   24   23   22   21   20   19   18:16   15   14:0

OWN   CTXT   FD   LD   RS2V   RS1V   RS0V   CE   GP   RWT   OE   RE   DE   LT   ES   PL
```

**Table 612. RDES3 normal descriptor (Write-back format)**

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

**Table 612. RDES3 normal descriptor (Write-back format) (continued)**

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

**Table 612. RDES3 normal descriptor (Write-back format) (continued)**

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

##### 75.15.4.1.6 Receive context descriptor  <sub>(PDF p.3399)</sub>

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

**Figure 449. Receive context descriptor format**

###### 75.15.4.1.6.1 RDES0 context descriptor  <sub>(PDF p.3400)</sub>

**Table 613. RDES0 context descriptor**

```text
Bit   Name   Description

31:0 RTSL   Receive Packet Timestamp Low
               DMA updates this field with least significant 32-bits of the timestamp captured for the corresponding receive
               packet. When this field and the RTSH field of RDES1 show all-ones value, you must consider the timestamp
               as corrupt.
```

###### 75.15.4.1.6.2 RDES1 context descriptor  <sub>(PDF p.3400)</sub>

**Table 614. RDES1 context descriptor**

```text
Bit   Field   Description

31:0 RTSH   Receive Packet Timestamp High
                   DMA updates this field with the most significant 32-bits of the timestamp captured for the corresponding receive
                   packet. When this field and the RTSL field of RDES0 show all-ones value, you must consider the timestamp
                   as corrupt.
```

###### 75.15.4.1.6.3 RDES2 context descriptor  <sub>(PDF p.3400)</sub>

**Table 615. RDES2 context descriptor**

```text
Bit   Description

31:0   Reserved
```

###### 75.15.4.1.6.4 RDES3 context descriptor  <sub>(PDF p.3400)</sub>

```text
31   30   29   28:0

OWN   CTXT   DE   Rsvd
```

**Table 616. RDES3 context descriptor**

```text
Bit   Name   Description

31   OWN   Own Bit
                    When this field is 1, it indicates that DMA owns the descriptor. When this field becomes 0, it indicates that the
                    application owns the descriptor. DMA clears this field when either of these conditions is true:
                      • DMA completes the packet reception.
                      • The buffers associated with the descriptor are full.

30   CTXT   Receive Context Descriptor
```

**Table 616. RDES3 context descriptor (continued)**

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

## 75.16 Programming  <sub>(PDF p.3404)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. This section provides the instructions for initializing the DMA or MAC registers in the proper sequence.

### 75.16.1 Initializing DMA  <sub>(PDF p.3404)</sub>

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

### 75.16.2 Initializing MTL registers  <sub>(PDF p.3405)</sub>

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

### 75.16.3 Initializing MAC  <sub>(PDF p.3406)</sub>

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

### 75.16.4 Performing normal receive and transmit operation  <sub>(PDF p.3406)</sub>

During normal operation of the module, read the normal and transmit interrupts, poll the descriptors, suspend the DMA (if it does not own descriptors), and read the values of the current host transmitter or receiver descriptor pointers for debugging. For normal operation, perform these steps:
1. Read the interrupt status for normal transmit and receive interrupts. Then poll the descriptors, read the status of the descriptor which the host owns (either transmit or receive).
2. Set appropriate values for the descriptors, ensure that the DMA owns the transmit and receive descriptors to resume the data transmission and reception.
3. If DMA does not own the descriptors (or no descriptor is available), DMA enters into SUSPEND state. The transmission or reception can resume by freeing the descriptors and writing the descriptor tail pointer to Tx/Rx tail pointer register (DMA_CH[n]_TxDesc_Tail_Pointer and DMA_CH[n]_RxDesc_Tail_Pointer).
4. Read the current host transmitter or receiver descriptor address pointer values for the debug process (DMA_CH[n]_Current_App_TxDesc and DMA_CH[n]_Current_App_RxDesc register).
5. Read the current host transmit buffer address pointer and receive buffer address pointer values for the debug process (Register DMA_CH[n]_Current_App_TxBuffer and DMA_CH[n]_Cur-rent_App_RxBuffer).

### 75.16.5 Stopping and starting transmission  <sub>(PDF p.3406)</sub>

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

### 75.16.6 Programming guidelines for switching to new descriptor list in RxDMA  <sub>(PDF p.3407)</sub>

Switching to a new descriptor list is different in the receive DMA as compared to the transit DMA. It is permitted when the RxDMA is in SUSPEND state as described below:
- RxDMA prepares the descriptors in advance.
- If the RxDMA goes to SUSPEND state because the descriptors are not available, a major failure occurs (you are not able to free the filled-up descriptors or buffers). If this issue does not rectify immediately, frames will be lost because of an RxFIFO overflow. Therefore, you can create a new descriptor list and program the RxDMA to start using it immediately, without going into STOP state.

### 75.16.7 Programming guidelines for multi-channel multi-queuing  <sub>(PDF p.3407)</sub>

#### 75.16.7.1 Transmit  <sub>(PDF p.3407)</sub>

1. Program the transmit queue size in TQS field of MTL_TxQ[n]_Operation_Mode register. Based on the value programmed in TQS field, you can determine the queue size. In the transmit operation, the number of channels is equal to the number of the queues, because of this reason, the channel-to-queue mapping is fixed.
2. Enable the queue in TXQEN in the corresponding MTL_TxQ[n]_Operation_Mode register to use the queue. In DMA configurations, enable the ST field of DMA_CH[n]_Tx_Con-trol register and corresponding TXQEN in MTL_TxQ[n]_Operation Mode register.
3. Program the scheduling method in MTL_Operation_Mode[SCHALG].
4. Program MTL_TxQ[n]_Quantum_Weight register for DCB queue per the selected algorithm. In case of CBS algorithm in AVB queues program the MTL_TxQ[n]_ETS_Control, MTL_TxQ[n]_SendSlopeCredit, MTL_TxQ[n]_HiCredit, and MTL_TxQ[n]_LoCredit registers as required.
5. Program the MAC_TxQ_Prty_Map0 register to assign a fixed priority to the queue, if DCB is enabled and PFC function is required. You can use this assigned priority to determine if the corresponding queue must stop transmitting packet on the basis of the received PFC packet.

#### 75.16.7.2 Receive  <sub>(PDF p.3407)</sub>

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
   - e. In dynamic channel mapping, the value of DCS field in the lowest MAC address register the decides the routing of a packet to a specific RxDMA channel.

##### 75.16.7.2.1 Programming guidelines for recovering from DMA channel failure  <sub>(PDF p.3408)</sub>

When the DMA channel issues a bus error, follow these steps to recover from the failure. Recovering from the receive DMA channel failure. Perform these steps if you get bus error in the receive DMA channel:
1. Write 1 to DMA_CH0_Rx_Control[RPF]. This flushes all the packets one after the other. This step is optional. However, writing 1 to this field prevents head-of-line blocking in the receive queues when packets sent to the RXDMA are stopped due to the bus error.
2. Re-program the specific registers of the DMA channel.
3. Start the DMA channel. Recovering from the transmit DMA channel failure.
1. Stop the specific DMA channel, even if it is in active state.
2. Flush the corresponding MTL queue.
3. Re-program the specific registers of the DMA channel.
4. Start the DMA channel.

NOTE Due to the known limitations in the design, reprogramming the DMA channel registers might not be always successful in recovering from a bus error. If the module is not fully functional after reprogramming the DMA, you can issue a soft reset to recover from the bus error.

### 75.16.8 Programming guidelines for GMII link state transitions  <sub>(PDF p.3409)</sub>

#### 75.16.8.1 Transmit and receive clocks running when link down  <sub>(PDF p.3409)</sub>

Perform these steps when the link is down but the transmit and receive clocks are running:

NOTE The steps are provided for channel 0.

1. Write 0 to bit 0 (ST) of DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register to disable the transmit DMA (if applicable).
2. Write 0 to MAC_Configuration[RE] to disable the MAC receiver.
3. Wait for any previous frame transmissions to complete. You can check this by reading the appropriate fields of MTL_TxQ0_Debug (MTL_TxQ0_Debug[TRCSTS] is not 01) or, flush the Tx FIFO for faster empty operation.
4. Write 0 to MAC_Configuration[TE] to disable the MAC transmitter.
5. Make sure that both the transit queue and receive queue are empty (MTL_TxQ0_Debug[TXQSTS] and MTL_RxQ0_Debug[RXQSTS] are 0).
6. Read the PHY registers to know the latest configuration and accordingly program the MAC registers, after the link is up.
7. Start the transit DMA to restart the operation, and then enable the MAC transmitter and receiver. You do not disable the receive DMA because the receiver is disabled and the FIFO does not get any data in the receive FIFO.

#### 75.16.8.2 Transmit and receive clocks stopped when link down  <sub>(PDF p.3409)</sub>

Perform these steps when the link is down and the transmit and receive clocks are stopped:

NOTE The steps are provided for channel 0.

1. Write 0 to MAC_Configuration[RE] and MAC_Configuration[TE] to disable the MAC transmitter and receiver. This does not take effect immediately as the clocks are absent.
2. Wait until the link is up and the clocks are restored.
3. Wait for the transfer of any partial frame, if any to complete at time of stopping of the transmit or receive clock. To check this, read MAC_Debug (should be all-zero). Some old packets may still remain in the TXFIFO because the MAC transmitter is stopped.
4. Read the PHY registers to know the latest operating mode and accordingly program the MAC registers.
5. Write 1 to MAC_Configuration[RE] and MAC_Configuration[TE] to restart the MAC transmitter and receiver.

## 75.17 EMAC register descriptions  <sub>(PDF p.3418)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission.

NOTE This chip has 16 KB allocated per Ethernet controller for configuration space. EMAC uses only 8 KB of this memory and the remaining 8 KB is reserved for future use. Writing to the reserved memory may lead to unintended behavior.

### 75.17.1 EMAC memory map  <sub>(PDF p.3419)</sub>

**Base addresses**

- EMAC base address: 4048_0000h

"Detail" column: `main` = described in this file, `adv` = optional feature, described in the matching *_advanced.md file.

| Offset | Register | Width | Access | Reset | Detail |
|---|---|---|---|---|---|
| `0h` | MAC Configuration (MAC_Configuration) | 32 | RW | `0000_8000h` | main |
| `4h` | MAC Extended Configuration (MAC_Ext_Configuration) | 32 | RW | `0000_0000h` | main |
| `8h` | MAC Packet Filter (MAC_Packet_Filter) | 32 | RW | `0000_0000h` | main |
| `Ch` | MAC Watchdog Timeout (MAC_Watchdog_Timeout) | 32 | RW | `0000_0000h` | main |
| `10h` | MAC Hash Table First 32 Bits (MAC_Hash_Table_Reg0) | 32 | RW | `0000_0000h` | main |
| `14h` | MAC Hash Table Second 32 Bits (MAC_Hash_Table_Reg1) | 32 | RW | `0000_0000h` | main |
| `50h` | MAC VLAN Tag (MAC_VLAN_Tag) | 32 | RW | `0000_0000h` | adv |
| `50h` | MAC VLAN Tag Control (MAC_VLAN_Tag_Ctrl) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Data (MAC_VLAN_Tag_Data) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 0 (MAC_VLAN_Tag_Filter0) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 1 (MAC_VLAN_Tag_Filter1) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 2 (MAC_VLAN_Tag_Filter2) | 32 | RW | `0000_0000h` | adv |
| `54h` | MAC VLAN Tag Filter 3 (MAC_VLAN_Tag_Filter3) | 32 | RW | `0000_0000h` | adv |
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
| `90h` | MAC Receive Flow Control (MAC_Rx_Flow_Ctrl) | 32 | RW | `0000_0000h` | main |
| `94h` | MAC RxQ Control 4 (MAC_RxQ_Ctrl4) | 32 | RW | `0000_0000h` | main |
| `A0h` | MAC RxQ Control 0 (MAC_RxQ_Ctrl0) | 32 | RW | `0000_0000h` | main |
| `A4h` | Receive Queue Control 1 (MAC_RxQ_Ctrl1) | 32 | RW | `0000_0000h` | main |
| `A8h` | MAC RxQ Control 2 (MAC_RxQ_Ctrl2) | 32 | RW | `0000_0000h` | main |
| `B0h` | MAC Interrupt Status (MAC_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `B4h` | MAC Interrupt Enable (MAC_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `B8h` | MAC Rx Transmit Status (MAC_Rx_Tx_Status) | 32 | R | `0000_0000h` | main |
| `110h` | MAC Version (MAC_Version) | 32 | R | `0000_1051h` | main |
| `114h` | MAC Debug (MAC_Debug) | 32 | R | `0000_0000h` | main |
| `11Ch` | MAC Hardware Feature 0 (MAC_HW_Feature0) | 32 | R | `0E09_5135h` | main |
| `120h` | MAC Hardware Feature 1 (MAC_HW_Feature1) | 32 | R | `2118_29A6h` | main |
| `124h` | MAC Hardware Feature 2 (MAC_HW_Feature2) | 32 | R | `0404_1041h` | main |
| `128h` | MAC Hardware Feature 3 (MAC_HW_Feature3) | 32 | R | `2C37_0E31h` | main |
| `140h` | MAC DPP FSM Interrupt Status (MAC_DPP_FSM_Interrupt_Status) | 32 | R | `0000_0000h` | adv |
| `148h` | MAC FSM Control (MAC_FSM_Control) | 32 | RW | `0000_0000h` | adv |
| `14Ch` | MAC FSM ACT Timer (MAC_FSM_ACT_Timer) | 32 | RW | `0000_0000h` | adv |
| `150h` | SCS_REG 1 (SCS_REG1) | 32 | RW | `0000_0000h` | adv |
| `200h` | MAC MDIO Address (MAC_MDIO_Address) | 32 | RW | `0000_0000h` | main |
| `204h` | MAC MDIO Data (MAC_MDIO_Data) | 32 | RW | `0000_0000h` | main |
| `230h` | MAC CSR Software Control (MAC_CSR_SW_Ctrl) | 32 | RW | `0000_0000h` | main |
| `234h` | MAC FPE Control STS (MAC_FPE_CTRL_STS) | 32 | RW | `0000_0000h` | adv |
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
| `728h` | Transmit 65 To 127 Octet Packets Good Bad (Tx_65To127Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `72Ch` | Transmit 128 To 255 Octet Packets Good Bad (Tx_128To255Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `730h` | Transmit 256 To 511 Octet Packets Good Bad (Tx_256To511Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `734h` | Transmit 512 To 1023 Octet Packets Good Bad (Tx_512To1023Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `738h` | Transmit 1024 To Max Octet Packets Good Bad (Tx_1024ToMaxOctets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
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
| `7B0h` | Receive 65-127 Octets Packets Good Bad (Rx_65To127Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7B4h` | Receive 128-255 Octets Packets Good Bad (Rx_128To255Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7B8h` | Receive 256-511 Octets Packets Good Bad (Rx_256To511Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7BCh` | Receive 512-1023 Octets Packets Good Bad (Rx_512To1023Octets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
| `7C0h` | Receive 1024 To Max Octets Good Bad (Rx_1024ToMaxOctets_Packets_Good_Bad) | 32 | R | `0000_0000h` | adv |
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
| `930h` | MAC L3 L4 Control 1 (MAC_L3_L4_Control1) | 32 | RW | `0000_0000h` | adv |
| `934h` | MAC Layer 4 Address 1 (MAC_Layer4_Address1) | 32 | RW | `0000_0000h` | adv |
| `940h` | MAC Layer 3 Address 0 Reg 1 (MAC_Layer3_Addr0_Reg1) | 32 | RW | `0000_0000h` | adv |
| `944h` | MAC Layer 3 Address 1 Reg 1 (MAC_Layer3_Addr1_Reg1) | 32 | RW | `0000_0000h` | adv |
| `948h` | MAC Layer 3 Address 2 Reg 1 (MAC_Layer3_Addr2_Reg1) | 32 | RW | `0000_0000h` | adv |
| `94Ch` | MAC Layer 3 Address 3 Reg 1 (MAC_Layer3_Addr3_Reg1) | 32 | RW | `0000_0000h` | adv |
| `960h` | MAC L3 L4 Control 2 (MAC_L3_L4_Control2) | 32 | RW | `0000_0000h` | adv |
| `964h` | MAC Layer 4 Address 2 (MAC_Layer4_Address2) | 32 | RW | `0000_0000h` | adv |
| `970h` | MAC Layer 3 Address 0 Reg 2 (MAC_Layer3_Addr0_Reg2) | 32 | RW | `0000_0000h` | adv |
| `974h` | MAC Layer 3 Address 1 Reg 2 (MAC_Layer3_Addr1_Reg2) | 32 | RW | `0000_0000h` | adv |
| `978h` | MAC Layer 3 Address 2 Reg 2 (MAC_Layer3_Addr2_Reg2) | 32 | RW | `0000_0000h` | adv |
| `97Ch` | MAC Layer 3 Address 3 Reg 2 (MAC_Layer3_Addr3_Reg2) | 32 | RW | `0000_0000h` | adv |
| `990h` | MAC L3 L4 Control 3 (MAC_L3_L4_Control3) | 32 | RW | `0000_0000h` | adv |
| `994h` | MAC Layer 4 Address 3 (MAC_Layer4_Address3) | 32 | RW | `0000_0000h` | adv |
| `9A0h` | MAC Layer 3 Address 0 Reg 3 (MAC_Layer3_Addr0_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9A4h` | MAC Layer 3 Address 1 Reg 3 (MAC_Layer3_Addr1_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9A8h` | MAC Layer 3 Address 2 Reg 3 (MAC_Layer3_Addr2_Reg3) | 32 | RW | `0000_0000h` | adv |
| `9ACh` | MAC Layer 3 Address 3 Reg 3 (MAC_Layer3_Addr3_Reg3) | 32 | RW | `0000_0000h` | adv |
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
| `B64h` | MAC Timestamp Engress Correction In Subnanoseconds (MAC_Timestamp_Egress_Corr_Subnanosec) | 32 | RW | `0000_0000h` | adv |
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
| `C08h` | MTL Debug Control (MTL_DBG_CTL) | 32 | RW | `0000_0000h` | main |
| `C0Ch` | MTL Debug Status (MTL_DBG_STS) | 32 | RW | `0000_0018h` | main |
| `C10h` | MTL FIFO Debug Data (MTL_FIFO_Debug_Data) | 32 | RW | `0000_0000h` | main |
| `C20h` | MTL Interrupt Status (MTL_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `C30h` | MTL Receive Queue DMA Map 0 (MTL_RxQ_DMA_Map0) | 32 | RW | `0000_0000h` | main |
| `C40h` | MTL TBS Control (MTL_TBS_CTRL) | 32 | RW | `0000_0000h` | adv |
| `C50h` | MTL EST Control (MTL_EST_Control) | 32 | RW | `0000_0000h` | adv |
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
| `CC0h` | MTL ECC Control (MTL_ECC_Control) | 32 | RW | `0000_000Fh` | adv |
| `CC4h` | MTL Safety Interrupt Status (MTL_Safety_Interrupt_Status) | 32 | R | `0000_0000h` | adv |
| `CC8h` | MTL ECC Interrupt Enable (MTL_ECC_Interrupt_Enable) | 32 | RW | `0000_1111h` | adv |
| `CCCh` | MTL ECC Interrupt Status (MTL_ECC_Interrupt_Status) | 32 | RW | `0000_0000h` | adv |
| `CD0h` | MTL ECC Error Status (MTL_ECC_Err_Sts_Rctl) | 32 | RW | `0000_0000h` | adv |
| `CD4h` | MTL ECC Error Address Status (MTL_ECC_Err_Addr_Status) | 32 | R | `0000_0000h` | adv |
| `CD8h` | MTL ECC Error Control Status (MTL_ECC_Err_Cntr_Status) | 32 | R | `0000_0000h` | adv |
| `CE0h` | MTL DPP Control (MTL_DPP_Control) | 32 | RW | `0000_0003h` | adv |
| `D00h` | MTL Tx Queue 0 Operation Mode (MTL_TxQ0_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D04h` | MTL Tx Queue 0 Underflow (MTL_TxQ0_Underflow) | 32 | R | `0000_0000h` | main |
| `D08h` | MTL Tx Queue 0 Debug (MTL_TxQ0_Debug) | 32 | R | `0000_0000h` | main |
| `D14h` | MTL Tx Queue 0 ETS Status (MTL_TxQ0_ETS_Status) | 32 | R | `0000_0000h` | adv |
| `D18h` | MTL Tx Queue Quantum Weight (MTL_TxQ0_Quantum_Weight) | 32 | RW | `0000_0000h` | main |
| `D2Ch` | MTL Queue 0 Interrupt Control Status (MTL_Q0_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | main |
| `D30h` | MTL Rx Queue 0 Operation Mode (MTL_RxQ0_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D34h` | MTL Rx Queue Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt) | 32 | R | `0000_0000h` | main |
| `D38h` | MTL Rx Queue 0 Debug (MTL_RxQ0_Debug) | 32 | R | `0000_0000h` | main |
| `D3Ch` | MTL Rx Queue 0 Control 0 (MTL_RxQ0_Control) | 32 | RW | `0000_0000h` | main |
| `D40h` | MTL Tx Queue 1 Operation Mode (MTL_TxQ1_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D44h` | MTL Tx Queue 1 Underflow (MTL_TxQ1_Underflow) | 32 | R | `0000_0000h` | main |
| `D48h` | MTL Tx Queue 1 Debug (MTL_TxQ1_Debug) | 32 | R | `0000_0000h` | main |
| `D50h` | MTL Tx Queue 1 ETS Control (MTL_TxQ1_ETS_Control) | 32 | RW | `0000_0000h` | adv |
| `D54h` | MTL Tx Queue 1 ETS Status (MTL_TxQ1_ETS_Status) | 32 | R | `0000_0000h` | adv |
| `D58h` | MTL Tx Queue 1 Quantum Weight (MTL_TxQ1_Quantum_Weight) | 32 | RW | `0000_0000h` | main |
| `D5Ch` | MTL Tx Queue 1 Sendslope Credit (MTL_TxQ1_SendSlopeCredit) | 32 | RW | `0000_0000h` | adv |
| `D60h` | MTL Tx Queue 1 HiCredit (MTL_TxQ1_HiCredit) | 32 | RW | `0000_0000h` | adv |
| `D64h` | MTL Tx Queue 1 LoCredit (MTL_TxQ1_LoCredit) | 32 | RW | `0000_0000h` | adv |
| `D6Ch` | MTL Queue 1 Interrupt Control Status (MTL_Q1_Interrupt_Control_Status) | 32 | RW | `0000_0000h` | main |
| `D70h` | MTL Rx Queue 1 Operation Mode (MTL_RxQ1_Operation_Mode) | 32 | RW | `0000_0000h` | main |
| `D74h` | MTL Rx Queue 1 Missed Packet Overflow Counter (MTL_RxQ1_Missed_Packet_Overflow_Cnt) | 32 | R | `0000_0000h` | main |
| `D78h` | MTL Rx Queue 1 Debug (MTL_RxQ1_Debug) | 32 | R | `0000_0000h` | main |
| `D7Ch` | MTL Rx Queue 1 Control (MTL_RxQ1_Control) | 32 | RW | `0000_0000h` | main |
| `1000h` | DMA Mode (DMA_Mode) | 32 | RW | `0000_0000h` | main |
| `1004h` | DMA System Bus Mode (DMA_SysBus_Mode) | 32 | RW | `0000_0000h` | main |
| `1008h` | DMA Interrupt Status (DMA_Interrupt_Status) | 32 | R | `0000_0000h` | main |
| `100Ch` | DMA Debug Status 0 (DMA_Debug_Status0) | 32 | R | `0000_0000h` | main |
| `1050h` | DMA TBS Control (DMA_TBS_CTRL) | 32 | RW | `0000_0000h` | adv |
| `1080h` | DMA Safety Interrupt Status (DMA_Safety_Interrupt_Status) | 32 | R | `0000_0000h` | adv |
| `1100h` | DMA Channel 0 Control (DMA_CH0_Control) | 32 | RW | `0000_0000h` | main |
| `1104h` | DMA Channel Tx Control (DMA_CH0_Tx_Control) | 32 | RW | `0000_0000h` | main |
| `1108h` | DMA Channel Rx Control (DMA_CH0_Rx_Control) | 32 | RW | `0000_0000h` | main |
| `1114h` | DMA Channel 0 Tx Descriptor List Address (DMA_CH0_TxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `111Ch` | DMA Channel 0 Rx Descriptor List Address (DMA_CH0_RxDesc_List_Address) | 32 | RW | `0000_0000h` | main |
| `1120h` | DMA Channel 0 Tx Descriptor Tail Pointer (DMA_CH0_TxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `1128h` | DMA Channel 0 Rx Descriptor List Pointer (DMA_CH0_RxDesc_Tail_Pointer) | 32 | RW | `0000_0000h` | main |
| `112Ch` | DMA Channel 0 Tx Descriptor Ring Length (DMA_CH0_TxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
| `1130h` | DMA Channel 0 Rx Descriptor Ring Length (DMA_CH0_RxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
| `1134h` | DMA Channel 0 Interrupt Enable (DMA_CH0_Interrupt_Enable) | 32 | RW | `0000_0000h` | main |
| `1138h` | DMA Channel 0 Rx Interrupt Watchdog Timer (DMA_CH0_Rx_Interrupt_Watchdog_Timer) | 32 | RW | `0000_0000h` | main |
| `113Ch` | DMA Channel 0 Slot Function Control Status (DMA_CH0_Slot_Function_Control_Status) | 32 | RW | `0000_07C0h` | main |
| `1144h` | DMA Channel 0 Current Application Transmit Descriptor (DMA_CH0_Current_App_TxDesc) | 32 | R | `0000_0000h` | main |
| `114Ch` | DMA Channel 0 Current Application Receive Descriptor (DMA_CH0_Current_App_RxDesc) | 32 | R | `0000_0000h` | main |
| `1154h` | DMA Channel 0 Current Application Transmit Descriptor (DMA_CH0_Current_App_TxBuffer) | 32 | R | `0000_0000h` | main |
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
| `11B0h` | DMA Channel 1 Rx Descriptor Ring Length (DMA_CH1_RxDesc_Ring_Length) | 32 | RW | `0000_0000h` | main |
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

#### MAC_Configuration - MAC Configuration  <sub>(§75.17.2, PDF p.3430)</sub>
- Offset: `0h` | Width: 32 | Access: RW | Reset: `0000_8000h`

Establishes MAC's operating mode.

**Table 617. Packet length based on CST and ACS bits**

```text
Received packet length   CST   ACS   FCS stripping done

<1536   —   0   No

                                            —   1   Yes (for Ethernet packets)

>=1536   0   —   No

                                            1   —   Yes (for Type packets)

<1536   —   0   No

                                            —   1   Yes (for Ethernet packets)
```

- **[30:28] SARC** - Source Address Insertion Or Replacement Control. Controls the source address insertion or replacement for all the transmitted packets. Bit 30 of this field specifies which MAC Address register (0 or 1) is used for source address insertion or replacement based on the values of bits [29:28]:
  - 2'b0x: The mti_sa_ctrl_i and ati_sa_ctrl_i input signals control the SA field generation. • 2'b10: If bit 30 = 0, MAC inserts the content of the MAC Address 0 registers in the SA field of all the transmitted packets. If bit 30 = 1 and the Enable MAC Address Register 1 option is selected while configuring the core, MAC inserts the content of the MAC Address 1 registers in the SA field of all the transmitted packets. • 2'b11: If bit 30 = 0, MAC replaces the content of the MAC Address 0 registers in the SA field of all the transmitted packets. If bit 30 = 1 and the MAC Address Register 1 is enabled, MAC replaces the content of the MAC Address 1 registers in the SA field of all the transmitted packets.
NOTE: Changes to this field take effect only on the start of a packet. If you write to the field when a packet is being transmitted, only the subsequent packet can use the updated value. This means that the current packet does not use the updated value.
  - `000b` mti_sa_ctrl_i and ati_sa_ctrl_i input signals control the SA field generation
  - `010b` Contents of are inserted in the SA field
  - `011b` Contents of replace the SA field
  - `110b` Contents of are inserted in the SA field
  - `111b` Contents of replace the SA field
- **[27] IPC** - Checksum Offload. Indicates the status of IP header or payload checksum checking. If this field is 1, the field enables IPv4 header checksum checking and IPv4 or IPv6 TCP, UDP, or ICMP payload checksum checking. When the field becomes 0, the COE function in the receiver is disabled. The Layer 3 and Layer 4 packet filter and enable split header features automatically select the IPC full checksum offload engine on the receive side. When any of these features are enabled, you must write 1 to this field.
  - `0b` Disabled
  - `1b` Enabled
- **[26:24] IPG** - Inter-Packet Gap. Controls the minimum IPG between packets during transmission. The range of minimum IPG is valid in Full-Duplex mode, and in this mode, the minimum IPG can be configured only for 64-bit times (IPG = 100). Lower values are not considered.
When a JAM pattern is being transmitted because of backpressure activation, MAC does not consider the minimum IPG. This function (IPG less than 96-bit times) is valid only when MAC_Ext_Configuration[EIPGEN] is 0. If this field is 1, the minimum IPG (greater than 96-bit times) is controlled according to the field's description.
  - `000b` 96-bit times IPG
  - `001b` 88-bit times IPG
  - `010b` 80-bit times IPG
  - `011b` 72-bit times IPG
  - `100b` 64-bit times IPG
  - `101b` 56-bit times IPG
  - `110b` 48-bit times IPG
  - `111b` 40-bit times IPG
- **[23] GPSLCE** - Giant Packet Size Limit Control Enable. Enables and disables giant packet size limit control. If this field = 1, MAC considers the value of MAC_Ext_Configuration[GPSL] to declare a received packet as a giant packet. This field must be programmed to have a size of more than 1,518 bytes. Otherwise, MAC considers 1,518 bytes as the giant packet limit. When this field becomes 0, MAC considers the received packet as a giant packet if its size is greater than 1,518 bytes (1522 bytes for a tagged packet). The WD, JE, and S2KP fields have a higher precedence over this field, which means MAC considers a received packet as a giant packet when its size is greater than 9,018 bytes (9,022 bytes for a tagged packet) with JE = 1 and the size of the jumbo packet greater than 2,000 bytes and S2KP = 1. If the WD field is 1, the field terminates the received packet if it reaches the watchdog limit. Therefore, the programmed giant packet limit must be less than the watchdog limit to get the giant packet status.
  - `0b` Disabled
  - `1b` Enabled
- **[22] S2KP** - IEEE 802.3 Support For 2K Packets. Indicates the status of IEEE 802.3 support for 2K packets. If this field is 1, MAC considers all the packets with up to 2,000-byte length as normal. When the JE field is not 1, MAC considers all the received packets of size more than 2K bytes as giant packets. When this field becomes 0 and the JE field is not 1, MAC considers all the received packets of size more than 1,518 bytes (1,522 bytes for tagged) as giant packets. For more information about how the setting of this field and the JE field impacts the giant packet status, see this status based on the S2KP and JE fields. If the JE field is 1, writing 1 to the S2KP field has no effect on the giant packet status.
  - `0b` Disabled
  - `1b` Enabled
- **[21] CST** - CRC Stripping For Type Packets. Indicates the status of CRC stripping for Type packets. If this field is 1, the last four bytes (FCS) of all the Ether-type packets are stripped and dropped before forwarding the packet to the application. This field is valid only when the receive packet size is more than or equal to 1536 bytes. For information about how the settings of this field and the ACS field impact the packet length, see MAC Configuration (MAC_Configuration).
  - `0b` Disabled
  - `1b` Enabled
- **[20] ACS** - Automatic Pad Or CRC Stripping. Indicates the status of automatic pad or CRC stripping. If this field is 1, MAC strips the pad or the FCS field on the incoming packets only if the size of the packets is less than 1,536 bytes. All the received packets with a size greater than or equal to 1,536 bytes are passed to the application without stripping the pad or the FCS field. When this field becomes 0, MAC passes all the incoming packets to the application, without any modification. For information about how the settings of this field and the CST field impact the packet length, see MAC Configuration (MAC_Configuration).
  - `0b` Disabled
  - `1b` Enabled
- **[19] WD** - Watchdog Disable. Indicates the status of watchdog. If this field is 1, MAC disables the watchdog timer on the receiver. MAC can receive packets of up to 16,383 bytes. When this field becomes 0, MAC does not allow more than 2,048 bytes (10,240 if the JE field = 1) of the packet being received. MAC cuts off bytes received after 2,048.
  - `0b` Enabled
  - `1b` Disabled
- **[17] JD** - Jabber Disable. Indicates the status of jabber. If this field is 1, MAC disables the jabber timer on the transmitter. It can transfer packets of up to 16,383 bytes.
If this field is 0 and the application sends more than 2,048 bytes of data (10,240 if the JE field = 1) during transmission, MAC does not send the rest of the bytes in that packet.
  - `0b` Enabled
  - `1b` Disabled
- **[16] JE** - Jumbo Packet Enable. Indicates the status of jumbo packets. If this field is 1, MAC allows jumbo packets of 9,018 bytes (9,022 bytes for VLAN-tagged packets) without reporting a giant packet error in the receive packet status.
  - `0b` Disabled
  - `1b` Enabled
- **[15] PS** - Port Select. Selects the Ethernet line speed. This field, along with the FES field, selects the exact line speed. In the 10/100 Mbit/s-only (always 1) or 1000 Mbit/s-only (always 0) configurations, this field is read-only (RO) with an appropriate value. By default, with 10/100/1000 Mbit/s configurations, this field is read-write (R/W). The mac_speed_o[1] signal reflects the value of this field.
  - `0b` For 1000 or 2500 Mbit/s operations
  - `1b` For 10 or 100 Mbit/s operations
- **[14] FES** - Speed. Indicates the speed. This field selects the speed mode. The mac_speed_o[0] signal indicates the value of this field.
  - `0b` 10 Mbit/s if PS = 1 and 1 Gbps if PS = 0
  - `1b` 100 Mbit/s if PS = 1 and 2.5 Gbps if PS = 0
- **[13] DM** - Duplex Mode. Indicates the mode in which MAC operates. If this field is 1, MAC operates in Full-Duplex mode in which it can transmit and receive simultaneously. The field can only be read, with 1 as its default value, in full-duplex-only configurations.
  - `0b` Half-duplex mode
  - `1b` Full-duplex mode
- **[12] LM** - Loopback Mode. Indicates the status of Loopback mode If this field is 1, MAC operates in Loopback mode at GMII or MII. This mode requires the (G)MII Rx clock input (CLK_RX_I) signal to function properly because the transmit clock is not internally looped back.
  - `0b` Disabled
  - `1b` Enabled
- **[11] ECRSFD** - Enable Carrier Sense In Full-Duplex Mode. Indicates whether ECRSFD is enabled or disabled. If this field is 1, the MAC transmitter checks the CRS signal before packet transmission in Full-Duplex mode. MAC starts transmitting only when the CRS signal is low. If this field becomes 0, the MAC transmitter ignores the status of the CRS signal.
  - `0b` Disabled
  - `1b` Enabled
- **[10] DO** - Disable Receive Own. Enables or disables receive own. If this field is 1, MAC disables the reception of packets when the gmii_txen_o signal asserts in Half-Duplex mode. When the field is 0, MAC receives all the packets that PHY sent. This field is not applicable in Full-Duplex mode.
  - `0b` Enabled
  - `1b` Disabled
- **[9] DCRS** - Disable Carrier Sense During Transmission. Enables or disables carrier sense during transmission. If this field is 1, the MAC transmitter ignores the (G)MII CRS signal during packet transmission in Half-Duplex mode. As a result, no errors generate because of loss of carrier or no carrier during transmission. When this field becomes 0, the MAC transmitter generates errors because of carrier sense. MAC can even abort the transmission.
  - `0b` Enabled
  - `1b` Disabled
- **[8] DR** - Disable Retry. Enables or disables retry attempts. If this field is 1, MAC attempts only one transmission. When a collision occurs on GMII or MII, MAC ignores the current packet transmission and reports a packet abort with excessive collision errors in the transmit packet status. If this field becomes 0, MAC retries based on the settings of the BL field of this register. The settings of this field apply only in Half-Duplex mode.
  - `0b` Enabled
  - `1b` Disabled
- **[6:5] BL** - Back-Off Limit. Determines the random integer number (r) of slot time delays (4,096 bit times for 1000/2500 Mbit/s; 512 bit times for 10/100 Mbit/s) for which MAC waits before rescheduling a transmission attempt during retry attempts after a collision.
  - n = retransmission attempt • r = random integer that takes the value in the range 0 <= r < 2^k This field is applicable only in Half-Duplex mode.
  - `00b` k = min(n,10)
  - `01b` k = min(n,8)
  - `10b` k = min(n,4)
  - `11b` k = min(n,1)
- **[4] DC** - Deferral Check. Indicates the status of the deferral check function. If this field is 1, the deferral check function is enabled in MAC, which issues a packet abort status, with Tx_Excessive_Deferral_Error[TXEXSDEF] = 1 in the transmit packet status, when the transmit state machine is deferred for more than 24,288 bit times in 10 Mbit/s or 100 Mbit/s mode. If MAC is configured for a 1000/2500 Mbit/s operation, the threshold for deferral is 155,680 bit times. Deferral begins when the transmitter is ready to transmit, but it is prevented because of an active carrier sense signal (CRS) on GMII or MII. The defer time is not cumulative. For example, if the transmitter defers for 10,000 bit times because the CRS signal is active, and then the CRS signal becomes inactive, the transmitter transmits and collision happens. Because of this collision, the transmitter needs to back off and then defer again after back off completion. In such a scenario, the deferral timer resets to 0 and restarts. When this field becomes 0, the deferral check function disables and MAC defers until the CRS signal becomes inactive. This field is applicable only in Half-Duplex mode.
  - `0b` Disabled
  - `1b` Enabled
- **[3:2] PRELEN** - Preamble Length for Transmit Packets. Controls the number of preamble bytes that are added to the beginning of every transmit packet. Preamble reduction occurs only when MAC operates in Full-Duplex mode.
  - `00b` 7 bytes
  - `01b` 5 bytes
  - `10b` 3 bytes
  - `11b` Reserved
- **[1] TE** - Transmitter Enable. Indicates the status of the transmitter.
  - If this field is 1, the MAC transmit state machine is enabled for transmission on GMII or MII. • When the field becomes 0, the MAC transmit state machine is disabled after it completes the transmission of the current packet. The transmit state machine does not transmit any more packets.
  - `0b` Disabled
  - `1b` Enabled
- **[0] RE** - Receiver Enable. Indicates the status of the receiver. If this field is 1, MAC's receive state machine is enabled for receiving packets from GMII or MII. When this field becomes 0, the MAC receive state machine is disabled after it completes the reception of the current packet. The receive state machine does not receive any more packets from GMII or MII.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_Ext_Configuration - MAC Extended Configuration  <sub>(§75.17.3, PDF p.3437)</sub>
- Offset: `4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Establishes MAC's operating mode.

- **[29:25] EIPG** - Extended Inter-Packet Gap. Indicates the value of the extended inter-packet gap. The value of this field is applicable when EIPGEN = 1. The most-significant bits of this field, along with those of MAC_Configuration[IPG], render the minimum IPG greater than 96-bit times in steps of 8-bit times.
8'h00: 104-bit times 8'h01: 112-bit times 8'h02: 120-bit times ----------------------- 8'hFF: 2144-bit times
- **[24] EIPGEN** - Extended Inter-Packet Gap Enable. Indicates the status of the extended inter-packet gap.
  - If this field is 1, MAC interprets the EIPG field of this register and the IPG field of MAC Configuration (MAC_Configuration) together as minimum IPG greater than 96-bit times in steps of 8-bit times. • If this field is 0, MAC ignores the EIPG field of this register and interprets the IPG field of MAC Configuration (MAC_Configuration) as minimum IPG less than or equal to 96-bit times in steps of 8-bit times.
NOTE: You must enable the extended inter-packet gap feature when operating in Full-Duplex mode only. There could be undesirable effects on the back-pressure function and frame transmission if the feature is enabled in Half-Duplex mode.
  - `0b` Disabled
  - `1b` Enabled
- **[19] PDC** - Packet Duplication Control. Indicates the packet duplication control status.
  - If this field is 1, the received packet with multicast or broadcast destination address is routed to multiple receive DMA channels. MAC_Address0_High[DCS] identifies the receive DMA channels (corresponding to the MAC Address register) that match the multicast or broadcast destination addresses in the received packet. The DCS field is interpreted to be a one-hot value, each bit corresponding to the receive DMA channel. • If this field is 0, the received packet routes to a single receive DMA channel. MAC_Address0_High[DCS] identifies the receive DMA channel corresponding to the MAC Address register that matches the destination address in the received packet. The DCS field is interpreted as a binary value.
  - `0b` Disabled
  - `1b` Enabled
- **[18] USP** - Unicast Slow Protocol Packet Detect. Indicates the status of unicast slow-protocol packet detection.
  - If this field is 1, MAC detects the slow-protocol packets with unicast address of the station specified in MAC Address 0 High (MAC_Address0_High) and MAC Address 0 Low (MAC_Address0_Low). MAC also detects the slow-protocol packets with the slow-protocol multicast address (01-80- C2-00-00-02). • If this field is 0, MAC detects only slow-protocol packets with the slow protocol multicast address specified in IEEE 802.3-2015, section 5.
  - `0b` Disabled
  - `1b` Enabled
- **[17] SPEN** - Slow Protocol Detection Enable. Enables or disables slow protocol detection.
  - If this field is 0, EMAC forwards all error-free, slow-protocol packets to the application. EMAC considers such packets as normal-type packets. • If this field is 1, EMAC processes the slow-protocol packets (Ether type 8809h) and provides the slow protocol sub-type and code fields in receive status.
  - `0b` Disabled
  - `1b` Enabled
- **[16] DCRCC** - Disable CRC Checking For Received Packets. Indicates the status of CRC checking. If this field is 1, MAC receiver does not check the CRC field in the received packets. When this field becomes 0, the MAC receiver always checks the CRC field in the received packets.
  - `0b` Enabled
  - `1b` Disabled
- **[13:0] GPSL** - Giant Packet Size Limit. Declares the status of a packet based on its size. If the received packet size (in bytes) is greater than the value programmed in this field, MAC declares the received packet as a giant packet. The value programmed in this field must be greater than or equal to 1,518 bytes. Also, any other programmed value is considered as 1,518 bytes. For VLAN-tagged packets, MAC adds 4 bytes to the programmed value. If MAC_VLAN_Tag_Ctrl[EDVLP] = 1, MAC adds 8 bytes to the programmed value for double VLAN-tagged packets. The value of GPSL is valid if MAC_Configuration[GPSLCE] = 1.

#### MAC_Packet_Filter - MAC Packet Filter  <sub>(§75.17.4, PDF p.3440)</sub>
- Offset: `8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the filter controls for receiving packets. Some of the controls from this register go to MAC's address check block that performs the first level of address filtering. The second level of filtering is performed on the incoming packet based on other controls such as pass bad packets and pass control packets.

- **[31] RA** - Receive All. Indicates whether the received packets are enabled or disabled.
  - If this field is 1, the MAC Receiver module passes all the received packets to the application, irrespective of their passing the address filter. The result (pass or fail) of the SA or DA filtering is updated in the corresponding field of the receive status word. • If this field is 0, the module passes only those packets to the application that pass the SA or DA address filter.
  - `0b` Receive All is disabled
  - `1b` Receive All is enabled
- **[21] DNTU** - Drop Non-TCP/UDP Over IP Packets. Indicates whether MAC drops or forwards non-TCP/UDP protocols over IP packets.
  - If this field is 1, MAC drops these protocols over IP packets. MAC forwards only those packets that the layer 4 filter processes. • If this field is 0, MAC forwards all these protocols over IP packets.
  - `0b` Forwards
  - `1b` Drops
- **[20] IPFE** - Layer 3 and Layer 4 Filter Enable. Indicates the status of layer 3 and layer 4 filters.
  - If this field is 1, MAC drops packets that do not match the enabled layer 3 and layer 4 filters. If these two filters are not enabled for matching, this field does not have any effect. • If this field is 0, MAC forwards all the packets irrespective of the match status of the layer 3 and layer 4 fields.
  - `0b` Disabled
  - `1b` Enabled
- **[16] VTFE** - VLAN Tag Filter Enable. Indicates the status of VLAN tag filter.
  - If this field is 1, MAC drops the VLAN-tagged packets that do not match the VLAN tag. • If this field is 0, MAC forwards all the packets irrespective of the match status of the VLAN tag.
  - `0b` Disabled
  - `1b` Enabled
- **[10] HPF** - Hash Or Perfect Filter. Indicates the status of hash or perfect filter.
  - If this field is 1, the address filter passes a packet if it matches either perfect filtering or hash filtering as defined by the HMC or HUC fields of this register. • If this field is 0 and HUC = 1 or HMC = 1, the packet passes only if it matches the hash filter.
  - `0b` Disabled
  - `1b` Enabled
- **[9] SAF** - Source Address Filter Enable. Indicates the status of SA filtering.
  - If this field is 1, MAC compares the SA field of the received packets with the values programmed in the enabled SA registers. If the comparison fails, MAC drops the packet. • When this field becomes 0, MAC forwards the received packet to the application with an updated field value, depending on the SA address comparison.
NOTE: According to the IEEE specification, bit 47 of the SA field is reserved. However, MAC compares all the 48 bits. You must consider this when programming the MAC address registers for SA.
  - `0b` Disabled
  - `1b` Enabled
- **[8] SAIF** - SA Inverse Filtering. Indicates the status of SA inverse filtering.
  - If this field is 1, the address check block operates in the inverse filtering mode for SA address comparison. If the SA of a packet matches the values programmed in the SA registers, it is marked as failing the SA address filter. • If this field becomes 0 and the SA of a packet does not match the values programmed in the SA registers, the SA is marked as failing the SA address filter.
  - `0b` Disabled
  - `1b` Enabled
- **[7:6] PCF** - Pass Control Packets. Controls the forwarding of all the control packets (including unicast and multicast pause packets).
  - `00b` MAC filters all the control packets from reaching the application
  - `01b` MAC forwards all the control packets, except pause packets, to the application even if they fail the address filter
  - `10b` MAC forwards all the control packets to the application even if they fail the address filter
  - `11b` MAC forwards all the control packets that pass the address filter
- **[5] DBF** - Disable Broadcast Packets. Enables or disables broadcast packets.
  - If this field is 1, AFM blocks all the incoming broadcast packets. In addition, it overrides all the other filter settings. • If this field is 0, AFM passes all the received broadcast packets.
  - `0b` Enabled
  - `1b` Disabled
- **[4] PM** - Pass All Multicast. Enables or disables the passing of received packets.
  - If this field is 1, it indicates that all the received packets with a multicast destination address (first bit in the destination address field is 1) are passed. • If this field is 0, filtering of multicast packets depends on the settings of the HMC field.
  - `0b` Disabled
  - `1b` Enabled
- **[3] DAIF** - DA Inverse Filtering. Indicates the status of DA inverse filtering.
  - If this field is 1, the Address Check block operates in Inverse Filtering mode for the DA address comparison of both unicast and multicast packets. • If this field is 0, normal filtering of packets is performed.
  - `0b` Disabled
  - `1b` Enabled
- **[2] HMC** - Hash Multicast. Indicates the status of hast multicast.
  - If this field is 1, MAC performs the destination address filtering of received multicast packets according to the hash table. • If this field is 0, MAC performs the perfect destination address filtering for multicast packets, that is, it compares the DA field with the values programmed in DA registers.
  - `0b` Disabled
  - `1b` Enabled
- **[1] HUC** - Hash Unicast. Indicates the status of hash unicast.
  - If this field is 1, MAC performs the destination address filtering of unicast packets according to the hash table. • When this field becomes 0, MAC performs a perfect destination address filtering for unicast packets, that is, it compares the DA field with the values you program in the MAC Address registers.
  - `0b` Disabled
  - `1b` Enabled
- **[0] PR** - Promiscuous Mode. Indicates the status of Promiscuous mode. If this field is 1, the address filtering module passes all the incoming packets irrespective of the destination or source address. MAC clears the SA or DA filter fail status fields of the receive status word when PR = 1.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_Watchdog_Timeout - MAC Watchdog Timeout  <sub>(§75.17.5, PDF p.3444)</sub>
- Offset: `Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Watchdog_Timeou Ch ; t

Controls the watchdog timeout for received packets.

- **[8] PWE** - Programmable Watchdog Enable. Indicates the status of programmable watchdog.
  - If this field is 1 and MAC_Configuration[WD] is 0, the WTO field of this register is used as watchdog timeout for a received packet. • If this field is 0, MAC_Configuration[WD] and MAC_Configuration[JE] control the watchdog timeout for a received packet.
  - `0b` Disabled
  - `1b` Enabled
- **[3:0] WTO** - Watchdog Timeout. Indicates the size of watchdog timer. If PWE = 1 and MAC_Configuration[WD] = 0, this field is used as watchdog timeout for a received packet. If the length of a received packet exceeds the value of this field, the packet terminates as an error packet.
NOTE: If PWE = 1, the value in this field must exceed 1,522 (05F2h). Otherwise, the IEEE 802.3-specified valid tagged packets are declared as error packets and dropped.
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
  - `1110b` 16383 bytes
  - `1111b` Reserved

- **MAC_Hash_Table_Reg0** @`10h` (§75.17.6, p.3446) MAC Hash Table First 32 Bits - [31:0] `HT31T0`: Contains the first 32 bits [31:0] of the hash table.
- **MAC_Hash_Table_Reg1** @`14h` (§75.17.7, p.3447) MAC Hash Table Second 32 Bits - [31:0] `HT63T32`: Contains the second 32 bits [63:32] of the hash table.
#### MAC_Q0_Tx_Flow_Ctrl - MAC Q0 Tx Flow Control  <sub>(§75.17.26, PDF p.3484)</sub>
- Offset: `70h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the generation and reception of the control (pause command) packets by MAC's flow control module. A write to the register with the Busy field = 1 triggers the flow control block to generate a pause packet. The 802.3x specification indicates the way the fields of the control packet are selected, and the pause time value from this register is used in the PT field of the control packet. The Busy field remains 1 until the control packet is transferred onto the cable. You must make sure that the Busy field is 0 before writing to this register. If the value of the PFCE field in the MAC_Rx_Flow_Ctrl register is 1, this register controls the generation of priority flow control (PFC) frames with priorities mapped according to MAC_RxQ_Ctrl2[PSRQ0].

- **[31:16] PT** - Pause Time. Holds the value to be used in this field in the transmit control packet. If the bits of this field are configured to be double-synchronized with the (G)MII clock domain, consecutive writes to this register must be performed only after at least four clock cycles in the destination clock domain.
- **[7] DZPQ** - Disable Zero-Quanta Pause. Enables or disables zero-quanta pause packet generation.
  - If this field is 1, it disables the automatic generation of the zero-quanta pause packets that the flow-control signal from the FIFO layer (MTL or external sideband flow control signal sbd_flowctrl_i or mti_flowctrl_i) deasserts. • If this field is 0, normal operations with automatic zero-quanta pause packet generation are enabled.
  - `0b` Enabled
  - `1b` Disabled
- **[6:4] PLT** - Pause Low Threshold. Configures the threshold of the pause timer at which the input flow control signal mti_flowctrl_i (or sbd_flowctrl_i) is checked for automatic retransmission of the pause packet. The threshold values must always be less than the pause time configured in bits [31:16]. For example, if the PT field = 100H (256 slot times), and the PLT field = 001, a second pause packet automatically transmits if the mti_flowctrl_i signal is asserted at 228 (256-28) slot times after the first pause packet transmits. This list provides the threshold values for different values:
  - The slot time is defined as the time taken to transmit 512 bits (64 bytes) on GMII or MII. • This (approximate) computation is based on the packet size (64, 1518, 2000, 9018, 16384, or 32768) + two pause packet sizes + IPG in slot times.
  - `000b` Pause time minus 4 slot times (PT is 4 slot times)
  - `001b` Pause time minus 28 slot times (PT is 28 slot times)
  - `010b` Pause time minus 36 slot times (PT is 36 slot times)
  - `011b` Pause time minus 144 slot times (PT is 144 slot times)
  - `100b` Pause time minus 256 slot times (PT is 256 slot times)
  - `101b` Pause time minus 512 slot times (PT is 512 slot times)
  - `110b` Reserved
- **[1] TFE** - Transmit Flow Control Enable. Indicates whether transmit flow control is enabled or disabled.
  - Full-Duplex mode: If this field is 1, MAC enables the flow control operation to the transmit pause packets. When the field becomes 0, MAC's flow control operation disables and MAC does not transmit any pause packets.
  - Half-Duplex mode: If this field is 1, MAC enables the backpressure operation. When the field becomes 0, the backpressure operation disables.
  - `0b` Disabled
  - `1b` Enabled
- **[0] FCB_BPA** - Flow Control Busy Or Backpressure Activate. Initiates if a pause packet is in Full-Duplex mode and activates the backpressure function in Half-Duplex mode if the TFE field is 1.
  - Full-Duplex mode: In this mode, FCB_BPA must be read as 1'b0 before writing to this register. To initiate a pause packet, the application must set this field to 1'b1. During control packet transfer, the field's value continues to be 1 to indicate that a packet transmission is in progress. When pause packet transmission is complete, MAC resets this field to 1'b0. You must not write to this register until this field becomes 0. • Half-Duplex mode: If FCB_BPA = 1 and TFE = 1 too, MAC asserts backpressure in this mode. During the backpressure function, when MAC receives a new packet, the transmitter starts sending a JAM pattern resulting in a collision. This control register field is logically ORed with the mti_flowctrl_i input signal for the backpressure function. When you configure MAC using Full-Duplex mode, this field automatically becomes 0. Access restrictions apply to this field: writing 1 sets it, writing 0 has no effect, and the field is self-clearing.
  - `0b` Flow control busy or backpressure activate is disabled
  - `1b` Flow control busy or backpressure activate is enabled

#### MAC_Rx_Flow_Ctrl - MAC Receive Flow Control  <sub>(§75.17.27, PDF p.3486)</sub>
- Offset: `90h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the pausing of MAC transmit based on the received pause packet.

- **[1] UP** - Unicast Pause Packet Detect. Indicates whether the unicast pause packet is enabled or disabled. A pause packet is processed when it has the unique multicast address specified in IEEE 802.3.
  - If this field is 1, MAC can detect pause packets with a unicast address of the station. This address must comply with the specifications in MAC Address 0 High (MAC_Address0_High) and MAC Address 0 Low (MAC_Address0_Low). • If this field is 0, MAC only detects pause packets with a unique multicast address.
NOTE: MAC does not process a pause packet if the multicast address is different from the unique multicast address. This applies to the received PFC packet if PFC is enabled. The unique multicast address (01_80_C2_00_00_01h) complies with the IEEE 802.1 Qbb-2011 specifications.
  - `0b` Disabled
  - `1b` Enabled
- **[0] RFE** - Receive Flow Control Enable. Indicates whether the receive flow control is enabled or disabled.
  - If this field is 1 and MAC is operating in Full-Duplex mode, MAC decodes the received pause packet and disables its transmitter for a specified (pause) time.
  - If this field is 0 or if MAC is operating in Half-Duplex mode, the decode function of the pause packet disables. When PFC is enabled, the flow control for PFC packets is enabled too. MAC decodes the received PFC packet and disables the transmit queue, with matching priorities, for a duration of the received pause time.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_RxQ_Ctrl4 - MAC RxQ Control 4  <sub>(§75.17.28, PDF p.3488)</sub>
- Offset: `94h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the routing of unicast and multicast packets that fail the destination or source address filter to the receive queues.

- **[17] VFFQ** - VLAN Tag Filter Fail Packets Queue. Holds the receive queue number to which the tagged packets failing the destination or source address filter (and UFFQE and MFFQE not being 1) or failing the VLAN tag filter must be routed to. This field is valid only when the VFFQE field = 1.
- **[16] VFFQE** - VLAN Tag Filter Fail Packets Queuing Enable. Indicates whether VLAN tag filter fail packet queuing is enabled or disabled.
  - If this field is 1, the tagged packets that fail the destination or source address filter or fail the VLAN tag filter are routed to the receive queue number programmed using the VFFQ field. • If this field is 0, the tagged packets that fail the destination or source address filter or fail the VLAN tag filter are routed based on the other routing options. This field is valid only when MAC_Packet_Filter[RA] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[9] MFFQ** - Multicast Address Filter Fail Packets Queue. Holds the receive queue number to which the multicast packets failing the destination or source address filter are routed to. This field is valid only when the MFFQE field = 1.
- **[8] MFFQE** - Multicast Address Filter Fail Packets Queuing Enable. Indicates whether multicast address filter fail packet queuing is enabled or disabled.
  - If this field is 1, the multicast packets that fail the destination or source address filter are routed to the receive queue number programmed using the MFFQ field. • If this field is 0, the multicast packets that fail the destination or source address filter are routed based on the other routing options. This field is valid only when MAC_Packet_Filter[RA] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[1] UFFQ** - Unicast Address Filter Fail Packets Queue. Holds the receive queue number to which the unicast packets failing the destination or source address filter are routed to. This field is valid only when the UFFQE field = 1.
- **[0] UFFQE** - Unicast Address Filter Fail Packets Queuing Enable. Indicates whether unicast address filter fail packet queuing is enabled or disabled.
  - When the value of this field is 1, the unicast packets that fail the destination or source address filter are routed to the receive queue number programmed using the UFFQ field. • If this field is 0, the unicast packets that fail the destination or source address filter are routed based on the other routing options.
This field is valid only when MAC_Packet_Filter[RA] = 1.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_RxQ_Ctrl0 - MAC RxQ Control 0  <sub>(§75.17.29, PDF p.3490)</sub>
- Offset: `A0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls queue management in the MAC receiver.

NOTE In multiple receive queues configuration, all the queues are disabled by default. Enable the receive queue by programming the corresponding field in this register.

- **[3:2] RXQ1EN** - Receive Queue 1 Enable. Performs in a manner similar to the RXQ0EN field and indicates if receive queue 1 is enabled for AV or DCB.
  - `00b` Queue not enabled
  - `01b` Queue enabled for AV
  - `10b` Queue enabled for DCB/generic
  - `11b` Reserved
- **[1:0] RXQ0EN** - Receive Queue 0 Enable. Indicates whether receive queue 0 is enabled for AV or DCB.
  - `00b` Queue not enabled
  - `01b` Queue enabled for AV
  - `10b` Queue enabled for DCB/generic
  - `11b` Reserved

#### MAC_RxQ_Ctrl1 - Receive Queue Control 1  <sub>(§75.17.30, PDF p.3491)</sub>
- Offset: `A4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the routing of multicast, broadcast, AV, DCB, and untagged packets to the receive queues.

- **[26:24] FPRQ** - Frame Preemption Residue Queue. Holds the receive queue number to which the residual preemption frames must be forwarded. Preemption frames that are tagged and pass the SA, DA, or VLAN filtering are routed based on the settings of the PSRQ fields in MAC RxQ Control 2 (MAC_RxQ_Ctrl2). All other frames are treated as residual frames and are routed to the queue number mentioned in this field. Queue 0 is used as the default queue for express frames, so you cannot write 0 to this field.
- **[23:22] TPQC** - Tagged PTP Over Ethernet Packets Queuing Control. Controls the routing of the VLAN-tagged PTPoE packets. These are the allowed programmable options:
  - 2'b00: VLAN-tagged PTPoE packets are routed as generic VLAN-tagged packets (based on the PSRQ fields in MAC RxQ Control 2 (MAC_RxQ_Ctrl2) for only non-AV enabled receive queues). • 2'b01: VLAN-tagged PTPoE packets are routed to the receive queue that the PTPQ field of this register specifies (this Rx queue can be enabled for AV or non-AV traffic). • 2'b10: VLAN-tagged PTPoE packets are routed to only AV-enabled receive queues based on the settings of the PSRQ fields.
- **[21] TACPQE** - Tagged AV Control Packets Queuing Enable. Indicates the status of tagged AV control packet queuing.
  - If this field is 1, MAC routes the received tagged AV control packets to the receive queue that the AVCPQ field specifies. • If this field is 0, MAC routes the received tagged AV control packets based on the tag priority matching the PSRQ fields in MAC RxQ Control 2 (MAC_RxQ_Ctrl2).
  - `0b` Disabled
  - `1b` Enabled
- **[20] MCBCQEN** - Multicast And Broadcast Queue Enable. Specifies whether multicast or broadcast packet routing to the receive queue is enabled or disabled. The multicast or broadcast packets must be routed to the receive queue specified in the MCBCQ field.
  - `0b` Disabled
  - `1b` Enabled
- **[18:16] MCBCQ** - Multicast And Broadcast Queue. Specifies the receive queue onto which multicast or broadcast packets are routed. Any receive queue enabled for Generic, DCB, or AV traffic can be used to route the multicast or broadcast packets.
  - `000b` Receive queue 0
  - `001b` Receive queue 1
  - `010b` Receive queue 2
  - `011b` Receive queue 3
  - `100b` Receive queue 4
  - `101b` Receive queue 5
  - `110b` Receive queue 6
  - `111b` Receive queue 7
- **[14:12] UPQ** - Untagged Packet Queue. Indicates the receive queue to which the untagged packets need to be routed. Any receive queue enabled for generic, DCB, or AV traffic can be used to route the untagged packets.
  - `000b` Receive queue 0
  - `001b` Receive queue 1
  - `010b` Receive queue 2
  - `011b` Receive queue 3
  - `100b` Receive queue 4
  - `101b` Receive queue 5
  - `110b` Receive queue 6
  - `111b` Receive queue 7
- **[6:4] PTPQ** - PTP Packets Queue. Specifies the receive queue on which the PTP packets sent over the Ethernet payload (not over IPv4 or IPv6) are routed. When MAC_Timestamp_Control[AV8021ASMEN] = 1, only untagged PTP over Ethernet packets are routed to a receive queue. If this field is not 1, then based on the settings of the TPQC field, both tagged and untagged PTPoE packets can be routed to this receive queue.
  - `000b` Receive queue 0
  - `001b` Receive queue 1
  - `010b` Receive queue 2
  - `011b` Receive queue 3
  - `100b` Receive queue 4
  - `101b` Receive queue 5
  - `110b` Receive queue 6
  - `111b` Receive queue 7
- **[2:0] AVCPQ** - AV Untagged Control Packets Queue. Specifies the receive queue on which the received AV tagged and untagged control packets are routed. The AV tagged (when the TACPQE field = 1) and untagged control packets are routed to the receive queue that this field specifies.
  - `000b` Receive queue 0
  - `001b` Receive queue 1
  - `010b` Receive queue 2
  - `011b` Receive queue 3
  - `100b` Receive queue 4
  - `101b` Receive queue 5
  - `110b` Receive queue 6
  - `111b` Receive queue 7

#### MAC_RxQ_Ctrl2 - MAC RxQ Control 2  <sub>(§75.17.31, PDF p.3495)</sub>
- Offset: `A8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the routing of tagged packets based on the settings of MAC_Ext_Configuration[USP] for packets received in receive queues 0-3.

- **[15:8] PSRQ1** - Priorities Selected In Receive Queue 1. Determines the priorities assigned to receive queue 1. All the packets with priorities that match the values defined in this field are routed to receive queue 1. For example, if PSRQ1[4] = 1, packets with MAC_Ext_Configuration[USP] equal to 4 are routed to receive queue 1. You must ensure that the content of this field is mutually exclusive to the PSRQ fields for other queues. This means that the same priority is not mapped to multiple receive queues.
- **[7:0] PSRQ0** - Priorities Selected In Receive Queue 0. Determines the priorities assigned to receive queue 0. All the packets with priorities that match the values defined in this field are routed to receive queue 0. For example, if PSRQ0[5] = 1, packets with MAC_Ext_Configuration[USP] equal to 5 are routed to receive queue 0. You must ensure that the content of this field is mutually exclusive to the PSRQ fields for other queues. This means that the same priority is not mapped to multiple receive queues.

#### MAC_Interrupt_Status - MAC Interrupt Status  <sub>(§75.17.32, PDF p.3496)</sub>
- Offset: `B0h` | Width: 32 | Access: R | Reset: `0000_0000h`

Contains the status of interrupts.

- **[20] MFRIS** - MMC FPE Receive Interrupt Status. Indicates the status of MMC FPE receive interrupt. This field becomes 1 when any of the fields in MMC Receive Packet Assembly Error Counter Interrupt Status (MMC_FPE_Rx_Interrupt) is 1. The field becomes 0 when all the other fields in MMC Receive Packet Assembly Error Counter Interrupt Status (MMC_FPE_Rx_Interrupt) become 0 too.
  - `0b` Inactive
  - `1b` Active
- **[19] MFTIS** - MMC FPE Transmit Interrupt Status. Indicates the status of MMC FPE transmit interrupt. This field becomes 1 when an interrupt generates in MMC Transmit FPE Fragment Counter Interrupt Status (MMC_FPE_Tx_Interrupt). The field becomes 0 when all the other fields in this register become 0 too. This field is valid only when you select the Enable MAC Management Counters (MMC) option along with FPE support.
  - `0b` Inactive
  - `1b` Active
- **[18] MDIOIS** - MDIO Interrupt Status. Indicates the status of an interrupt event after the completion of an MDIO operation. To reset this field, you must read this field or write 1 to it when MAC_CSR_SW_Ctrl[RCWE] = 1. Access restrictions apply to this field. It clears on a read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. The field automatically becomes 1 on an internal event.
  - `0b` Inactive
  - `1b` Active
- **[17] FPEIS** - Frame Preemption Interrupt Status. Indicates the status of an interrupt event during the frame preemption operation (the value of RVER, RRSP, TVER, and TRSP fields of MAC FPE Control STS (MAC_FPE_CTRL_STS) = 1). To reset this field, you must clear the event in MAC FPE Control STS (MAC_FPE_CTRL_STS) that caused the interrupt.
  - `0b` Inactive
  - `1b` Active
- **[14] RXSTSIS** - Receive Status Interrupt. Indicates the status of received packets. This field becomes 1 when MAC_Rx_Tx_Status[RWT] = 1. The field becomes 0 when you read the corresponding interrupt source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status), or if you write to this interrupt source field when MAC_CSR_SW_Ctrl[RCWE] = 1. The field becomes 0 in either of these circumstances:
  - You read the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status). • You write 1 to the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status) when MAC_CSR_SW_Ctrl[RCWE] = 1.
  - `0b` Inactive
  - `1b` Active
- **[13] TXSTSIS** - Transmit Status Interrupt. Indicates the status of transmitted packets.
This field becomes 1 when any of the following fields is 1 in MAC Rx Transmit Status (MAC_Rx_Tx_Status):
  - Excessive collision (EXCOL) • Late collision (LCOL) • Excessive deferral (EXDEF) • Loss of carrier (LCARR) • No carrier (NCARR) • Jabber timeout (TJT) This field becomes 0 in either of these circumstances: • You read the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status). • You write 1 to the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status) when MAC_CSR_SW_Ctrl[RCWE] = 1.
  - `0b` Inactive
  - `1b` Active
- **[12] TSIS** - Timestamp Interrupt Status. Indicates the status of timestamp interrupt. If the timestamp feature is enabled, this field becomes 1 when any of the following conditions is true:
  - The system time value is equal to or exceeds the value specified in MAC PPS1 Target Time In Seconds (MAC_PPS1_Target_Time_Seconds) and MAC PPS1 Target Time In Nanoseconds (MAC_PPS1_Target_Time_Nanoseconds). • There is an overflow in MAC System Time In Seconds (MAC_System_Time_Seconds). • The target time error occurred, which means, the programmed target time already elapsed. In configurations other than EQOS_CORE, when the drop transmit status is enabled in MTL, this field becomes 1 when the captured transmit timestamp is updated in MAC Transmit Timestamp Status In Nanoseconds (MAC_Tx_Timestamp_Status_Nanoseconds) and MAC Transmit Timestamp Status In Seconds (MAC_Tx_Timestamp_Status_Seconds). The field becomes 0 in either of these circumstances: • You read the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status). • You write 1 to the corresponding interrupt-source field in MAC Rx Transmit Status (MAC_Rx_Tx_Status) when MAC_CSR_SW_Ctrl[RCWE] = 1.
  - `0b` Inactive
  - `1b` Active
- **[10] MMCTXIS** - MMC Transmit Interrupt Status. Indicates the status of MMC transmit interrupt.
This field:
  - Becomes 1 when any field in MMC Transmit Interrupt (MMC_Tx_Interrupt) becomes 1. • Becomes 0 when all the fields in MMC Transmit Interrupt (MMC_Tx_Interrupt)return to 0. This field is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` Inactive
  - `1b` Active
- **[9] MMCRXIS** - MMC Receive Interrupt Status. Indicates the status of MMC receive interrupt. This field:
  - Becomes 1 when any field in MMC Receive Interrupt (MMC_Rx_Interrupt) becomes 1. • Becomes 0 when all the fields in MMC Receive Interrupt (MMC_Rx_Interrupt)return to 0. This field is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` Inactive
  - `1b` Active
- **[8] MMCIS** - MMC Interrupt Status. Indicates the status of MMC interrupt. This field becomes 1 when MMCRXIS = MMCTXIS = 1, and the field becomes 0 only when MMCRXIS = MMCTXIS = 0. MMCIS is valid only when you select the Enable MAC Management Counters (MMC) option.
  - `0b` Inactive
  - `1b` Active
- **[3] PHYIS** - PHY Interrupt. Indicates whether the PHY interrupt is detected. This field becomes 1 when rising edge is detected on the phy_intr_i input signal. The field becomes 0 when you read this register (or if you write 1 to this field when MAC_CSR_SW_Ctrl[RCWE] = 1).
  - `0b` Not detected
  - `1b` Detected

#### MAC_Interrupt_Enable - MAC Interrupt Enable  <sub>(§75.17.33, PDF p.3500)</sub>
- Offset: `B4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains masks for generating MAC interrupts.

- **[18] MDIOIE** - MDIO Interrupt Enable. Indicates whether the MDIO interrupt is enabled or disabled. If this field is 1, it enables the assertion of the interrupt when MAC_Interrupt_Status[MDIOIS] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[17] FPEIE** - Frame Preemption Interrupt Enable. Indicates whether the frame preemption interrupt is enabled or disabled. If this field is 1, it enables the assertion of the interrupt when MAC_Interrupt_Status[FPEIS] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[14] RXSTSIE** - Receive Status Interrupt Enable. Indicates whether the receive status interrupt is enabled or disabled. If this field is 1, it enables the assertion of the interrupt signal because of the setting of MAC_Interrupt_Status[RXSTSIS].
  - `0b` Disabled
  - `1b` Enabled
- **[13] TXSTSIE** - Transmit Status Interrupt Enable. Indicates whether the timestamp status interrupt is enabled or disabled. If this field is 1, it enables the assertion of the interrupt signal because of the setting of MAC_Interrupt_Status[TXSTSIS].
  - `0b` Disabled
  - `1b` Enabled
- **[12] TSIE** - Timestamp Interrupt Enable. Indicates whether the timestamp interrupt is enabled or disabled. If this field is 1, it enables the assertion of the interrupt signal because of the setting MAC_Interrupt_Status[TSIS].
  - `0b` Disabled
  - `1b` Enabled
- **[3] PHYIE** - PHY Interrupt Enable. Indicates whether the assertion of the interrupt signal is enabled or disabled. If this field is 1, it enables the assertion of the interrupt signal because of the setting of MAC_Interrupt_Status[PHYIS].
  - `0b` Disabled
  - `1b` Enabled

#### MAC_Rx_Tx_Status - MAC Rx Transmit Status  <sub>(§75.17.34, PDF p.3502)</sub>
- Offset: `B8h` | Width: 32 | Access: R | Reset: `0000_0000h`

Contains the receive and transmit error status.

- **[8] RWT** - Receive Watchdog Timeout. Indicates the status of receive watchdog. This field becomes 1 when a packet with a length greater than 2,048 bytes is received (10,240 bytes when Jumbo Packet mode is enabled) and MAC_Configuration[WD] = 0. RWT becomes 1 when a packet with length greater than 16,383 bytes is received and MAC_Configuration[WD] = 1. Access restrictions apply to RWT. It becomes 0 on read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. RWT automatically becomes 1 on an internal event occurrence.
  - `0b` No receive watchdog timed out
  - `1b` Receive watchdog timed out
- **[5] EXCOL** - Excessive Collisions. Indicates the status of excessive collision. If MTL_Operation_Mode[DTXSTS] = 1, this field, EXCOL, indicates that the transmission aborted after 16 successive collisions while attempting to transmit the current packet. If MAC_Configuration[DR] = 1, EXCOL becomes 1 after the first collision and the packet transmission is aborted. Access restrictions apply to EXCOL. It becomes 0 on read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. EXCOL automatically becomes 1 on an internal event occurrence.
  - `0b` No collision
  - `1b` Excessive collision is sensed
- **[4] LCOL** - Late Collision. Indicates the status of late collision. If MTL_Operation_Mode[DTXSTS] = 1, this field, LCOL, indicates that the packet transmission aborted because a collision occurred after the collision window (64 bytes including preamble in MII mode; 512 bytes including preamble and carrier extension in GMII mode). This field is invalid if an underflow error occurs. Access restrictions apply to LCOL. It becomes 0 on read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. LCOL automatically becomes 1 on an internal event occurrence.
  - `0b` No collision
  - `1b` Late collision is sensed
- **[3] EXDEF** - Excessive Deferral. Indicates whether the transmission ended because of excessive deferral. If MTL_Operation_Mode[DTXSTS] = 1 and MAC_Configuration[DC] = 1 too, this field, EXDEF, indicates that the transmission ended because of excessive deferral of over 24,288 bit times (155,680 in 1000/2500 Mbit/s mode or when the jumbo packet is enabled). Access restrictions apply to EXDEF. It becomes 0 on read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. EXDEF automatically becomes 1 on an internal event occurrence.
  - `0b` No excessive deferral
  - `1b` Excessive deferral
- **[2] LCARR** - Loss of Carrier. Indicates the status of carrier signal. If MTL_Operation_Mode[DTXSTS] = 1, this field, LCARR, indicates that the loss of carrier occurred during packet transmission, which means, the PHY_CRS_I signal was inactive for one or more transmission clock periods during packet transmission. The field is valid only for packets transmitted without collision. Access restrictions apply to LCARR. It becomes 0 on read or write of 1 when MAC_CSR_SW_Ctrl[RCWE] = 1. LCARR automatically becomes 1 on an internal event occurrence.
  - `0b` Carrier is present
  - `1b` Loss of carrier
- **[1] NCARR** - No Carrier. Indicates whether the carrier signal is present from the PHY at the end of preamble transmission. If MTL_Operation_Mode[DTXSTS] = 1, NCARR indicates that the carrier signal from the PHY is absent at the end of preamble transmission. Access restrictions apply to NCARR. It becomes 0 after either of these actions:
  - You read NCARR. • You write 1 to NCARR when MAC_CSR_SW_Ctrl[RCWE] = 1. NCARR automatically becomes 1 after an internal event occurs.
  - `0b` Present
  - `1b` Absent
- **[0] TJT** - Transmit Jabber Timeout. Indicates whether a transmit-jabber timer timeout occurred. The timeout occurs after any of these events:
  - MAC_Configuration[JD] = 0 and the normal packet size exceeds 2,048 bytes. • MAC_Configuration[JD] = 0 and the jumbo packet size exceeds 10240 bytes. • MAC_Configuration[JD] = 1 and the normal packet size exceeds 16383 bytes. Access restrictions apply to TJT. It becomes 0 after either of these actions: • You read TJT. • You write 1 to TJT when MAC_CSR_SW_Ctrl[RCWE] = 1. TJT automatically becomes 1 after an internal event occurs.
  - `0b` No transmit jabber timeout occurred
  - `1b` Transmit jabber timeout occurred

#### MAC_Version - MAC Version  <sub>(§75.17.35, PDF p.3505)</sub>
- Offset: `110h` | Width: 32 | Access: R | Reset: `0000_1051h`

Identifies the version of the module.

- **[15:8] CFGVER** - IP Configuration Version
- **[7:0] IPVER** - IP Version

#### MAC_Debug - MAC Debug  <sub>(§75.17.36, PDF p.3506)</sub>
- Offset: `114h` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the debug status of the various MAC blocks.

- **[18:17] TFCSTS** - MAC Transmit Packet Controller Status. Indicates the state of the MAC transmit packet controller module.
  - `00b` Idle state
  - `01b` Waiting for one of these: status of the previous packet or IPG, or for the back-off period to be over
  - `10b` Generating and transmitting a pause control packet (in Full-Duplex mode)
  - `11b` Transferring input packet for transmission
- **[16] TPESTS** - MAC GMII Or MII Transmit Protocol Engine Status. Indicates whether MAC GMII or MII transmit protocol engine is detected. If this field is 1, it indicates that the MAC GMII or MII transmit protocol engine is actively transmitting data and is not in an idle state.
  - `0b` Not detected
  - `1b` Detected
- **[2:1] RFCFCSTS** - MAC Receive Packet Controller FIFO Status. Indicates the status of the small FIFO read and write controllers of the MAC receive packet controller module. If this field is 1, it indicates that the small FIFO read and write controllers of the MAC receive packet controller module are in an active state.
  - `00b` Inactive
  - `01b` Active
- **[0] RPESTS** - Receive Protocol Engine Status. Indicates whether MAC GMII or MII receive protocol engine is detected. If this field is 1, it indicates that the MAC GMII or MII receive protocol engine is actively receiving data and is not in an idle state.
  - `0b` Not detected
  - `1b` Detected

#### MAC_HW_Feature0 - MAC Hardware Feature 0  <sub>(§75.17.37, PDF p.3507)</sub>
- Offset: `11Ch` | Width: 32 | Access: R | Reset: `0E09_5135h`

Indicates the presence of the first set of EMAC optional features or functions. You can use this register to dynamically enable or disable the programs related to these features.

- **[30:28] ACTPHYSEL** - Active PHY Feature. Indicates the selected active PHY interface. If you have multiple PHY interfaces (GMII, MII, RevMII, RGMII, RMII, RTBI, SGMII, SGMII, or TBI) in your configuration, this field indicates the sampled value of the PHY_INTF_SEL_I signal during reset deassertion.
  - `000b` GMII or MII
  - `001b` RGMII
  - `010b` SGMII
  - `011b` TBI
  - `100b` RMII
  - `101b` RTBI
  - `110b` SMII
  - `111b` RevMII
- **[27] SAVLANINS** - SA or VLAN Insertion Feature. Indicates whether the feature that enables SA or VLAN insertion on transmit is selected. This field becomes 1 if you select the "enable SA and VLAN insertion on Tx" option.
  - `0b` Not selected
  - `1b` Selected
- **[26:25] TSSTSSEL** - Timestamp System Time Source Feature. Indicates the source of the timestamp system time. This field becomes 1 if you select the "enable IEEE 1588 timestamp support" option.
  - `00b` Internal
  - `01b` External
  - `10b` Both internal and external
  - `11b` Reserved
- **[24] MACADR64SEL** - MAC Addresses 64-127. Indicates whether the feature that enables additional 64 MAC address registers (64-127) is selected. This field becomes 1 if you enable the "MAC addresses (64-127) select" option.
  - `0b` Not selected
  - `1b` Selected
- **[23] MACADR32SEL** - MAC Addresses 32-63. Indicates whether the feature that enables additional 32 MAC address registers (32-63) is selected. This field becomes 1 if you select the "MAC addresses 32-63 select" option.
  - `0b` Not selected
  - `1b` Selected
- **[22:18] ADDMACADRSEL** - MAC Addresses 1-31. Indicates whether the feature that enables additional 1-31 MAC address registers is selected. This field becomes 1 if you select a non-zero value for enabling the "MAC addresses 1-31 select" option. 0_0000b - Not selected 0_0001b - Selected
- **[16] RXCOESEL** - Receive Checksum Offload Feature. Indicates whether the feature that enables receive TCP/IP checksum offload is selected. This field becomes 1 if you select the "enable receive TCP/IP checksum check" option.
  - `0b` Not selected
  - `1b` Selected
- **[14] TXCOESEL** - Transmit Checksum Offload Feature. Indicates whether the feature that enables transmit TCP/IP checksum insertion is selected. This field becomes 1 if you select the "enable transmit TCP/IP checksum insertion" option.
  - `0b` Not selected
  - `1b` Selected
- **[13] EEESEL** - Energy Efficient Ethernet (EEE) Feature. Indicates whether the feature that enables EEE is selected. This field becomes 1 if you select the "enable EEE" option.
  - `0b` Not selected
  - `1b` Selected
- **[12] TSSEL** - IEEE 1588-2008 Timestamp Feature. Indicates whether the option that enables IEEE 1588-2008 timestamp is selected. This field becomes 1 if you select the "enable IEEE 1588 timestamp support" option.
  - `0b` Not selected
  - `1b` Selected
- **[9] ARPOFFSEL** - ARP Offload Feature. Indicates whether the feature that enables ARP offload is selected. This field becomes 1 if you select the "enable IPv4 ARP offload" option.
  - `0b` Not selected
  - `1b` Selected
- **[8] MMCSEL** - MAC Management Counters (MMC) Feature. Indicates whether the feature that enables MMC is selected. This field becomes 1 if you select the "enable MMC" option.
  - `0b` Not selected
  - `1b` Selected
- **[7] MGKSEL** - PMT Magic Packet Feature. Indicates whether the feature that enables PMT magic detection is selected. This field becomes 1 if you select the "enable magic packet detection" option.
  - `0b` Not selected
  - `1b` Selected
- **[6] RWKSEL** - PMT Remote Wake-Up Packet Feature. Indicates whether the feature that enables PMT remote wake-up packet detection is selected. This field becomes 1 if you select the "enable remote wake-up packet detection" option.
  - `0b` Not selected
  - `1b` Selected
- **[5] SMASEL** - SMA (MDIO) Interface Feature. Indicates whether the feature that enables station management (MDIO interface) is selected. This field becomes 1 if you select the "enable station management (MDIO interface)" option.
  - `0b` Not selected
  - `1b` Selected
- **[4] VLHASH** - VLAN Hash Filter Feature. Indicates whether the filtering option based on VLAN hash table is selected. This field becomes 1 if you select the "enable VLAN hash table based filtering" option.
  - `0b` Not selected
  - `1b` Selected
- **[3] PCSSEL** - PCS Select. Indicates if either of the TBI, SGMII, or RTBI PHY interface options is selected. This field becomes 1 if you select any one of the TBI, SGMII, or RTBI PHY interface options.
  - `0b` No
  - `1b` Yes
- **[2] HDSEL** - Half-Duplex Support Feature. Indicates whether half-duplex support is available as the mode of operation. This field becomes 1 if you select Half-Duplex as the mode of operation.
  - `0b` Unavailable
  - `1b` Available
- **[1] GMIISEL** - 1000 Mbit/s Support Feature. Indicates whether 1000 Mbit/s support is available as the mode of operation. This field becomes 1 if you select 1000 Mbit/s as the mode of operation.
  - `0b` Unavailable
  - `1b` Available
- **[0] MIISEL** - 10 or 100 Mbit/s Support Feature. Indicates whether 10 or 100 Mbit/s support is available as the mode of operation. This field becomes 1 if you select 10/100 Mbit/s as the mode of operation.
  - `0b` Unavailable
  - `1b` Available

#### MAC_HW_Feature1 - MAC Hardware Feature 1  <sub>(§75.17.38, PDF p.3512)</sub>
- Offset: `120h` | Width: 32 | Access: R | Reset: `2118_29A6h`

Indicates the presence of the second set of optional features or functions of the module. You can use this register to dynamically enable or disable the programs related to these features.

- **[30:27] L3L4FNUM** - L3 Or L4 Filter Number. Indicates the total number of L3 or L4 filters.
  - `0000b` No filters (0)
  - `0001b` 1
  - `0010b` 2
  - `0011b` 3
  - `0100b` 4
  - `0101b` 5
  - `0110b` 6
  - `0111b` 7
  - `1000b` 8
- **[25:24] HASHTBLSZ** - Hash Table Size. Indicates the size of the hash table.
  - `00b` No hash table
  - `01b` 64
  - `10b` 128
  - `11b` 256
- **[23] POUOST** - One Step For PTP Over UDP/IP Feature. Indicates whether the feature that enables one step for PTP over UDP/IP is selected. This field becomes 1 if you select the "enable one-step timestamp for PTP over UDP/IP" option.
  - `0b` Not selected
  - `1b` Selected
- **[21] RAVSEL** - Receive Side-Only AV Feature. Indicates whether the feature that enables audio-video bridging only on the receive side is selected. This field becomes 1 if you select the "enable audio-video bridging on receive side only" option.
  - `0b` Not selected
  - `1b` Selected
- **[20] IndicatesAVSEL** - AV Feature. whether the feature that enables audio-video bridging is selected.
This field becomes 1 if you select the "enable audio video bridging" option.
  - `0b` Not selected
  - `1b` Selected
- **[19] DBGMEMA** - DMA Debug Registers Enable Feature. Indicates whether the feature that enables DMA debug registers is selected. This field becomes 1 if you select the "enable DMA debug mode" option.
  - `0b` Not selected
  - `1b` Selected
- **[18] TSOEN** - TCP Segmentation Offload Enable Feature. Indicates whether the feature that enables TCP segmentation offload for TCP/IP packets is selected. This field becomes 1 if you select the "enable TCP segmentation offloading for TCP/IP packets" option.
  - `0b` Not selected
  - `1b` Selected
- **[17] SPHEN** - Split Header Enable Feature. Indicates whether the feature that enables a split header structure is selected. This field becomes 1 if you select the "enable split header structure" option.
  - `0b` Not selected
  - `1b` Selected
- **[16] DCBEN** - DCB Enable Feature. Indicates whether the feature that enables data center bridging is selected. This field becomes 1 if you select the "enable data center bridging" option.
  - `0b` Not selected
  - `1b` Selected
- **[15:14] ADDR64** - Address Width Feature. Indicates the configured address width.
  - `00b` 32
  - `01b` 40
  - `10b` 48
  - `11b` Reserved
- **[13] ADVTHWORD** - IEEE 1588 High-Word Feature. Indicates whether the feature that enables the IEEE 1588 high-word register is selected. This field becomes 1 if you select the "enable/add IEEE 1588 higher-word register" option.
  - `0b` Not selected
  - `1b` Selected
- **[12] PTOEN** - PTP Offload Enable Feature. Indicates whether the feature that enables PTP offload is selected. This field becomes 1 if you select the "enable PTP timestamp offload" option.
  - `0b` Not selected
  - `1b` Selected
- **[11] OSTEN** - One-Step Timestamping Enable Feature. Indicates whether the feature that enables one-step timestamping is selected. This field becomes 1 if you select the "enable one-step timestamp" option.
  - `0b` Not selected
  - `1b` Selected
- **[10:6] TXFIFOSIZE** - MTL Transmit FIFO Size Feature. Contains the configured value of MTL transmit FIFO (in bytes) expressed as log to base 2 minus 7, which means, Log 2 (TXFIFO_SIZE) - 7. 0_0000b - 128 bytes 0_0001b - 256 bytes 0_0010b - 512 bytes 0_0011b - 1024 bytes 0_0100b - 2048 bytes 0_0101b - 4096 bytes 0_0110b - 8192 bytes 0_0111b - 16384 bytes 0_1000b - 32 KB 0_1001b - 64 KB 0_1010b - 128 KB 0_1011b - Reserved
- **[5] SPRAM** - Single Port RAM Feature. Indicates whether the single-port RAM feature is selected. This field becomes 1 if you select the option that enables the "use single port RAM" feature.
  - `0b` Not selected
  - `1b` Selected
- **[4:0] RXFIFOSIZE** - MTL Receive FIFO Size Feature. Contains the configured value of MTL receive FIFO (in bytes) expressed as log to base 2 minus 7, which means, Log 2 (RXFIFO_SIZE) - 7. 0_0000b - 128 bytes 0_0001b - 256 bytes 0_0010b - 512 bytes 0_0011b - 1024 bytes 0_0100b - 2048 bytes 0_0101b - 4096 bytes 0_0110b - 8192 bytes 0_0111b - 16384 bytes 0_1000b - 32 KB 0_1001b - 64 KB 0_1010b - 128 KB 0_1011b - 256 KB 0_1100b - Reserved

#### MAC_HW_Feature2 - MAC Hardware Feature 2  <sub>(§75.17.39, PDF p.3516)</sub>
- Offset: `124h` | Width: 32 | Access: R | Reset: `0404_1041h`

Indicates the presence of the third set of optional features or functions of the module. You can use this register to dynamically enable or disable the programs related to these features.

- **[30:28] AUXSNAPNUM** - Number Of Auxiliary Snapshot Inputs. Indicates the number of auxiliary snapshot inputs.
  - `000b` No auxiliary input (0)
  - `001b` 1
  - `010b` 2
  - `011b` 3
  - `100b` 4
  - `101b` Reserved
- **[26:24] PPSOUTNUM** - Number Of PPS Outputs. Indicates the number of PPS outputs.
  - `000b` No PPS output (0)
  - `001b` 1
  - `010b` 2
  - `011b` 3
  - `100b` 4
  - `101b` Reserved
- **[21:18] TXCHCNT** - Number Of DMA Transmit Channels. Indicates the number of DMA transmit channels.
  - `0000b` 1
  - `0001b` 2
  - `0010b` 3
  - `0011b` 4
  - `0100b` 5
  - `0101b` 6
  - `0110b` 7
  - `0111b` 8
- **[15:12] RXCHCNT** - Number Of DMA Receive Channels. Indicates the number of DMA receive channels.
  - `0000b` 1
  - `0001b` 2
  - `0010b` 3
  - `0011b` 4
  - `0100b` 5
  - `0101b` 6
  - `0110b` 7
  - `0111b` 8
- **[9:6] TXQCNT** - Number Of MTL Transmit Queues. Indicates the number of MTL transmit queues.
  - `0000b` 1
  - `0001b` 2
  - `0010b` 3
  - `0011b` 4
  - `0100b` 5
  - `0101b` 6
  - `0110b` 7
  - `0111b` 8
- **[3:0] RXQCNT** - Number Of MTL Receive Queues. Indicates the number of MTL receive queues.
  - `0000b` 1
  - `0001b` 2
  - `0010b` 3
  - `0011b` 4
  - `0100b` 5
  - `0101b` 6
  - `0110b` 7
  - `0111b` 8

#### MAC_HW_Feature3 - MAC Hardware Feature 3  <sub>(§75.17.40, PDF p.3519)</sub>
- Offset: `128h` | Width: 32 | Access: R | Reset: `2C37_0E31h`

Indicates the presence of the fourth set of optional features or functions of the module. You can use this register to dynamically enable or disable the programs related to these features.

- **[29:28] ASP** - Automotive Safety Package. Indicates the encoding for the different automotive safety features.
  - `00b` No safety features selected
  - `01b` Only "ECC protection for external memory" feature is selected
  - `10b` All the safety features are selected without the "parity port enable for external interface" feature
  - `11b` All the safety features are selected with the "parity port enable for external interface" feature
- **[27] TBSSEL** - Time-Based Scheduling Feature. Indicates whether the time-based scheduling feature is selected. This field becomes 1 if you select the option that enables the time-based scheduling feature.
  - `0b` Selected
  - `1b` Selected
- **[26] FPESEL** - Frame Preemption Feature. Indicates whether the feature that enables frame preemption is selected. This field becomes 1 if you select the "enable frame preemption" option.
  - `0b` Not selected
  - `1b` Selected
- **[21:20] ESTWID** - Estimated Time Interval Width. Indicates the width configured for the time interval field in the gate control list.
  - `00b` Width not configured
  - `01b` 16 bits
  - `10b` 20 bits
  - `11b` 24 bits
- **[19:17] ESTDEP** - Depth Of Gate Control List. Indicates the depth of gate control list expressed as Log 2 (DWC_EQOS_EST_DEP) - 5.
  - `000b` No depth configured
  - `001b` 64 bytes
  - `010b` 128 bytes
  - `011b` 256 bytes
  - `100b` 512 bytes
  - `101b` 1024 bytes
  - `110b` Reserved
- **[16] ESTSEL** - Enhancements To Scheduling Traffic Feature. Indicates whether the "enhancements to scheduling traffic" feature is selected. This field becomes 1 if you select the "enable enhancements to scheduling traffic" option.
  - `0b` Not selected
  - `1b` Selected
- **[14:13] FRPES** - Flexible Receive Parser Table Entry Size. Indicates the maximum number of parser entries that the flexible receive parser supports.
  - `00b` 64
  - `01b` 128
  - `10b` 256
  - `11b` Reserved
- **[12:11] FRPBS** - Flexible Receive Parser Buffer Size. Indicates the maximum number of packet data bytes that the flexible receive parser supports.
  - `00b` 64
  - `01b` 128
  - `10b` 256
  - `11b` Reserved
- **[10] FRPSEL** - Flexible Receive Parser Feature. Indicates whether the flexible receive parser feature is selected. This field becomes 1 if you select the "enable flexible programmable receive parser" option.
  - `0b` Not selected
  - `1b` Selected
- **[9] PDUPSEL** - Broadcast/Multicast Packet Duplication Feature. Indicates whether the broadcast or multicast duplication feature is selected. This field becomes 1 if you select the "broadcast or multicast packet duplication" option.
  - `0b` Not selected
  - `1b` Selected
- **[5] DVLAN** - Double VLAN Tag Processing Feature. Indicates whether the double VLAN processing feature is selected.
  - `0b` Not selected
  - `1b` Selected
- **[4] CBTISEL** - Queue/Channel Based VLAN Tag Insertion On Transmit Feature. Indicates whether the "queue- or channel-based VLAN tag insertion on Tx" feature is selected. This field becomes 1 if you select the "enable queue- or channel-based VLAN tag insertion on Tx" option.
  - `0b` Not selected
  - `1b` Selected
- **[2:0] NRVF** - Number Of Extended VLAN Tag Filters. Indicates the number of selected extended VLAN tag filters.
  - `000b` No filters (0)
  - `001b` 4
  - `010b` 8
  - `011b` 16
  - `100b` 24
  - `101b` 32
  - `110b` Reserved

#### MAC_MDIO_Address - MAC MDIO Address  <sub>(§75.17.45, PDF p.3532)</sub>
- Offset: `200h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the management cycles to external PHY through a management interface.

- **[27] PSE** - Preamble Suppression Enable. Indicates the status of preamble suppression.
  - If this field is 1, SMA suppresses the 32-bit preamble and transmits MDIO frames with only 1 preamble bit. • If this field is 0, the MDIO frame always includes 32 bits of preamble as defined in the IEEE specification.
  - `0b` Disabled
  - `1b` Enabled
- **[26] BTB** - Back-To-Back Transactions. Indicates the status of back-to-back transactions. When BTB = 1 and NTC > 0, MAC indicates the completion of a read or write command at the end of a frame transfer (before the trailing clocks are transmitted). Therefore, you can initiate the next command, and that command executes immediately irrespective of the number of trailing clocks generated for the previous frame. When BTB = 0, the read or write command completes (GB = 0) only after the trailing clocks generate. In this mode, you must ensure that:
  - NTC is always generated after each frame. • BTB must not be equal to 1 when NTC = 0.
  - `0b` Disabled
  - `1b` Enabled
- **[25:21] PA** - Physical Layer Address. Indicates whether MAC accesses clause 22 PHY devices (out of 32) or clause 45 capable PHYs (out of 32).
- **[20:16] RDA** - Register Or Device Address. Indicates whether MAC accesses clause 22 PHY devices (out of 32) or clause 45 capable PHYs (out of 32).
- **[14:12] NTC** - Number Of Trailing Clocks. Controls the number of trailing clock cycles generated on the GMII_MDC_O (MDC) signal after the end of MDIO frame transmission. The valid values can range from 0 to 7. Writing 3h to this field indicates that there are additional three clock cycles on the MDC line after the end of MDIO frame transfer.
- **[11:8] CR** - CSR Clock Range. Determines the frequency of the MDC clock according to the CSR clock frequencies used in your design:
  - 0000: CSR clock = 60-100 MHz; MDC clock = CSR clock/42 • 0001: CSR clock = 100-150 MHz; MDC clock = CSR clock/62 • 0010: CSR clock = 20-35 MHz; MDC clock = CSR clock/16 • 0011: CSR clock = 35-60 MHz; MDC clock = CSR clock/26 • 0100: CSR clock = 150-250 MHz; MDC clock = CSR clock/102 • 0101: CSR clock = 250-300 MHz; MDC clock = CSR clock/124
  - 0110: CSR clock = 300-500 MHz; MDC clock = CSR clock/204 • 0111: CSR clock = 500-800 MHz; MDC clock = CSR clock/324 When bit 3 of this field is 0, the suggested CSR clock-frequency range applicable to each value ensures that the MDC clock frequency is approximately between 1.0 MHz and 2.5 MHz. When bit 3 of this field is 1, you can achieve a higher MDC clock frequency than the IEEE 802.3 frequency limit of 2.5 MHz, and program a clock divider of a lower value. For example, if the CSR clock frequency is 100 MHz and you write 1010 to this field, the resultant MDC clock frequency equals 12.5 MHz, which is above the range specified in IEEE 802.3. Program these values only if the interfacing chips support faster MDC clocks: • 1000: CSR clock/4 • 1001: CSR clock/6 • 1010: CSR clock/8 • 1011: CSR clock/10 • 1100: CSR clock/12 • 1101: CSR clock/14 • 1110: CSR clock/16 • 1111: CSR clock/18 These bits are not used for accessing RevMII. They are read-only if the RevMII interface is selected as a single PHY interface.
- **[4] SKAP** - Skip Address Packet. Indicates the status of the skip address packet. If this field is 1, SMA does not send the address packets before read, write, or post-read increment address packets. This field is valid only when C45E = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[3] GOC_1** - GMII Operation Command 1. Indicates the status of GMII operation command 1. GMII operation command 1 represents the higher bit of the operation command to PHY or RevMII. The fields GOC_1 and GOC_O indicate these values:
  - 00: Reserved • 01: Write • 10: Post-read increment address for clause 45 PHY • 11: Read
When clause 22 PHY or RevMII is enabled, only write and read commands are valid.
  - `0b` Disabled
  - `1b` Enabled
- **[2] GOC_0** - GMII Operation Command 0. Indicates the status of GMII operation command 0. GMII operation command 0 represents the lower bit of the operation command to PHY or RevMII. When in SMA mode (MDIO master), this field, along with the GOC_1 field, determines the operation to be performed to PHY. This field is read-only and tied to 1 when only RevMII is selected in configuration.
  - `0b` Disabled
  - `1b` Enabled
- **[1] C45E** - Clause 45 PHY Enable. Indicates the status of clause 45 PHY.
  - If this field is 1, clause 45 capable PHY is connected to MDIO. • If this field is 0, clause 22 capable PHY is connected to MDIO.
  - `0b` Disabled
  - `1b` Enabled
- **[0] GB** - GMII Busy. Indicates the status of GMII busy. Writing 1 to this field instructs SMA to initiate a read or write access to the MDIO slave. MAC writes 0 to the field after the MDIO frame transfer is complete. Therefore, you must not write or change any of the fields in the MAC_MDIO_Address and MAC_MDIO_Data registers as long as the value of this field is 1. For write transfers, before writing 1 to this field, you must write a 16-bit data to MAC_MDIO_Data[GD] and MAC_MDIO_Data[RA] if C45E = 1. If C45E = 1, you must also write to MAC_MDIO_Data[RA] before initiating a read transfer. After a read transfer completes (GB = 0), a data read from the PHY register is valid in MAC_MDIO_Data[GD].
NOTE: Even if the addressed PHY is not present, there is no change in the functionality of this field.
Access restrictions apply to this field. It clears automatically and writing 0 to it has no effect.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_MDIO_Data - MAC MDIO Data  <sub>(§75.17.46, PDF p.3536)</sub>
- Offset: `204h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Is used to store the write data to be written to the PHY register located at the address specified in MAC MDIO Address (MAC_MDIO_Address). This register also stores the read data from the PHY register located at the address that MAC MDIO Address (MAC_MDIO_Address) specifies.

- **[31:16] RA** - Register Address. Contains the PHY register address intended for the MDIO frame. This field is valid only when MAC_MDIO_Address[C45E] = 1.
- **[15:0] GD** - GMII Data. Contains the 16-bit data value read from PHY or RevMII after a management read operation or the 16-bit data value to be written to PHY or RevMII before a management write operation.

#### MAC_CSR_SW_Ctrl - MAC CSR Software Control  <sub>(§75.17.47, PDF p.3536)</sub>
- Offset: `230h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains software programmable controls for changing the CSR access response and clearing the status bits on read.

- **[8] SEEN** - Slave Error Response Enable. Indicates the status of the slave error response.
  - If this field is 1, MAC responds with a slave error for accesses to reserved registers in the CSR space. • If this field is 0, MAC sends an "okay" response to registers accessed from the CSR space.
  - `0b` Disabled
  - `1b` Enabled
- **[0] RCWE** - Enable Register Write 1 To Clear (W1C). Enables and disables the W1C feature for some registers. When this field is 1, the access mode of some of the other fields changes from R2C to W1C. When this field is 0, the access mode of those fields remains R2C.
  - `0b` Disabled
  - `1b` Enabled

#### MAC_Address0_High - MAC Address 0 High  <sub>(§75.17.51, PDF p.3541)</sub>
- Offset: `300h` | Width: 32 | Access: RW | Reset: `8000_FFFFh`

Holds the upper 16 bits of the first 6-byte MAC address of the station. The first DA byte that is received on the (G)MII interface corresponds to the LS byte (bits [7:0]) of MAC Address 0 Low (MAC_Address0_Low). For example, if 112233445566h is received (11h in lane 0 of the first column) on (G)MII as the destination address, MAC Address 0 Low (MAC_Address0_Low)[47:0] is compared to 665544332211h. If MAC address registers are configured to be double-synchronized with the (G)MII clock domains, the synchronization is triggered only when bits [31:24] (in Little-Endian mode) or bits [7:0] (in Big-Endian mode) of MAC Address 0 Low (MAC_Address0_Low) are written to. For proper synchronization updates, the consecutive writes to MAC Address 0 Low (MAC_Address0_Low) must be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. Enables MAC address
  - `0b` Disabled and invalid (the field's value must always be 1)
  - `1b` Enabled
- **[17:16] DCS** - DMA Channel Select. If MAC_Ext_Configuration[PDC] = 0, this field contains the binary representation of the DMA channel number to which a receive packet whose DA matches MAC Address 0 Low (MAC_Address0_Low) content is routed. If MAC_Ext_Configuration[PDC] = 1, this field contains the one-hot representation of one or more DMA channel numbers to which a receive packet whose DA matches MAC Address 0 Low (MAC_Address0_Low) content is routed.
- **[15:0] ADDRHI** - MAC Address 0 [47:32]. Contains the upper 16 bits [47:32] of the first 6-byte MAC address. MAC uses this field for filtering the received packets and inserting the MAC address in the transmit flow control (pause) packets.

- **MAC_Address0_Low** @`304h` (§75.17.52, p.3542) MAC Address 0 Low - [31:0] `ADDRLO`: Contains the lower 32 bits of the first 6-byte MAC address. MAC uses this field to filter the received packets and insert the MAC address in the transmit flow control (pause) packets.
#### MAC_Address1_High - MAC Address 1 High  <sub>(§75.17.53, PDF p.3543)</sub>
- Offset: `308h` | Width: 32 | Access: RW | Reset: `0000_FFFFh`

Holds the upper 16 bits of the second 6-byte MAC address of the station. If the MAC address registers are configured to be double-synchronized with the (G)MII clock domains, the synchronization is triggered only when bits [31:24] (in Little-Endian mode) or bits [7:0] (in Big-Endian mode) of MAC Address 1 Low (MAC_Address1_Low) are written to. For proper synchronization updates, the consecutive writes to MAC Address 1 Low (MAC_Address1_Low) must be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. Indicates whether the MAC address is enabled or ignored. If this field is 1, the address filter module uses the second MAC address for perfect filtering. If this field is 0, the address filter module ignores the address used for filtering.
  - `0b` Ignored
  - `1b` Enabled
- **[30] SA** - Source Address. Indicates whether the MAC address is compared to the source or destination address. If this field is 1, MAC Address 1[47:0] is compared to the SA fields of the received packet. If this field is 0, MAC Address 1[47:0] is compared to the DA fields of the received packet.
  - `0b` Destination address
  - `1b` Source address
- **[29:24] MBC** - Mask Byte Control. Contains mask control bits for comparing each of the MAC address bytes. If this field is 1, MAC does not compare the corresponding byte of the received DA or SA with the contents of the MAC address 1 registers. Each bit controls the masking of the bytes as follows:
  - Bit 29: MAC Address 1 High[15:8] • Bit 28: MAC Address 1 High[7:0] • Bit 27: MAC Address 1 Low[31:24] • - .. • Bit 24: MAC Address 1 Low[7:0] You can filter a group of addresses (known as group address filtering) by masking one or more bytes of the address.
- **[17:16] DCS** - DMA Channel Select. If MAC_Ext_Configuration[PDC] = 0, this field contains the binary representation of the DMA channel number to which a receive packet whose DA matches MAC Address 1 Low (MAC_Address1_Low) content is routed. If MAC_Ext_Configuration[PDC] = 1, this field contains the one-hot representation of one or more DMA Channel numbers to which a receive packet whose DA matches MAC Address 1 Low (MAC_Address1_Low) content is routed.
- **[15:0] ADDRHI** - MAC Address 1 [47:32]. Contains the upper 16 bits [47:32] of the second 6-byte MAC address.

- **MAC_Address1_Low** @`30Ch` (§75.17.54, p.3545) MAC Address 1 Low - [31:0] `ContainsADDRLO`: the lower 32 bits of the second 6-byte MAC address. The contents of this field are undefined until you load them after the initialization process.
#### MAC_Address2_High - MAC Address 2 High  <sub>(§75.17.55, PDF p.3546)</sub>
- Offset: `310h` | Width: 32 | Access: RW | Reset: `0000_FFFFh`

Holds the upper 16 bits of the second 6-byte MAC address of the station. If the MAC address registers are configured to be double-synchronized with the (G)MII clock domains, the synchronization is triggered only when bits [31:24] (in Little-Endian mode) or bits [7:0] (in Big-Endian mode) of MAC Address 1 Low (MAC_Address1_Low) are written to. For proper synchronization updates, the consecutive writes to MAC Address 1 Low (MAC_Address1_Low) must be performed after at least four clock cycles in the destination clock domain.

- **[31] AE** - Address Enable. Indicates whether the MAC address is enabled or ignored. If this field is 1, the address filter module uses the second MAC address for perfect filtering. If this field is 0, the address filter module ignores the address for filtering.
  - `0b` Ignored
  - `1b` Enabled
- **[30] SAIfMAC** - Source Address. Indicates whether the MAC address is compared to the source or destination address.
this field is 1, MAC Address 1[47:0] is compared to the SA fields of the received packet. If this field is 0, Address 1[47:0] is compared to the DA fields of the received packet.
  - `0b` Destination address
  - `1b` Source address
- **[29:24] MBC** - Mask Byte Control. Contains mask control bits for comparing each of the MAC address bytes. If this field is 1, MAC does not compare the corresponding byte of the received DA or SA with the contents of MAC address 1 registers. Each bit controls the masking of the bytes as follows:
  - Bit 29: MAC Address 1 High[15:8] • Bit 28: MAC Address 1 High[7:0] • Bit 27: MAC Address 1 Low[31:24] • - .. • Bit 24: MAC Address 1 Low[7:0] You can filter a group of addresses (known as group address filtering) by masking one or more bytes of the address.
- **[17:16] DCS** - DMA Channel Select. If MAC_Ext_Configuration[PDC] = 0, this field contains the binary representation of the DMA channel number to which a receive packet whose DA matches MAC Address 2 Low (MAC_Address2_Low) content is routed. If MAC_Ext_Configuration[PDC] = 1, this field contains the one-hot representation of one or more DMA Channel numbers to which a receive packet whose DA matches MAC Address 2 Low (MAC_Address2_Low) content is routed.
- **[15:0] ADDRHI** - MAC Address 1 [47:32]. Contains the upper 16 bits [47:32] of the second 6-byte MAC address.

- **MAC_Address2_Low** @`314h` (§75.17.56, p.3547) MAC Address 2 Low - [31:0] `ADDRLO`: Contains the lower 32 bits of the second 6-byte MAC address. The content of this field remains undefined until you load it after the initialization process.
#### MMC_Control - MMC Control  <sub>(§75.17.57, PDF p.3548)</sub>
- Offset: `700h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Establishes the operating mode for MMC.

- **[8] UCDBC** - Update MMC Counters For Dropped Broadcast Packets. Indicates the status of MMC counters for dropped broadcast packets.
  - If this field is 1, MAC updates all the related MMC counters for broadcast packets that are dropped because MAC_Packet_Filter[DBF] = 1. • If this field is 0, the MMC counters are not updated for dropped broadcast packets.
NOTE: The CNTRST field has a higher priority than the CNTPRST field. Therefore, if you write 1 to both these fields in the same write cycle, all the counters are cleared and the CNTPRST field becomes 0.
  - `0b` Disabled
  - `1b` Enabled
- **[5] CNTPRSTLVL** - Full-Half Preset. Indicates whether full-half preset is enabled or disabled.
  - If this field is 0 and the CNTPRST field is 1, all the MMC counters are preset to the almost-half value. All octet counters are preset to 7FFF_F800h (half 2 Kbytes) and all packet counters are preset to 7FFF_FFF0h (half 16). • If this field is 1 and the CNTPRST field is 1 too, all MMC counters are preset to the almost-full value. All octet counters are preset to FFFF_F800h (full 2 Kbytes) and all packet counters are preset to FFFF_FFF0h (full 16). For 16-bit counters, the almost-half preset values are 7800h and 7FF0h for the respective octet and packet counters. Similarly, the almost-full preset values for the 16-bit counters are 0xF800 and 0xFFF0.
  - `0b` Disabled
  - `1b` Enabled
- **[4] CNTPRST** - Counters Preset. Indicates whether MMC counter preset is enabled or disabled. If this field is 1, all the counters are initialized or preset to almost full or almost half according to the settings of the CNTPRSTLVL field. This field clears automatically after 1 clock cycle, and along with the CNTPRSTLVL field, is useful for debugging and testing the assertion of interrupts because of the MMC counter becoming half-full or full. Access restrictions apply to this field, which clears automatically.
  - `0b` Disabled
  - `1b` Enabled
- **[3] CNTFREEZ** - MMC Counter Freeze. Indicates the status of MMC counter freeze. If this field is 1, the field freezes all the MMC counters to their current values. Until this field becomes 0, no MMC counter is updated because of any transmitted or received packets. If an MMC counter is read when RSTONRD = 1, that counter is also cleared in this mode.
  - `0b` Disabled
  - `1b` Enabled
- **[2] RSTONRD** - Reset On Read. Indicates whether the reset on read for MMC counters is enabled or disabled. If this field is 1, MMC counters are reset to 0 after read (they clear automatically after reset). The counters are cleared when the least significant byte lane (bits [7:0]) is read.
  - `0b` Disabled
  - `1b` Enabled
- **[1] CNTSTOPRO** - Counter Stop Rollover. Indicates the status of counter stop rollover. If this field is 1, the counter does not roll over to 0 after reaching the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[0] CNTRST** - Counters Reset. Indicates whether MMC counters are reset. If this field is 1, all the counters are reset. This field clears automatically after 1 clock cycle. Access restrictions apply to this field that clears automatically.
  - `0b` Counters are not reset
  - `1b` All counters are reset

#### MMC_Rx_Interrupt - MMC Receive Interrupt  <sub>(§75.17.58, PDF p.3550)</sub>
- Offset: `704h` | Width: 32 | Access: R | Reset: `0000_0000h`

Maintains the interrupts generated from all receive statistics counters when the following conditions occur:

- Receive statistic counters reach half of their maximum values (8000_0000h for a 32-bit counter and 8000h for a 16-bit counter).
- Receive statistic counters cross their maximum values (FFFF_FFFFh for a 32-bit counter and FFFFh for a 16-bit counter). If MMC_Control[CNTSTOPRO] = 1, interrupts are set but the counter remains at all-ones. This is a 32-bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (bits [7:0]) of the respective counter must be read to clear the interrupt bit.

NOTE R_SS_RC means that this register bit is set internally, and is cleared when the counter register is read.

- **[25] RXCTRLPIS** - MMC Receive Control Packet Counter Interrupt Status. Indicates whether the status of the MMC receive control packet counter interrupt is detected. This field becomes 1 when the rxctrlpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[24] ?RXRCVERRPISThisAccessevent** - MMC Receive Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive error packet counter interrupt is detected. field becomes 1 when the rxrcverror counter reaches half of its maximum value or the maximum value. restrictions apply to this field, which clears on read and automatically becomes 1 on an internal occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[23] RXWDOGPIS** - MMC Receive Watchdog Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive watchdog error packet counter interrupt is detected. This field becomes 1 when the rxwatchdog error counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[22] RXVLANGBPIS** - MMC Receive VLAN Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive VLAN good bad packet counter interrupt is detected. This field becomes 1 when the rxvlanpackets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[21] RXFOVPIS** - MMC Receive FIFO Overflow Packet Counter Interrupt Status. Indicates whether the status of the MMC receive FIFO overflow packet counter interrupt is detected. This field becomes 1 when the rxfifooverflow counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[20] RXPAUSPIS** - MMC Receive Pause Packet Counter Interrupt Status. Indicates whether the status of the MMC receive pause packet counter interrupt is detected. This field becomes 1 when the rxpausepackets counter reaches half of its maximum value or the maximum value.
Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[19] RXORANGEPIS** - MMC Receive Out-Of-Range Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive out-of-range error packet counter interrupt is detected. This field becomes 1 when the rxoutofrangetype counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[18] RXLENERPIS** - MMC Receive Length Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive length error packet counter interrupt is detected. This field becomes 1 when the rxlengtherror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[17] RXUCGPIS** - MMC Receive Unicast Good Packet Counter Interrupt Status. Indicates whether the status of the MMC receive unicast good packet counter interrupt is detected. This field becomes 1 when the rxunicastpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[16] ?RX1024TMAXOCTGBPISThismaximumAccessevent** - MMC Receive 1024 To Maximum Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 1024 to maximum octet good bad packet counter interrupt is detected. field becomes 1 when the rx1024tomaxoctets_gb counter reaches half of its maximum value or the value. restrictions apply to this field, which clears on read and automatically becomes 1 on an internal occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[15] RX512T1023OCTGBPIS** - MMC Receive 512 To 1023 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 512 to 1023 octet good bad packet counter interrupt is detected. This field becomes 1 when the rx512to1023octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[14] RX256T511OCTGBPIS** - MMC Receive 256 To 511 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 256 to 511 octet good bad packet counter interrupt is detected. This field becomes 1 when the rx256to511octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[13] RX128T255OCTGBPIS** - MMC Receive 128 To 255 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 128 to 255 octet good bad packet counter interrupt is detected. This field becomes 1 when the rx128to255octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[12] RX65T127OCTGBPIS** - MMC Receive 65 To 127 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 65 to 127 octet good bad packet counter interrupt is detected. The field becomes 1 when the rx65to127octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[11] RX64OCTGBPIS** - MMC Receive 64 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive 64-octet good bad packet counter interrupt is detected. The field becomes 1 when the rx64octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10] RXOSIZEGPIS** - MMC Receive Oversize Good Packet Counter Interrupt Status. Indicates whether the status of the MMC receive oversize good packet counter interrupt is detected. This field becomes 1 when the rxoversize_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[9] RXUSIZEGPIS** - MMC Receive Undersize Good Packet Counter Interrupt Status. Indicates whether the status of MMC receive undersize good packet counter interrupt is detected. This field becomes 1 when the rxundersize_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[8] RXJABERPIS** - MMC Receive Jabber Error Packet Counter Interrupt Status. Indicates whether the status of MMC receive jabber error packet counter interrupt is detected. This field becomes 1 when the rxjabbererror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[7] RXRUNTPIS** - MMC Receive Runt Packet Counter Interrupt Status. Indicates whether the status of the MMC receive runt packet counter interrupt is detected. This field becomes 1 when the rxrunterror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[6] RXALGNERPIS** - MMC Receive Alignment Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive alignment error packet counter interrupt is detected. This field becomes 1 when the rxalignmenterror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[5] RXCRCERPIS** - MMC Receive CRC Error Packet Counter Interrupt Status. Indicates whether the status of the MMC receive CRC error packet counter interrupt is detected. This field becomes 1 when the rxcrcerror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[4] RXMCGPIS** - MMC Receive Multicast Good Packet Counter Interrupt Status. Indicates whether the status of the MMC receive multicast good packet counter interrupt is detected. This field becomes 1 when the rxmulticastpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[3] RXBCGPIS** - MMC Receive Broadcast Good Packet Counter Interrupt Status. Indicates whether the status of the MMC receive broadcast good packet counter interrupt is detected. This field becomes 1 when the rxbroadcastpackets_g counter reaches half of its maximum value or the maximum value.
Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[2] RXGOCTIS** - MMC Receive Good Octet Counter Interrupt Status. Indicates whether the status of the MMC receive good octet counter interrupt is detected. This field becomes 1 when the rxoctetcount_g counter reaches half of its maximum value or its maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[1] RXGBOCTIS** - MMC Receive Good Bad Octet Counter Interrupt Status. Indicates whether the status of the MMC receive good bad octet counter interrupt is detected. This field becomes 1 when the rxoctetcount_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[0] RXGBPKTIS** - MMC Receive Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC receive good bad packet counter interrupt is detected. This field becomes 1 when the rxpacketcount_gb counter reaches half of its maximum value or its maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected

#### MMC_Tx_Interrupt - MMC Transmit Interrupt  <sub>(§75.17.59, PDF p.3557)</sub>
- Offset: `708h` | Width: 32 | Access: R | Reset: `0000_0000h`

Maintains the interrupts generated from all the transmit statistics counters. This register maintains those interrupts that are generated when transmit statistic counters:
- Reach half of their maximum values (8000_0000h for a 32-bit counter and 0x8000 for a 16-bit counter)
- Cross their maximum values (FFFF_FFFFh for a 32-bit counter and FFFFh for a 16-bit counter) If MMC_Control[CNTSTOPRO] = 1, the interrupts are set but the counter remains at all-ones. This is a 32 bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (bits [7:0]) of the respective counter must be read to clear the interrupt bit.

- **[25] TXOSIZEGPIS** - MMC Transmit Oversize Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit oversize good packet counter interrupt is detected. This field becomes 1 when the txoversize_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[24] TXVLANGPIS** - MMC Transmit VLAN Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit VLAN good packet counter interrupt is detected. This field becomes 1 when the txvlanpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[23] TXPAUSPIS** - MMC Transmit Pause Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit pause packet counter interrupt is detected. This field becomes 1 when the txpausepacketserror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[22] TXEXDEFPIS** - MMC Transmit Excessive Deferral Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit excessive deferral packet counter interrupt is detected. This field becomes 1 when the txexcessdef counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[21] TXGPKTIS** - MMC Transmit Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit good packet counter interrupt is detected. This field becomes 1 when the txpacketcount_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[20] TXGOCTIS** - MMC Transmit Good Octet Counter Interrupt Status. Indicates whether the status of the MMC transmit good octet counter interrupt is detected. This field becomes 1 when the txoctetcount_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[19] TXCARERPIS** - MMC Transmit Carrier Error Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit carrier error packet counter interrupt is detected. This field becomes 1 when the txcarriererror counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[18] TXEXCOLPIS** - MMC Transmit Excessive Collision Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit excessive collision packet counter interrupt is detected. This field becomes 1 when the txexesscol counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[17] TXLATCOLPIS** - MMC Transmit Late Collision Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit late collision packet counter interrupt is detected. This field becomes 1 when the txlatecol counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[16] TXDEFPIS** - MMC Transmit Deferred Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit deferred packet counter interrupt is detected. This field becomes 1 when the txdeferred counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[15] TXMCOLGPIS** - MMC Transmit Multiple Collision Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit multiple collision good packet counter interrupt is detected. This field becomes 1 when the txmulticol_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[14] TXSCOLGPIS** - MMC Transmit Single Collision Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit single collision good packet counter interrupt is detected. This field becomes 1 when the txsinglecol_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[13] ?TXUFLOWERPISThismaximumAccessevent** - MMC Transmit Underflow Error Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit underflow error packet counter interrupt is detected. field becomes 1 when the txunderflowerror counter reaches half of its maximum value or the value. restrictions apply to this field, which clears on read and automatically becomes 1 on an internal occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[12] TXBCGBPIS** - MMC Transmit Broadcast Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit broadcast good bad packet counter interrupt is detected. This field becomes 1 when the txbroadcastpackets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[11] TXMCGBPIS** - MMC Transmit Multicast Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit multicast good bad packet counter interrupt is detected. This field becomes 1 when the txmulticastpackets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10] TXUCGBPIS** - MMC Transmit Unicast Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit unicast good bad packet counter interrupt is detected. This field becomes 1 when the txunicastpackets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[9] TX1024TMAXOCTGBPIS** - MMC Transmit 1024 To Maximum Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 1024 to maximum octet good bad packet counter interrupt is detected. This field becomes 1 when the tx1024tomaxoctets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[8] TX512T1023OCTGBPIS** - MMC Transmit 512 To 1023 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 512 to 1023 octet good bad packet counter interrupt is detected. This field becomes 1 when the tx512to1023octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[7] TX256T511OCTGBPIS** - MMC Transmit 256 To 511 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 256 to 511 octet good bad packet counter interrupt is detected. This field becomes 1 when the tx256to511octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[6] TX128T255OCTGBPIS** - MMC Transmit 128 To 255 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 128 to 255 octet good bad packet counter interrupt is detected. This field becomes 1 when the tx128to255octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[5] TX65T127OCTGBPIS** - MMC Transmit 65 To 127 Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 65 to 127 octet good bad packet counter interrupt is detected. This field becomes 1 when the tx65to127octets_gb counter reaches half of its maximum value, and also when it reaches the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[4] TX64OCTGBPIS** - MMC Transmit 64-Octet Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit 64-octet good bad packet counter interrupt is detected. This field becomes 1 when the tx64octets_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[3] TXMCGPIS** - MMC Transmit Multicast Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit multicast good packet counter interrupt is detected.
This field becomes 1 when the txmulticastpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[2] TXBCGPIS** - MMC Transmit Broadcast Good Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit broadcast good packet counter interrupt is detected. This field becomes 1 when the txbroadcastpackets_g counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[1] TXGBPKTIS** - MMC Transmit Good Bad Packet Counter Interrupt Status. Indicates whether the status of the MMC transmit good bad packet counter interrupt is detected. This field becomes 1 when the txpacketcount_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[0] TXGBOCTIS** - MMC Transmit Good Bad Octet Counter Interrupt Status. Indicates whether the status of the MMC transmit good bad octet counter interrupt is detected. This field becomes 1 when the txoctetcount_gb counter reaches half of its maximum value or the maximum value. Access restrictions apply to this field, which clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected

#### MMC_Rx_Interrupt_Mask - MMC Receive Interrupt Mask  <sub>(§75.17.60, PDF p.3564)</sub>
- Offset: `70Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

Maintains the masks for interrupts generated from all the receive statistic counters. These interrupts are generated when the receive statistic counters reach half of their maximum values or the maximum values.

- **[25] RXCTRLPIM** - MMC Receive Control Packet Counter Interrupt Mask. Indicates the status of the MMC receive control packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxctrlpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[24] RXRCVERRPIM** - MMC Receive Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxrcverror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[23] RXWDOGPIM** - MMC Receive Watchdog Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive watchdog error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxwatchdog counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[22] ?RXVLANGBPIMWritingvalue** - MMC Receive VLAN Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive VLAN good bad packet counter interrupt mask. 1 to this field masks the interrupt when the rxvlanpackets_gb counter reaches half of its maximum or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[21] RXFOVPIM** - MMC Receive FIFO Overflow Packet Counter Interrupt Mask. Indicates the status of the MMC receive FIFO overflow packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxfifooverflow counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[20] RXPAUSPIM** - MMC Receive Pause Packet Counter Interrupt Mask. Indicates the status of the MMC receive pause packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxpausepackets counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[19] RXORANGEPIM** - MMC Receive Out-Of-Range Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive out-of-range error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxoutofrangetype counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[18] RXLENERPIM** - MMC Receive Length Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive length error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxlengtherror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[17] RXUCGPIM** - MMC Receive Unicast Good Packet Counter Interrupt Mask. Indicates the status of the MMC receive unicast good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxunicastpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[16] ?RX1024TMAXOCTGBPIMWritingmaximum** - MMC Receive 1024 To Maximum Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 1024 to maximum octet good bad packet counter interrupt mask. 1 to this field masks the interrupt when the rx1024tomaxoctets_gb counter reaches half of its value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[15] RX512T1023OCTGBPIM** - MMC Receive 512 To 1023 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 512 to 1023 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rx512to1023octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[14] RX256T511OCTGBPIM** - MMC Receive 256 To 511 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 256 to 511 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rx256to511octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[13] RX128T255OCTGBPIM** - MMC Receive 128 To 255 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 128 to 255 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rx128to255octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[12] RX65T127OCTGBPIM** - MMC Receive 65 To 127 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 65 to 127 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rx65to127octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[11] RX64OCTGBPIM** - MMC Receive 64-Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive 64-octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rx64octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[10] RXOSIZEGPIM** - MMC Receive Oversize Good Packet Counter Interrupt Mask. Indicates the status of the MMC receive oversize good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxoversize_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[9] RXUSIZEGPIM** - MMC Receive Undersize Good Packet Counter Interrupt Mask. Indicates the status of the MMC receive undersize good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxundersize_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[8] RXJABERPIM** - MMC Receive Jabber Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive jabber error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxjabbererror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[7] RXRUNTPIM** - MMC Receive Runt Packet Counter Interrupt Mask. Indicates the status of the MMC receive runt packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxrunterror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[6] RXALGNERPIM** - MMC Receive Alignment Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive alignment error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxalignmenterror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[5] RXCRCERPIM** - MMC Receive CRC Error Packet Counter Interrupt Mask. Indicates the status of the MMC receive CRC error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxcrcerror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[4] RXMCGPIM** - MMC Receive Multicast Good Packet Counter Interrupt Mask. Indicates the status of the MMC receive multicast good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxmulticastpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[3] RXBCGPIM** - MMC Receive Broadcast Good Packet Counter Interrupt Mask. Indicates the status of the MMC receive broadcast good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxbroadcastpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[2] RXGOCTIM** - MMC Receive Good Octet Counter Interrupt Mask. Indicates the status of the MMC receive good octet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxoctetcount_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[1] RXGBOCTIM** - MMC Receive Good Bad Octet Counter Interrupt Mask. Indicates the status of the MMC receive good bad octet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxoctetcount_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[0] RXGBPKTIM** - MMC Receive Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC receive good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the rxpacketcount_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled

#### MMC_Tx_Interrupt_Mask - MMC Transmit Interrupt Mask  <sub>(§75.17.61, PDF p.3570)</sub>
- Offset: `710h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Maintains the masks for interrupts that are generated when the transmit statistic counters reach half of their maximum values or their maximum values.

- **[25] TXOSIZEGPIM** - MMC Transmit Oversize Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit oversize good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txoversize_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[24] TXVLANGPIM** - MMC Transmit VLAN Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit VLAN good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txvlanpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[23] TXPAUSPIM** - MMC Transmit Pause Packet Counter Interrupt Mask. Indicates the status of the MMC transmit pause packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txpausepackets counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[22] TXEXDEFPIM** - MMC Transmit Excessive Deferral Packet Counter Interrupt Mask. Indicates the status of the MMC transmit excessive deferral packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txexcessdef counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[21] TXGPKTIM** - MMC Transmit Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit good packet counter interrupt mask.
Writing 1 to this field masks the interrupt when the txpacketcount_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[20] TXGOCTIM** - MMC Transmit Good Octet Counter Interrupt Mask. Indicates the status of the MMC transmit good octet counter interrupt mask. Writing 1 to this field masks the interrupt when the txoctetcount_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[19] TXCARERPIM** - MMC Transmit Carrier Error Packet Counter Interrupt Mask. Indicates the status of the MMC transmit carrier error packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txcarriererror counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[18] TXEXCOLPIM** - MMC Transmit Excessive Collision Packet Counter Interrupt Mask. Indicates the status of the MMC transmit excessive collision packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txexcesscol counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[17] TXLATCOLPIM** - MMC Transmit Late Collision Packet Counter Interrupt Mask. Indicates the status of the MMC transmit late collision packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txlatecol counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[16] TXDEFPIM** - MMC Transmit Deferred Packet Counter Interrupt Mask. Indicates the status of the MMC transmit deferred packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txdeferred counter reaches half of the maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[15] TXMCOLGPIM** - MMC Transmit Multiple Collision Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit multiple collision good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txmulticol_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[14] TXSCOLGPIM** - MMC Transmit Single Collision Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit single collision good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txsinglecol_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[13] ?TXUFLOWERPIMWritingvalue** - MMC Transmit Underflow Error Packet Counter Interrupt Mask. Indicates the status of the MMC transmit underflow error packet counter interrupt mask. 1 to this field masks the interrupt when the txunderflowerror counter reaches half of its maximum or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[12] TXBCGBPIM** - MMC Transmit Broadcast Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit broadcast good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txbroadcastpackets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[11] TXMCGBPIM** - MMC Transmit Multicast Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit multicast good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txmulticastpackets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[10] TXUCGBPIM** - MMC Transmit Unicast Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit unicast good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txunicastpackets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[9] TX1024TMAXOCTGBPIM** - MMC Transmit 1024 To Maximum Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 1024 to maximum octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx1024tomaxoctets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[8] TX512T1023OCTGBPIM** - MMC Transmit 512 To 1023 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 512 to 1023 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx512to1023octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[7] TX256T511OCTGBPIM** - MMC Transmit 256 To 511 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 256 to 511 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx256to511octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[6] TX128T255OCTGBPIM** - MMC Transmit 128 To 255 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 128 to 255 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx128to255octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[5] TX65T127OCTGBPIM** - MMC Transmit 65 To 127 Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 65 to 127 octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx65to127octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[4] TX64OCTGBPIM** - MMC Transmit 64-Octet Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit 64-octet good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the tx64octets_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[3] TXMCGPIM** - MMC Transmit Multicast Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit multicast good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txmulticastpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[2] TXBCGPIM** - MMC Transmit Broadcast Good Packet Counter Interrupt Mask. Indicates the status of the MMC transmit broadcast good packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txbroadcastpackets_g counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[1] TXGBPKTIM** - MMC Transmit Good Bad Packet Counter Interrupt Mask. Indicates the status of the MMC transmit good bad packet counter interrupt mask. Writing 1 to this field masks the interrupt when the txpacketcount_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled
- **[0] TXGBOCTIM** - MMC Transmit Good Bad Octet Counter Interrupt Mask. Indicates the status of the MMC transmit good bad octet counter interrupt mask. Writing 1 to this field masks the interrupt when the txoctetcount_gb counter reaches half of its maximum value or the maximum value.
  - `0b` Disabled
  - `1b` Enabled

- **Tx_Octet_Count_Good_Bad** @`714h` (§75.17.62, p.3576) Transmit Octet Count Good Bad - [31:0] `TXOCTGB`: Indicates the number of bytes transmitted, exclusive of preamble and retried bytes, in good and bad packets.
- **Tx_Packet_Count_Good_Bad** @`718h` (§75.17.63, p.3576) Transmit Packet Count Good Bad - [31:0] `TXPKTGB`: Indicates the number of good and bad packets transmitted, exclusive of retried packets.
- **Tx_Octet_Count_Good** @`764h` (§75.17.82, p.3590) Transmit Octet Count Good - [31:0] `TXOCTG`: Indicates the number of bytes transmitted, exclusive of preamble, only in good packets.
- **Tx_Packet_Count_Good** @`768h` (§75.17.83, p.3590) Transmit Packet Count Good - [31:0] `TXPKTG`: Indicates the number of good packets transmitted.
- **Tx_Excessive_Deferral_Error** @`76Ch` (§75.17.84, p.3591) Transmit Excessive Deferral Error - [31:0] `TXEXSDEF`: Indicates the number of packets aborted because of excessive deferral error (deferred for more than two max-sized packet times).
- **Rx_Octet_Count_Good_Bad** @`784h` (§75.17.89, p.3595) Receive Octet Count Good Bad - [31:0] `RXOCTGB`: Indicates the number of bytes received, exclusive of preamble, in good and bad packets.
- **Rx_Octet_Count_Good** @`788h` (§75.17.90, p.3595) Receive Octet Count Good - [31:0] `RXOCTG`: Indicates the number of bytes received, exclusive of preamble, only in good packets.
- **MMC_Tx_Hold_Req_Cntr** @`8ACh` (§75.17.117, p.3617) Transmit Hold Request Counter - [31:0] `TXHRC`: Indicates the count of times that a hold request is given to MAC. Exists when any one of the receive, transmit, or MMC counters is enabled during FPE with AV_EST- enabled configuration.
- **MMC_Rx_Packet_Assembly_Err_Cntr** @`8C8h` (§75.17.120, p.3621) MMC Receive Packet Assembly Error Counter - [31:0] `PAEC`: Indicates the number of MAC frames having reassembly errors on the receiver arising out of mismatch in the fragment count value. Exists when any one of the receive, transmit, or MMC counters is enabled during FPE- enabled configuration.
- **MMC_Rx_Packet_SMD_Err_Cntr** @`8CCh` (§75.17.121, p.3622) MMC Receive Packet SMD Error Counter - [31:0] `PSEC`: Indicates the number of MAC frames rejected because of an unknown SMD value and MAC frame fragments rejected because of arriving with SMD-C when there was no preceding preempted frame. Exists when at least one of the receive, transmit, or MMC counters is enabled during FPE- enabled configuration.
- **MMC_Rx_Packet_Assembly_OK_Cntr** @`8D0h` (§75.17.122, p.3623) MMC Receive Packet Assembly OK Counter - [31:0] `PAOC`: Indicates the number of MAC frames that were successfully reassembled and delivered to MAC. Exists when at least one of the receive, transmit, or MMC counters is enabled during FPE- enabled configuration.
#### MTL_Operation_Mode - MTL Operation Mode  <sub>(§75.17.184, PDF p.3705)</sub>
- Offset: `C00h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Establishes the transmit and receive operating modes and commands.

- **[15] FRPE** - Flexible Receive Parser Enable. Indicates the status of the flexible receive parser.
  - If this field is 1, the programmable receive parser functionality is enabled. • If the receive parser is disabled and is in the middle of parsing, the receive parser functionality is disabled only after completing the current packet parsing. When the receive parser is enabled from the disabled state, the receive parser is activated for the next immediate packet.
  - `0b` Disabled
  - `1b` Enabled
- **[9] CNTCLR** - Counters Reset. Indicates whether the counters are reset.
  - If this field is 1, all the counters are reset. The field clears automatically after one clock cycle. • If you write 1 to this field along with the CNTPRST field, the CNT_PRESET field takes precedence. Access restrictions apply to this field that clears automatically. Writing 0 to it has no effect.
  - `0b` Not reset
  - `1b` Reset
- **[8] CNTPRST** - Counters Preset. Indicates the status of preset counters. If this field is 1,
  - MTL Tx Queue 0 Underflow (MTL_TxQ0_Underflow)[bits 0-7] is initialized or preset to 12'h7F0. • Missed packet and overflow packet counters in MTL Rx Queue Missed Packet Overflow Count (MTL_RxQ0_Missed_Packet_Overflow_Cnt)[bits 0-7] are initialized or preset to 12'h7F0. Access restrictions apply to this field that clears automatically. Writing 0 to it has no effect.
  - `0b` Disabled
  - `1b` Enabled
- **[6:5] SCHALG** - Transmit Scheduling Algorithm. Indicates the algorithm for transmit scheduling.
  - `00b` WRR algorithm
  - `01b` WFQ algorithm when DCB feature selected; otherwise, reserved
  - `10b` DWRR algorithm when DCB feature selected; otherwise, reserved
  - `11b` Strict priority algorithm
- **[2] RAA** - Receive Arbitration Algorithm. Is used to select the arbitration algorithm for the receive side. Queue 0 has the lowest priority and the last queue has the highest priority.
  - `0b` Strict priority (SP)
  - `1b` Weighted strict priority (WSP)
- **[1] DTXSTS** - Drop Transmit Status. Indicates whether the drop transmit status is enabled.
  - If this field is 1, the transmit packet status received from MAC is dropped in MTL. • If this field is 0, the transmit packet status received from MAC is forwarded to the application.
  - `0b` Disabled
  - `1b` Enabled

#### MTL_DBG_CTL - MTL Debug Control  <sub>(§75.17.185, PDF p.3708)</sub>
- Offset: `C08h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls, along with MTL Debug Status (MTL_DBG_STS), the operation mode of FIFO debug access.

- **[18:17] EIEC** - ECC Inject Error Control. Indicates the status of the ECC inject error control feature for transmit, receive, and TSO memories. If EIEE = 1, following are the errors inserted based on the value encoded in this field.
  - `00b` 1-bit error
  - `01b` 2-bit errors
  - `10b` 3-bit errors
  - `11b` 1-bit error in the address field
- **[16] EIEE** - ECC Inject Error Enable. Indicates the status of the ECC error injection feature for transmit, receive, and TSO memories.
  - If the value if this field is 1, it enables the ECC error injection feature. • If the value if this field is 0, it disables the ECC error injection feature.
  - `0b` Disabled
  - `1b` Enabled
- **[15] STSIE** - Transmit Status Available Interrupt Status Enable. Indicates whether the transmit packet available interrupt status is enabled. If this field is 1, an interrupt is generated when transmit status is available in Slave mode.
  - `0b` Disabled
  - `1b` Enabled
- **[14] PKTIE** - Receive Packet Available Interrupt Status Enable. Indicates whether the receive packet available interrupt status is enabled. If this field is 1, an interrupt is generated when EOP of the received packet is written to the receive FIFO.
  - `0b` Disabled
  - `1b` Enabled
- **[13:12] FIFOSEL** - FIFO Selected for Access. Indicates the FIFO selected for debug access.
  - `00b` Transmit FIFO
  - `01b` Transmit status FIFO (only read access when SLVMOD is set)
  - `10b` TSO FIFO (cannot be accessed when SLVMOD is set)
  - `11b` Receive FIFO
- **[11] FIFOWREN** - FIFO Write Enable. Indicates the status of FIFO write. If this field is 1, it enables the write operation on the selected FIFO when FIFO debug access is enabled. This field must not be written to 1 when FIFO debug access is disabled, that is, when FDBGEN = 0. Access restrictions apply to this field that clears automatically. Also, writing 0 to the field clears it and writing 1 sets it.
  - `0b` Disabled
  - `1b` Enabled
- **[10] FIFORDEN** - FIFO Read Enable. Indicates the status of FIFO read. If this field is 1, it enables the read operation on the selected FIFO when FIFO debug access is enabled. This field must not be written to 1 when FIFO debug access is disabled, that is, when FDBGEN = 0. Access restrictions apply to this field that clears automatically. Also, writing 0 to the field clears it and writing 1 sets it.
  - `0b` Disabled
  - `1b` Enabled
- **[9] RSTSEL** - Reset Pointers Of Selected FIFO. Indicates whether the resetting of pointers for the selected FIFO is enabled. If this field is 1, the pointers of the currently selected FIFO are reset when FIFO debug access is enabled. This field must not be written to 1 when FIFO debug access is disabled, that is, when FDBGEN = 0. Access restrictions apply to this field that clears automatically. Also, writing 0 to the field clears it and writing 1 sets it.
  - `0b` Disabled
  - `1b` Enabled
- **[8] RSTALL** - Reset All Pointers. Indicates whether the resetting of all the pointers is enabled. If this field is 1, the pointers of all the FIFOs are reset when the FIFO debug access is enabled. This field must not be written to 1 when FIFO debug access is disabled, that is, when FDBGEN = 0. Access restrictions apply to this field that clears automatically. Also, writing 0 to the field clears it and writing 1 sets it.
  - `0b` Disabled
  - `1b` Enabled
- **[6:5] PKTSTATE** - Encoded Packet State. Is used to write the control information to the transmit FIFO or receive FIFO. These are the values related to the transmit FIFO:
  - 00: Packet data • 01: Control word • 10: SOP data • 11: EOP data These are the values related to the receive FIFO: • 00: Packet data • 01: Normal status • 10: Last status • 11: EOP
  - `00b` Packet data
  - `01b` Control word/normal status
  - `10b` SOP data/last status
  - `11b` EOP data/EOP
- **[3:2] BYTEEN** - Byte Enables. Indicates the number of data bytes valid in the data register during a write operation. This is valid only when MTL_DBG_STS[PKTSTATE] is 2'b10 (EOP), and the transmit FIFO or receive FIFO is selected.
  - `00b` Byte 0 valid
  - `01b` Byte 0 and byte 1 valid
  - `10b` Byte 0, byte 1, and byte 2 valid
  - `11b` All four bytes valid
- **[1] DBGMOD** - Debug Mode Access to FIFO. Indicates the status of Debug mode access to FIFO. If this field is 1, it indicates that the current access to FIFO is read, write, and debug. In this mode, the following access types are allowed:
  - Read and write access to transmit FIFO, TSO FIFO, and receive FIFO • Read access to transmit status FIFO If this field is 0, it indicates that the current access to FIFO is slave access bypassing DMA. In this mode, the following access types are allowed: • Write access to transmit FIFO • Read access to receive FIFO and transmit status FIFO
  - `0b` Disabled
  - `1b` Enabled
- **[0] FDBGEN** - FIFO Debug Access Enable. Indicates the status of FIFO debug access.
  - If this field is 1, it indicates that the FIFO debug mode access is enabled. • If the value of the field is 0, it indicates that FIFO can be accessed only through a master interface.
  - `0b` Disabled
  - `1b` Enabled

#### MTL_DBG_STS - MTL Debug Status  <sub>(§75.17.186, PDF p.3712)</sub>
- Offset: `C0Ch` | Width: 32 | Access: RW | Reset: `0000_0018h`

Contains the status of FIFO debug access.

- **[31:15] LOCR** - Remaining Locations In FIFO. Indicates the remaining locations in FIFO. For Slave Access mode, the field indicates the space available in the selected FIFO, and for Debug Access mode, this field contains the write or read pointer value of the selected FIFO during the write or read operation, respectively. Reset: In single transmit queue configurations, (DWC_EQOS_TXFIFO_SIZE/(DWC_EQOS_DATAWIDTH/ 8)), otherwise 0000h.
- **[9] STSI** - Transmit Status Available Interrupt Status. Indicates whether the transmit status available interrupt status is detected. If this field is 1, it indicates that Slave mode transmit packet is transmitted, and the status is available in transmit status FIFO. The field resets when you write 1 to it.
  - `0b` Not detected
  - `1b` Detected
- **[8] PKTI** - Receive Packet Available Interrupt Status. Indicates whether the receive packet available interrupt status is detected. If this field is 1, it indicates that the MAC layer has written the EOP of the received packet to the receive FIFO. The field resets when you write 1 to it.
  - `0b` Not detected
  - `1b` Detected
- **[4:3] BYTEEN** - Byte Enables. Indicates the number of data bytes valid in the data register during a read operation. This is valid only when MTL_DBG_STS[PKTSTATE] is 2'b10 (EOP), and the transmit FIFO or receive FIFO is selected.
  - `00b` Byte 0 valid
  - `01b` Byte 0 and byte 1 valid
  - `10b` Byte 0, byte 1, and byte 2 valid
  - `11b` All four bytes valid
- **[2:1] PKTSTATE** - Encoded Packet State. Is used to get the control or status information of the selected FIFO. These are the values related to the transmit FIFO.
  - 00: Packet data • 01: Control word • 10: SOP data • 11: EOP data These are the values related to the receive FIFO. • 00: Packet data • 01: Normal status • 10: Last status • 11: EOP This field is applicable only for transmit and receive FIFOs during a read operation.
  - `00b` Packet data
  - `01b` Control word/normal status
  - `10b` SOP data/last status
  - `11b` EOP data/EOP
- **[0] FIFOBUSY** - FIFO Busy. Indicates whether the FIFO busy status is detected.
If this field is 1, it indicates that a FIFO operation is in progress in MAC and the content of the following is invalid:
  - All other fields of this register • All the fields of MTL FIFO Debug Data (MTL_FIFO_Debug_Data)
  - `0b` Not detected
  - `1b` Detected

- **MTL_FIFO_Debug_Data** @`C10h` (§75.17.187, p.3714) MTL FIFO Debug Data - [31:0] `FDBGDATA`: Contains the data to be written to the transmit FIFO, receive FIFO, or TSO FIFO during a debug or slave access write operations. The field contains the data read from the transmit FIFO, receive FIFO, TSO FIFO, or transmit status FIFO during debug or slave access read operations.
#### MTL_Interrupt_Status - MTL Interrupt Status  <sub>(§75.17.188, PDF p.3715)</sub>
- Offset: `C20h` | Width: 32 | Access: R | Reset: `0000_0000h`

Determines the interrupt status of MAC and MTL queues. The software driver (application) reads this register during an interrupt service routine or polling to perform this function.

- **[23] MTLPIS** - MTL Receive Parser Interrupt Status. Indicates whether the MTL receive parser interrupt status is detected. This field indicates an interrupt from the receive parser block. To reset this field, the application must read MTL Rx Parser Interrupt Control Status (MTL_RXP_Interrupt_Control_Status) to get the exact cause of the interrupt and clear its source.
  - `0b` Not detected
  - `1b` Detected
- **[18] ESTISThismust** - EST (TAS- 802.1Qbv) Interrupt Status. Indicates whether the EST (TAS- 802.1Qbv) interrupt status is detected.
field indicates an interrupt event during the operation of 802.1Qbv. To reset the field, the application clear the error or event that caused the interrupt.
  - `0b` Not detected
  - `1b` Detected
- **[17] DBGIS** - Debug Interrupt Status. Indicates whether the debug interrupt status is detected. This field indicates an interrupt event during the slave access. To reset the field, the application must read MTL Debug Status (MTL_DBG_STS) to get the exact cause of the interrupt and clear its source.
  - `0b` Not detected
  - `1b` Detected
- **[1] Q1IS** - Queue 1 Interrupt Status. Indicates whether the queue 1 interrupt status is detected. To reset this field, the application must read MTL Queue 1 Interrupt Control Status (MTL_Q1_Interrupt_Control_Status) to get the exact cause of the interrupt and clear its source.
  - `0b` Not detected
  - `1b` Detected
- **[0] Q0IS** - Queue 0 Interrupt Status. Indicates whether the queue 0 interrupt status is detected. To reset this field, the application must read MTL Queue 0 Interrupt Control Status (MTL_Q0_Interrupt_Control_Status) to get the exact cause of the interrupt and clear its source.
  - `0b` Not detected
  - `1b` Detected

#### MTL_RxQ_DMA_Map0 - MTL Receive Queue DMA Map 0  <sub>(§75.17.189, PDF p.3717)</sub>
- Offset: `C30h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Reserves in EQOS-CORE and EQOS-MTL configurations.

- **[12] Q1DDMACH** - Queue 1 Enabled for DA-based DMA Channel Selection. Enables or disables queue 1 for DA-based DMA channel selection. If this field is 1, it indicates that the packets received in queue 1 are routed to a particular DMA channel as decided in the MAC receiver based on the DMA channel number programmed in the L3-L4 filter registers, or the Ethernet DA address. When this field becomes 0, it indicates that the packets received in queue 1 are routed to the DMA Channel programmed in the MTL_RxQ_DMA_Map0[Q1MDMACH] (bits [10:8]).
  - `0b` Disabled
  - `1b` Enabled
- **[8] Q1MDMACH** - Queue 1 Mapped to DMA Channel. Controls the routing of the received packet in Queue 1 to the DMA channel:
  - `000b` DMA Channel 0
  - `001b` DMA Channel 1
  - `010b` DMA Channel 2
  - `011b` DMA Channel 3
  - `100b` DMA Channel 4
  - `101b` DMA Channel 5
  - `110b` DMA Channel 6
  - `111b` DMA Channel 7 This field is valid when the MTL_RxQ_DMA_Map0[Q1DDMACH] resets. The field's width depends on the number of RX DMA channels and in some configurations all the values may not be valid . For example, if two RX DMA channels are selected, then only 000b and 001b are valid, the other bits are reserved.
- **[4] Q0DDMACH** - Queue 0 Enabled for DA-based DMA Channel Selection. Enables or disables queue 0 for DA-based DMA channel selection. If this field is 1, it indicates that the packets received in queue 0 are routed to a particular DMA channel as decided in the MAC Receiver based on the DMA channel number programmed in the L3-L4 filter registers, or the Ethernet DA address. When this field becomes 0, it indicate that the packets received in queue 0 are routed to the DMA Channel programmed in the MTL_RxQ_DMA_Map0[Q0MDMACH].
  - `0b` Disable
  - `1b` Enable
- **[0] Q0MDMACH** - Queue 0 Mapped to DMA Channel. Controls the routing of the packet received in queue 0 to the DMA channel:
  - `000b` DMA channel 0
  - `001b` DMA channel 1
  - `010b` DMA channel 2
  - `011b` DMA channel 3
  - `100b` DMA channel 4
  - `101b` DMA channel 5
  - `110b` DMA channel 6
  - `111b` DMA channel 7 This field is valid when the MTL_RxQ_DMA_Map0[Q0DDMACH] resets.
The field's width depends on the number of RX DMA channels in some configurations all the values may not be valid. For example, if the number of RX DMA channels selected is 2, only 000 and 001 bits are valid, the other bits are reserved.

#### MTL_TxQ0_Operation_Mode - MTL Tx Queue 0 Operation Mode  <sub>(§75.17.215, PDF p.3760)</sub>
- Offset: `D00h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ0_Operation_M D00h ; ode

Establishes the transmit queue operating modes and commands.

- **[20:16] TQS** - Transmit Queue Size. Indicates the size of the allocated transmit queues in blocks of 256 bytes. This field is read-write only if the number of transit queues are more than one, the reset value is 0x0 and indicates 256 bytes size. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. You must program TQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes . In general, the size of the Queue = (TQS+1)*256 bytes. When the number of transit queue is one, the field is read-only and the reset value reflects the configured TX FIFO size in blocks of 256 bytes. The field's width depends on the transit memory size selected in your configuration. For example, if the memory size is 2048, the field's width is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[6:4] TTC** - Transmit Threshold Control. Controls the threshold level of the MTL transit queue. The transmission starts when the packet size within the MTL transit queue is larger than the threshold, also transmits full packets with length less than the threshold. These fields are used only when MTL_TxQ0_Operation_Mode[TSF] resets.
  - `000b` 32
  - `001b` 64
  - `010b` 96
  - `011b` 128
  - `100b` 192
  - `101b` 256
  - `110b` 384
  - `111b` 512
- **[3:2] TXQEN** - Transmit Queue Enable. Enables or disables the transmit queue 0. 2'b00 - Not enabled 2'b01 - Reserved 2'b10 - Enabled 2'b11 - Reserved This field is read only in single queue configurations and read write in multiple queue configurations.
NOTE: In multiple transit queue configuration, all the queues disables by default and programming this field enables the transit queue.
  - `00b` Not enabled
  - `01b` Enable in AV mode (Reserved in non-AV)
  - `10b` Enabled
  - `11b` Reserved
- **[1] TSF** - Transmit Store and Forward. Indicates whether the transmit store and forward is enabled. When this field is 1, it indicates that the transmission starts when a full packet resides in the MTL transit queue and the TTC values specified in Bits[6:4] of this register are ignored. This field must be changed only when you stop the transmission.
  - `0b` Disabled
  - `1b` Enabled
- **[0] FTQ** - Flush Transmit Queue. Indicates whether the flush transmit queue is enabled. When this field is 1, it indicates that the transit queue controller logic resets to its default values. Therefore, all the data in the transit queue is lost or flushed. After the flushing operation completes this field resets internally. You must not write to the MTL_TxQ1_Operation_Mode until this field resets. The data to which the MAC transmitter has already accepted is not flushed. It is scheduled for transmission and results in underflow and runt packet transmission.
NOTE: The flush operation completes only when the transit queue is empty and the application accepts the pending transit status of all the transmitted packets. To complete the flush operation, the PHY Tx clock (CLK_TX_I) must be active.
Access restriction apply to this field. It clears automatically. Writing 1 sets this field and writing 0 has no effect.
  - `0b` Disabled
  - `1b` Enabled

#### MTL_TxQ0_Underflow - MTL Tx Queue 0 Underflow  <sub>(§75.17.216, PDF p.3763)</sub>
- Offset: `D04h` | Width: 32 | Access: R | Reset: `0000_0000h`

Contains the counter for packets aborted because of transmit queue underflow and packets missed because of receive queue packet flush.

- **[11] UFCNTOVF** - Overflow Bit for Underflow Packet Counter. Indicates whether the overflow is detected for underflow packet counter.
This field is 1, when the transit queue underflow packet counter field overflows, that is, it has crossed the maximum count. In such a scenario, the overflow packet counter resets to all-zeros and this field indicates that the rollover occurred. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10:0] UFFRMCNT** - Underflow Packet Counter. Indicates the number of packets aborted by the controller because of transit queue underflow. This counter increments each time the MAC aborts outgoing packet because of underflow. The counter clears when this register is read with mci_be_i[0] at 1'b1. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### MTL_TxQ0_Debug - MTL Tx Queue 0 Debug  <sub>(§75.17.217, PDF p.3764)</sub>
- Offset: `D08h` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the debug status of various blocks related to the transmit queue.

- **[22:20] STXSTSF** - Number of Status Words in Tx Status FIFO of Queue. Indicates the current number of status in the transit status FIFO of this queue. This field does not reflect the number of status words in transit status FIFO, when MTL_Operation_Mode[DTXSTS] = 1.
- **[18:16] PTXQ** - Number of Packets in the Transmit Queue. Indicates the current number of packets in the transit queue. This field does not reflect the number of packets in the transmit queue, when MTL_Operation_Mode[DTXSTS] = 1.
- **[5] TXSTSFSTS** - MTL Tx Status FIFO Full Status. Indicates whether the MTL transit status and FIFO full status is detected. When this field is 1, it indicates that the MTL transit status FIFO is full. Therefore, MTL cannot accept any more packets for transmission.
  - `0b` Not detected
  - `1b` Detected
- **[4] TXQSTS** - MTL Tx Queue Not Empty Status. Indicates whether the MTL transit queue not empty status is detected. When this field is high, it indicates that the MTL transit queue is not empty and some data is left for transmission.
  - `0b` Not detected
  - `1b` Detected
- **[3] TWCSTS** - MTL Tx Queue Write Controller Status. Indicates whether the MTL transit queue write controller status is detected. When high, this field indicates that the MTL transit queue write controller is active, and transfers the data to the transit queue.
  - `0b` Not detected
  - `1b` Detected
- **[2:1] TRCSTS** - MTL Tx Queue Read Controller Status. Indicates the state of the transit queue read controller.
  - `00b` Idle state
  - `01b` Read state (transferring data to the MAC transmitter)
  - `10b` Waiting for pending transit status from the MAC transmitter
  - `11b` Flushing the transit queue because of the packet abort request from the MAC
- **[0] TXQPAUSED** - Transmit Queue in Pause. Indicates whether the transmit queue in pause is detected. When this field is 1 and the receive flow control is enabled, it indicates that the transit queue is in the pause condition (in the full-duplex only mode) because of the following scenario:
  - Receives PFC packet with the priorities assigned to the transit queue when PFC is enabled. • Receives 802.3x pause packet when PFC is disabled.
  - `0b` Not detected
  - `1b` Detected

#### MTL_TxQ0_Quantum_Weight - MTL Tx Queue Quantum Weight  <sub>(§75.17.219, PDF p.3767)</sub>
- Offset: `D18h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ0_Quantum_W D18h ; eight

Contains the quantum value for Deficit Weighted Round Robin (DWRR), weights for the Weighted Round Robin (WRR), and Weighted Fair Queuing (WFQ) for queue 0.

- **[20:0] ISCQW** - Quantum or Weights. Contains the quantum value in bytes which is added to credit during every queue scanning cycle, when DCB operation enables with DWRR algorithm for queue 0 traffic. The maximum value is 0x1312D0 bytes. Contains the weight for this queue, when DCB operation enables with WFQ algorithm for queue 0 traffic. The maximum value is 0x3FFF where weight of 0 indicates 100% bandwidth. Write 0 to bits[20:14]. The higher the programmed weights, the lesser is the bandwidth that is allocated for the particular transmit queue. This is because the weights compute the packet finish time (weights*packet_size). The lesser the finish time, the higher is the probability of the packet getting scheduled first and consuming more bandwidth. Contains the weight for this queue, when DCB operation or generic queuing operation enables with WRR algorithm for queue 0 traffic. The maximum value is 0x64. Write 0 to bits [20:7].

#### MTL_Q0_Interrupt_Control_Status - MTL Queue 0 Interrupt Control Status  <sub>(§75.17.220, PDF p.3768)</sub>
- Offset: `D2Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_Q0_Interrupt_Contr D2Ch ; ol_Status

Contains the interrupt enable and status bits for the queue 0 interrupts.

- **[24] RXOIE** - Receive Queue Overflow Interrupt Enable. Enables or disables the receive queue overflow interrupt. When this field is 1, it enables the receive queue overflow interrupt. When this field becomes 0, it disables the receive queue overflow interrupt.
  - `0b` Disabled
  - `1b` Enabled
- **[16] RXOVFIS** - Receive Queue Overflow Interrupt Status. Indicates whether the status of receive queue overflow interrupt is detected. This bit indicates that the receive queue had an overflow when you receive the packet. If you transfer a partial packet to the application, the overflow status sets in RDES3[21]. This field is 0 when the application writes 1 to it. Access restriction apply to this field. It becomes 0 automatically on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[9] ABPSIE** - Average Bits Per Slot Interrupt Enable. Enables or disables the average bits per slot interrupt. When this field is 1, it indicates that when you update the average bits per slot status, the MAC asserts the sbd_intr_o or mci_intr_o interrupt. When this field is 0, it indicates that the interrupt do not assert for such an event.
  - `0b` Disabled
  - `1b` Enabled
- **[8] TXUIE** - Transmit Queue Underflow Interrupt Enable. Enables or disables transmit queue underflow interrupt. When this field is 1, it enables the transmit queue underflow interrupt. When this field becomes 0, it disables the transmit queue underflow interrupt.
  - `0b` Disabled
  - `1b` Enabled
- **[1] ABPSIS** - Average Bits Per Slot Interrupt Status. Indicates whether the status of average bits per slot interrupt is detected. When this field is 1, it indicates that the MAC has updated the ABS value. This field is 0 when the application writes 1 it. Access restriction apply to this field. It becomes 0 automatically on an internal event occurrence. Writing 1 sets this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[0] TXUNFIS** - Transmit Queue Underflow Interrupt Status. Indicates whether the status of transmit queue underflow interrupt is detected. This field indicates that, when you transmit the packet,the transmit queue had an underflow. Suspend the transmission and write 1 to an underflow error TDES3[2]. This field is 0, when the application writes 1 to it. Access restriction apply to this field. It becomes 0 automatically on an internal event occurrence. Writing 1 sets this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected

#### MTL_RxQ0_Operation_Mode - MTL Rx Queue 0 Operation Mode  <sub>(§75.17.221, PDF p.3770)</sub>
- Offset: `D30h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RxQ0_Operation_ | D30h ; Mode

Establishes the receive queue operating modes and command. The RFA and RFD fields are not backward compatible with the RFA and RFD fields of 4.00a release

- **[24:20] RQS** - Receive Queue Size. Indicates the size of the allocated receive queues in blocks of 256 bytes. The MTL_RxQ0_Operation_Mode[RQS] is read-write only if the number of receive queues are more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. You must program RQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the Queue = (RQS+1)*256 bytes. When the number of receive queues is one, the field is read-only and the configured receive FIFO size in blocks of 256 bytes is reflected in the reset value. The field width depends on the receive memory size selected in your configuration. For example, if the memory size is 2048, the field width is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[17:14] RFD** - Threshold for Deactivating Flow Control (in half-duplex and full-duplex modes). Controls the threshold (fill-level of Rx queue) at which the flow control is de-asserts after activation.
  - `0` Full minus 1 KB, that is, FULL 1 KB
  - `1` Full minus 1.5 KB, that is, FULL 1.5 KB
  - `2` Full minus 2 KB, that is, FULL 2 KB
  - `3` Full minus 2.5 KB, that is, FULL 2.5 KB ...
  - `14` Full minus 8 KB, that is, FULL 8 KB
  - `15` Full minus 8.5 KB, that is, FULL 8.5 KB
De-assertion is effective only after flow control is asserted.
NOTE: You must program the value in such a way that the threshold is a positive number.
When MTL_RxQ0_Operation_Mode[EHFC] = 1, these values are applicable only when the receive queue size which the MTL_RxQ0_Operation_Mode[RQS] determines is equal to or greater than 4 KB. For a given queue size, the values ranges between 0 and the encoding for FULL minus (QSIZE - 0.5 KB) and all other values are illegal. Here the term FULL and QSIZE refers to the queue size which the MTL_RxQ0_Operation_Mode[RQS] determines. The field width depends on RX FIFO size selected during the configuration. Remaining bits are reserved and read only.
- **[11:8] RFA** - Threshold for Activating Flow Control (in half-duplex and full-duplex). Controls the threshold (fill-level of receive queue) at which the flow control is activated. See MTL_RxQ0_Operation_Mode[RFD] for more information on encoding for this field.
- **[7] EHFC** - Enable Hardware Flow Control. Enables or disables hardware flow control. If this field is 1, it enables the flow control signal operation, on the basis of the fill-level of receive queue. When this field becomes 0, it disables the flow control operation.
  - `0b` Disable
  - `1b` Enable
- **[6] DIS_TCP_EF** - Disable Dropping of TCP/IP Checksum Error Packets. Enables or disable dropping of TCP or IP checksum error packets. When this field is 1, it indicates that the MAC does not drop the packets which only have the errors which the receive checksum offload engine detects. Such packets have errors only in the encapsulated payload. There are no errors (including FCS error) in the Ethernet packet received by the MAC. When this field becomes 0, it indicates that all error packets are dropped if MTL_RxQ0_Operation_Mode[FEP] resets.
  - `0b` Enable
  - `1b` Disable
- **[5] RSF** - Receive Queue Store and Forward. Indicates whether the receive queue store and forward is enabled. When this field is 1, it indicates that the module reads a packet from the receive queue only after the complete packet has been written to it, ignores the MTL_RxQ0_Operation_Mode[RTC].
When this field becomes 0, it indicates that the receive queue operates in the Threshold (cut-through) mode, subject to the threshold which the MTL_RxQ0_Operation_Mode[RTC] specifies.
  - `0b` Disabled
  - `1b` Enabled
- **[4] FEP** - Forward Error Packets. Indicates whether the forward error packets are enabled. When this field becomes 0, it indicates that the receive queue drop packets with an error status (CRC error, GMII_ER, watchdog timeout, or overflow). However, the packet does not drop if the start byte (write) pointer of a packet is already transferred to the read controller side (in Threshold mode). When this field is 1, it indicates that all packets except the runt error packets are forwarded to the application or DMA. The packet is dropped irrespective of the setting of this field, if MTL_RxQ0_Operation_Mode[RSF] is 1 and the receive queue overflows when a partial packet is written. However, if MTL_RxQ0_Operation_Mode[RSF] becomes 0 and the receive queue overflows when a partial packet is written, a partial packet might be forwarded to the application or DMA.
  - `0b` Disabled
  - `1b` Enabled
- **[3] FUP** - Forward Undersized Good Packets. Indicates whether the forward undersized good packets are enabled. When this field is 1, it indicates that the receive queue forwards the undersized good packets (packets with no error and length less than 64 bytes), including pad-bytes and CRC. When this field becomes 0, it indicates that the receive queue drops all packets of less than 64 bytes, unless a packet is already transferred because of the lower value of receive threshold, for example, MTL_RxQ0_Operation_Mode[RTC] = 01.
  - `0b` Disabled
  - `1b` Enabled
- **[1:0] RTC** - Receive Queue Threshold Control. Controls the threshold level of the MTL receive queue (in bytes). The received packet is transferred to the application or DMA when the packet size within the MTL receive queue is larger than the threshold. In addition, automatically transfer full packets with length less than the threshold. This field is valid only when MTL_RxQ0_Operation_Mode[RSF] = 0. This field is ignored when MTL_RxQ0_Operation_Mode[RSF] = 1.
  - `00b` 64
  - `01b` 32
  - `10b` 96
  - `11b` 128

#### MTL_RxQ0_Missed_Packet_Overflow_Cnt - MTL Rx Queue Missed Packet Overflow Count  <sub>(§75.17.222, PDF p.3774)</sub>
- Offset: `D34h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RxQ0_Missed_Pac | D34h ; ket_Overflow_Cnt

Contains the counter for packets missed because of receive queue packet flush and packets discarded because of receive queue overflow.

- **[27] MISCNTOVF** - Missed Packet Counter Overflow Bit. Indicates whether the missed packet counter overflow is detected. When this field is 1, it indicates that the receive queue missed packet counter has crossed the maximum limit.
Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[26:16] MISPKTCNT** - Missed Packet Counter. Indicates the number of packets this module has missed because the application asserts ari_pkt_flush_i[] for this queue. This counter resets when this register reads with mci_be_i[0] at 1b1. This counter increments by 1 when the DMA discards the packet because of buffer unavailability. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
- **[11] OVFCNTOVF** - Overflow Counter Overflow Bit. Indicates whether the counter overflow is detected. When this field is 1, it indicates that the receive queue overflow packet counter field has crossed the maximum limit. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10:0] OVFPKTCNT** - Overflow Packet Counter. Indicates the number of packets which this module discards because of receive queue overflow. This counter increments each time the module discards an incoming packet because of overflow. This counter resets when this register reads with mci_be_i[0] at 1'b1. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### MTL_RxQ0_Debug - MTL Rx Queue 0 Debug  <sub>(§75.17.223, PDF p.3775)</sub>
- Offset: `D38h` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the debug status of various blocks related to the receive queue.

- **[29:16] PRXQ** - Number of Packets in Receive Queue. Indicates the current number of packets in the receive queue. The theoretical maximum value for this field is 256KB/16B = 16K packets, that is, Max_Queue_Size/Min_Packet_Size.
- **[5:4] RXQSTS** - MTL Rx Queue Fill-Level Status. Provides the status of the receive queue fill-level.
  - `00b` Rx Queue empty
  - `01b` Rx Queue fill-level below flow-control deactivate threshold
  - `10b` Rx Queue fill-level above flow-control activate threshold
  - `11b` Rx Queue full
- **[2:1] RRCSTS** - MTL Rx Queue Read Controller State. Provides the state of the receive queue read controller.
  - `00b` Idle state
  - `01b` Reading packet data
  - `10b` Reading packet status (or timestamp)
  - `11b` Flushing the packet data and status
- **[0] RWCSTS** - MTL Rx Queue Write Controller Active Status. Indicates whether the MTL receive queue write controller active status is detected. When high, this bit indicates that the MTL receive queue write controller is active, and it is transferring a received packet to the receive queue.
  - `0b` Not detected
  - `1b` Detected

#### MTL_RxQ0_Control - MTL Rx Queue 0 Control 0  <sub>(§75.17.224, PDF p.3777)</sub>
- Offset: `D3Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the receive arbitration and passing of received packets to the application.

- **[3] RXQ_FRM_ARBIT** - Receive Queue Packet Arbitration. Indicates whether the receive queue packet arbitration is enabled.
When this field is 1, it indicates that the module drives the packet data to the ARI interface such that the entire packet data of currently-selected queue transmits before switching to other queue. When this field becomes 0, it indicates that the module drives the packet data to the ARI interface such that the following amount of data of currently-selected queue transmits before switching to other queue:
  - PBL amount of data (indicated by ari_qN_pbl_i[]), or • Complete data of a packet The status and the timestamp are not a part of the PBL data. Therefore, the module drives the complete status (including timestamp status) during first PBL request for the packet (in store-and-forward mode) or the last PBL request for the packet (in Threshold mode).
  - `0b` Disabled
  - `1b` Enabled
- **[2:0] RXQ_WEGT** - Receive Queue Weight. Indicates the weight assigned to receive queue 0. You must write a value to this field that is 1 less than the required queue weight. Therefore, if this field is 0, it indicates that the queue weight is 1, if this field is 1, it indicates that the queue weight is 2, and so on. You must use this weight to calculate the number of continuous PBL or packet requests, depending on the value of RXQ_FRM_ARBIT, allocated to the queue in an arbitration cycle. The field's value changes when the current service round completes or when there is a change from RAA=SP to RAA=WSP algorithm. This approach is required for a smooth transition. You must configure MTL Rx Queue 0 Control 0 (MTL_RxQ0_Control) before MTL Operation Mode (MTL_Operation_Mode) if you want to change the field's value before either of these two processes completes.

#### MTL_TxQ1_Operation_Mode - MTL Tx Queue 1 Operation Mode  <sub>(§75.17.225, PDF p.3778)</sub>
- Offset: `D40h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ1_Operation_M D40h ; ode

Establishes the transmit queue operating modes and commands.

- **[20:16] TQS** - Transmit Queue Size. Indicates the size of the allocated transmit queues in blocks of 256 bytes. This field is read-write only if the number of transit queues is more than one, the reset value is 0x0 and indicates size of 256 bytes. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes and so on. You must program TQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, the size of the queue = (TQS+1)*256 bytes. When the number of transit queues is one, the field is read-only and the reset value reflects the configured TX FIFO size in blocks of 256 bytes. The field width depends on the transit memory size selected in your configuration. For example, if the memory size is 2048, the field width is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[6:4] TTC** - Transmit Threshold Control. Controls the threshold level of the MTL Tx Queue. The transmission starts when the packet size within the MTL Tx Queue is larger than the threshold. In addition, it also transmit full packets with length less than the threshold. These fields are used only when the MTL_TxQ1_Operation_Mode[TSF] resets.
  - `000b` 32
  - `001b` 64
  - `010b` 96
  - `011b` 128
  - `100b` 192
  - `101b` 256
  - `110b` 384
  - `111b` 512
- **[3:2] TXQEN** - Transmit Queue Enable. Enables or disables the transmit queue 0. 2'b00 - Not enabled 2'b01 - Enable in AV mode 2'b10 - Enabled 2'b11 - Reserved
NOTE: All the queues disables by default, in multiple transit queues configuration. You must program this field to enable the transit queue.
  - `00b` Not enabled
  - `01b` Enable in AV mode (Reserved in non-AV)
  - `10b` Enabled
  - `11b` Reserved
- **[1] TSF** - Transmit Store and Forward. Indicates whether the transmit store and forward is enabled. When this field is 1, it indicates that the transmission starts when full packet resides in the MTL transit queue and the TTC values specified in MTL_TxQ1_Operation_Mode[TTC] are ignored. This field must change only when the transmission stops.
  - `0b` Transmit Store and Forward is disabled
  - `1b` Transmit Store and Forward is enabled
- **[0] FTQ** - Flush Transmit Queue. Indicates whether the flush transmit queue is enabled. When this field is 1, it indicates that the transmit queue controller logic resets to its default values. Therefore, all the data in the transit queue is lost or flushed. This field resets internally when the flushing operation completes. Until this field becomes 0, you must not write to MTL_TxQ1_Operation_Mode. The data which the MAC transmitter has already accepted is not flushed. It is scheduled for transmission and results in an underflow and runt packet transmission.
NOTE: The flush operation completes only when the transit queue is empty and the application has accepted the pending transit status of all transmitted packets. To complete this flush operation, the PHY Tx clock (CLK_TX_I) must be active.
Access restriction apply to this field. Writing 1 sets this field and it clears automatically. Writing 0 has no effect.
  - `0b` Disabled
  - `1b` Enabled

#### MTL_TxQ1_Underflow - MTL Tx Queue 1 Underflow  <sub>(§75.17.226, PDF p.3781)</sub>
- Offset: `D44h` | Width: 32 | Access: R | Reset: `0000_0000h`

Contains the counter for packets aborted because of transmit queue underflow and packets missed because of receive queue packet flush.

- **[11] UFCNTOVF** - Overflow Bit for Underflow Packet Counter. Indicates whether the overflow is detected for underflow packet counter. When this field is 1, it indicates that every time the transit queue underflow packet counter field overflows, that is, it has crossed the maximum count. In such case, the overflow packet counter resets to all-zeros and this field indicates that the rollover have occurred.
Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10:0] UFFRMCNT** - Underflow Packet Counter. Indicates the number of packets which the controller abort because of transit queue underflow. This counter increments each time the MAC aborts outgoing packet because of underflow. The counter clears when this register is read with mci_be_i[0] at 1'b1. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### MTL_TxQ1_Debug - MTL Tx Queue 1 Debug  <sub>(§75.17.227, PDF p.3782)</sub>
- Offset: `D48h` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the debug status of various blocks related to the transmit queue.

- **[22:20] STXSTSF** - Number of Status Words in Tx Status FIFO of Queue. Indicates the current number of status in the transit status FIFO of this queue. When MTL_Operation_Mode[DTXSTS] = 1, this field does not reflect the number of status words in transit status FIFO.
- **[18:16] PTXQ** - Number of Packets in the Transmit Queue. Indicates the current number of packets in the transit queue. When MTL_Operation_Mode[DTXSTS] = 1, this field does not reflect the number of packets in the transmit queue.
- **[5] TXSTSFSTS** - MTL Tx Status FIFO Full Status. Indicates whether the MTL transit status FIFO full status is detected. When this field is 1, it indicates that the MTL transit status FIFO is full. Therefore, the MTL cannot accept any more packets for transmission.
  - `0b` Not detected
  - `1b` Detected
- **[4] TXQSTS** - MTL Tx Queue Not Empty Status. Indicates whether the MTL transit queue not empty status is detected. When this field is 1, it indicates that the MTL transit queue is not empty and some data is left for transmission.
  - `0b` Not detected
  - `1b` Detected
- **[3] TWCSTS** - MTL Tx Queue Write Controller Status. Indicates whether the MTL transit queue write controller status is detected. When this field is 1, it indicates that the MTL transit queue write controller is active, and it is transferring the data to the transit queue.
  - `0b` Not detected
  - `1b` Detected
- **[2:1] TRCSTS** - MTL Tx Queue Read Controller Status. Indicates the state of the transit queue read controller.
  - `00b` Idle state
  - `01b` Read state (transferring data to the MAC transmitter)
  - `10b` Waiting for pending transit status from the MAC transmitter
  - `11b` Flushing the transit queue because of the packet abort request from the MAC
- **[0] TXQPAUSED** - Transmit Queue in Pause. Indicates whether the transmit queue in pause status is detected. When this field is 1 and the receive flow control is enabled, it indicates that the transit queue is in the pause condition (in the full-duplex only mode) because of these scenarios:
  - Reception of the PFC packet for the priorities assigned to the transit queue when PFC is enabled. • Reception of 802.3x pause packet when PFC is disabled.
  - `0b` Not detected
  - `1b` Detected

#### MTL_TxQ1_Quantum_Weight - MTL Tx Queue 1 Quantum Weight  <sub>(§75.17.230, PDF p.3786)</sub>
- Offset: `D58h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ1_Quantum_W D58h ; eight

Provides the average traffic transmitted in queue 1.

- **[20:0] ISCQW** - idleSlopeCredit, Quantum or Weights. idleSlopeCredit Contains the idleSlopeCredit value required for the credit-based shaper algorithm for queue 1, when you enables the AV feature. This is the rate of change of credit in bits per cycle (40 ns for 100 Mbit/s; 8 ns for 1000 Mbit/s; 3.2 ns for 2500 Mbit/s) when the credit is increasing. You must program this field with computed credit in bits per cycle scaled by 1,024. The maximum value is portTransmitRate, that is, 0x2000 in 1000/2500 Mbit/s mode and 0x1000 in 100 Mbit/s mode. Bits[20:14] must be written to zero. Quantum Contains the quantum value in bytes to be added to credit during every queue scanning cycle, when you enables the DCB operation with DWRR algorithm for queue 1 traffic. The maximum value is 0x1312D0 bytes. Weights Contains the weight for this queue, when you enables the DCB operation with WFQ algorithm for queue 1 traffic. The maximum value is 0x3FFF where weight of 0 indicates 100% bandwidth. Bits[20:14] must be written to zero. Contains the weight for this queue, when you enables the DCB operation or generic queuing operation with WRR algorithm for queue 1 traffic. The maximum value is 0x64. Bits [20:7] must be written to zero.
NOTE: In multiple Queue configuration you must program this field in respective per queue register to some non-zero value when multiple queues are enabled or single queue other than Q0 is enabled. You must not program this field when only Q0 is enabled. In general, you must program a non-zero value on both receive and transmit when WRR algorithm is selected. In receive, the register is MTL_Operation_Mode register.
NOTE: For WFQ algorithm, higher the programmed weights lesser the bandwidth allocated for that transmit queue. The finish time is not a function of particular packet alone but it is according to the formula: (previous_finish_time of particular Transmit Queue + (weights*packet_size))
NOTE: The programmed weights do not correspond to the number of packets but the fraction of bandwidth or time allocated for particular queue w.r.t. total BW or time.

#### MTL_Q1_Interrupt_Control_Status - MTL Queue 1 Interrupt Control Status  <sub>(§75.17.234, PDF p.3791)</sub>
- Offset: `D6Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_Q1_Interrupt_Contr D6Ch ; ol_Status

Contains the interrupt enable and status bits for the queue 1 interrupts.

- **[24] RXOIE** - Receive Queue Overflow Interrupt Enable. Enables or disables the receive queue overflow interrupt. When this field is 1, it enables the receive queue overflow interrupt. When this field becomes 0, it disables the receive queue overflow interrupt.
  - `0b` Disable
  - `1b` Enable
- **[16] RXOVFIS** - Receive Queue Overflow Interrupt Status. Indicates whether the status of receive queue overflow interrupt is detected. Indicates that the receive queue had an overflow when it receives the packet. If you transfers a partial packet to the application, the overflow status sets in RDES3[21]. This field is 0 when the application writes 1 to it.
Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[9] ABPSIE** - Average Bits Per Slot Interrupt Enable. Indicates whether an average bits per slot interrupt is enabled. When this field is 1, it indicates that the MAC asserts the sbd_intr_o or mci_intr_o interrupt when you update the average bits per slot status. When this field is 0, it indicates that the interrupt is not asserted for such an event.
  - `0b` Disabled
  - `1b` Enabled
- **[8] TXUIE** - Transmit Queue Underflow Interrupt Enable. Enables or disables the transmit queue underflow interrupt. When this field is 1, it enables the transmit queue underflow interrupt. When this field becomes 0, it disables the transmit queue underflow interrupt.
  - `0b` Disabled
  - `1b` Enabled
- **[1] ABPSIS** - Average Bits Per Slot Interrupt Status. Indicates whether the average bits per slot interrupt status is detected. When this field is 1, it indicates that the MAC has updated the ABS value. This field is 0 when the application writes 1 to it. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[0] TXUNFIS** - Transmit Queue Underflow Interrupt Status. Indicates whether the transmit queue underflow interrupt status is detected. Indicates that the transmit queue had an underflow when you transmits the packet. Suspends the transmission and sets an underflow error TDES3[2]. This field is 0 when the application writes 1 to this field.
Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected

#### MTL_RxQ1_Operation_Mode - MTL Rx Queue 1 Operation Mode  <sub>(§75.17.235, PDF p.3793)</sub>
- Offset: `D70h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RxQ1_Operation_ | D70h ; Mode

Establishes the receive queue operating modes and command. The MTL_RxQ1_Operation_Mode[RFA] and MTL_RxQ1_Operation_Mode[RFD] are not backward compatible with the RFA and RFD fields of 4.00a release.

- **[24:20] RQSresetandtheWhenRXThememory** - Receive Queue Size. Indicates the size of the allocated receive queues in blocks of 256 bytes. MTL_RxQ1_Operation_Mode[RQS] is read-write only if the number of receive queues is more than one, the
value is 0x0 and indicates 256 bytes size. This means that value of 0x0 = 256 bytes, 0x1 = 512 bytes so on. You must program RQS [5:0] = 6'b001111 to allocate queue size of 4096 (4K) bytes. In general, size of the Queue = (RQS+1)*256 bytes. the number of receive queues is one, the field is read-only and the reset value reflects the configured FIFO size in blocks of 256 bytes. field width depends on the receive memory size selected in your configuration. For example, if the size is 2048, the field width is 3 bits: LOG2(2048/256) = LOG2(8) = 3 bits
- **[17:14] RFD** - Threshold for Deactivating Flow Control (in half-duplex and full-duplex modes). Controls the threshold (fill-level of Rx queue) at which the flow control de-asserts after activation
  - `0` Full minus 1 KB, that is, FULL 1 KB
  - `1` Full minus 1.5 KB, that is, FULL 1.5 KB
  - `2` Full minus 2 KB, that is, FULL 2 KB 3 -Full minus 2.5 KB, that is, FULL 2.5 KB ...
  - `14` Full minus 8 KB, that is, FULL 8 KB
  - `15` Full minus 8.5 KB, that is, FULL 8.5 KB The de-assertion is effective only when flow control asserts.
NOTE: Program the value in such a way that the threshold is a positive number.
When MTL_RxQ1_Operation_Mode[EHFC] = 1, these values are applicable only when the receive queue size which MTL_RxQ1_Operation_Mode[RQS] determines, is equal to or greater than 4 KB. For a given queue size, the values ranges between 0 and the encoding for FULL minus (QSIZE - 0.5 KB) and all other values are illegal. Here the term FULL and QSIZE refers to the queue size which MTL_RxQ1_Operation_Mode[RQS] determines. The field width depends on RX FIFO size selected during the configuration. Remaining bits are reserved and read only.
- **[11:8] RFA** - Threshold for Activating Flow Control (in half-duplex and full-duplex. Controls the threshold (fill-level of Rx queue) at which the flow control activates. See MTL_RxQ1_Operation_Mode[RFD], for more information on encoding for this field.
- **[7] EHFC** - Enable Hardware Flow Control. Enables or disables hardware flow control. If this field is 1, it enables the flow control signal operation, based on the receive queue's fill-level. When this field becomes 0, it disables the flow control operation.
  - `0b` Disable
  - `1b` Enable
- **[6] DIS_TCP_EF** - Disable Dropping of TCP or IP Checksum Error Packets. Indicates whether the dropping of TCP or IP checksum error packets is enabled. When this field is 1, it indicates that the MAC does not drop the packets which only have the errors that the receive checksum offload engine detects. Such packets have errors only in the encapsulated payload. MAC receives an Ethernet packet in which there are no errors (including FCS error). When this field becomes 0, it indicates that all the error packets drop if MTL_RxQ1_Operation_Mode[FEP] resets.
  - `0b` Enabled
  - `1b` Disabled
- **[5] RSF** - Receive Queue Store and Forward. Indicates whether the receive queue store and forward is enabled. When this field is 1, it indicates that the module reads a packet from the receive queue only after the complete packet is written to it and ignores MTL_RxQ1_Operation_Mode[RTC]. When this field becomes 0, it indicates that the receive queue operates in the Threshold (cut-through) mode, subject to the threshold which MTL_RxQ1_Operation_Mode[RTC] specifies.
  - `0b` Disabled
  - `1b` Enabled
- **[4] FEP** - Forward Error Packets. Indicates whether the forward error packets are enabled. If this field becomes 0, it indicates that the receive queue drops the packets with an error status (CRC error, GMII_ER, watchdog timeout, or overflow). However, the packet does not drops, if the start byte (write) pointer of a packet is already transferred to the read controller side in Threshold mode. When this field is 1, it indicates that all the packets except the runt error packets forward to the application or DMA. If MTL_RxQ1_Operation_Mode[RSF] is 1 and the receive queue overflows when a partial packet is written, the packet drops irrespective of the setting of this field. However, if MTL_RxQ1_Operation_Mode[RSF] resets and the receive queue overflows when a partial packet is written, you may forward a partial packet to the application or DMA.
  - `0b` Disabled
  - `1b` Enabled
- **[3] FUP** - Forward Undersized Good Packets. Indicates whether the forward undersized good packets are enabled. When this field is 1, it indicates that the receive queue forwards the undersized good packets (packets with no error and length less than 64 bytes), including pad-bytes and CRC. When this field becomes 0, it indicates that the receive queue drops all the packets of less than 64 bytes, unless a packet is already transferred because of the lower value of Rx Threshold, for example, RTC = 01.
  - `0b` Disabled
  - `1b` Enabled
- **[1:0] RTC** - Receive Queue Threshold Control. Controls the threshold level of the MTL Rx queue (in bytes): The received packet is transferred to the application or DMA when the packet size within the MTL receive queue is larger than the threshold. Also, the full packets with length less than the threshold are automatically transferred. This field is valid only when MTL_RxQ1_Operation_Mode[RSF] = 0. This field is ignored when MTL_RxQ1_Operation_Mode[RSF] = 1.
  - `00b` 64
  - `01b` 32
  - `10b` 96
  - `11b` 128

#### MTL_RxQ1_Missed_Packet_Overflow_Cnt - MTL Rx Queue 1 Missed Packet Overflow Counter  <sub>(§75.17.236, PDF p.3796)</sub>
- Offset: `D74h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RxQ1_Missed_Pac | D74h ; ket_Overflow_Cnt

Contains the counter for packets missed because of receive queue packet flush and packets discarded because of receive queue overflow.

- **[27] MISCNTOVF** - Missed Packet Counter Overflow Bit. Indicates whether the missed packet counter overflow is detected. When this field is 1, it indicates that the receive queue missed packet counter has crossed the maximum limit. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[26:16] MISPKTCNT** - Missed Packet Counter. Indicates the number of packets the module has missed because the application asserted ari_pkt_flush_i[] for this queue. This counter resets when this register is read with mci_be_i[0] at 1b1. This counter increases by 1 when the DMA discards the packet because of buffer unavailability. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
- **[11] OVFCNTOVF** - Overflow Counter Overflow Bit. Indicates whether the counter overflow status is detected. When this field is 1, it indicates that the receive queue overflow packet counter field has crossed the maximum limit.
Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not detected
  - `1b` Detected
- **[10:0] OVFPKTCNT** - Overflow Packet Counter. Indicates the number of packets which the module discards because of receive queue overflow. This counter increments each time the module discards an incoming packet because of overflow. It resets when this register is read with mci_be_i[0] at 1'b1. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### MTL_RxQ1_Debug - MTL Rx Queue 1 Debug  <sub>(§75.17.237, PDF p.3798)</sub>
- Offset: `D78h` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the debug status of various blocks related to the receive queue.

- **[29:16] PRXQ** - Number of Packets in Receive Queue. Indicates the current number of packets in the receive queue. The theoretical maximum field value is 256KB/16B = 16K packets, that is, Max_Queue_Size/Min_Packet_Size.
- **[5:4] RXQSTS** - MTL Rx Queue Fill-Level Status. Provides the status of the receive queue fill-level.
  - `00b` Rx Queue empty
  - `01b` Rx Queue fill-level below flow-control deactivate threshold
  - `10b` Rx Queue fill-level above flow-control activate threshold
  - `11b` Rx Queue full
- **[2:1] RRCSTS** - MTL Rx Queue Read Controller State. Provides the state of the receive queue read controller.
  - `00b` Idle state
  - `01b` Reading packet data
  - `10b` Reading packet status (or timestamp)
  - `11b` Flushing the packet data and status
- **[0] RWCSTS** - MTL Rx Queue Write Controller Active Status. Indicates whether the MTL receive queue write controller active status is detected. When this field is 1, it indicates that the MTL receive queue write controller is active, and it is transferring a received packet to the receive queue.
  - `0b` Not detected
  - `1b` Detected

#### MTL_RxQ1_Control - MTL Rx Queue 1 Control  <sub>(§75.17.238, PDF p.3799)</sub>
- Offset: `D7Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the receive arbitration and passing of received packets to the application.

- **[3] RXQ_FRM_ARBIT** - Receive Queue Packet Arbitration. Indicates whether the receive queue packet arbitration is enabled. When this field is 1, it indicates that the module drives the packet data to the ARI interface such that the entire packet data of currently-selected queue transmits before switching to other queue. When this field becomes 0, it indicates that the module drives the packet data to the ARI interface such that the following amount of data of currently-selected queue transmits before switching to other queue:
  - PBL amount of data (indicated by ari_qN_pbl_i[]), or • Complete data of a packet The status and the timestamp are not a part of the PBL data. Therefore, the module drives the complete status (including timestamp status) during the packet's first PBL request (in store-and-forward mode) or the last PBL request (in Threshold mode).
  - `0b` Disabled
  - `1b` Enabled
- **[2:0] RXQ_WEGT** - Receive Queue Weight. Indicates the weight assigned to the receive queue 0. Program this field with one value less than the required weight, that is reset value of 0 indicates weight of 1, value of 1 indicates weight of 2, and so on. The weight is used as the number of continuous PBL or packets requests (depending on the RXQ_FRM_ARBIT) allocated to the queue in one arbitration cycle. Note: The change in value of RXQ_WEGT takes effect only after the completion of current service round or when there is change from RAA=SP to RAA=WSP algorithm. This approach is taken so that there is smooth transition. For the RXQ_WEGT value to take effect at the start, the MTL_RxQ(#i)_Control registers must be programmed before the MTL_Operation_Mode register.

#### DMA_Mode - DMA Mode  <sub>(§75.17.239, PDF p.3801)</sub>
- Offset: `1000h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Establishes the bus operating modes for the DMA.

- **[17:16] INTM** - Interrupt Mode. Defines the interrupt mode of module. The behavior of the following outputs changes depending on these settings: sbd_perch_tx_intr_o[] (Transmit per channel interrupt) sbd_perch_rx_intr_o[] (Receive per channel interrupt) sbd_intr_o (Common interrupt) It also changes the behavior of the RI/TI bits in DMA_CH0_Status.
  - `00` sbd_perch_* are pulse signals for each TX/RX packet transfer completion events (irrespective of whether corresponding interrupts are enabled) for which IOC bits are enabled in descriptor. sbd_intr_o is also asserted when corresponding interrupts are enabled and cleared only when software clears the corresponding RI/TI status bits.
  - `01` sbd_perch_* are level signals asserted on TX/RX packet transfer completion event when corresponding interrupts are enabled and de-asserted when the software clears the corresponding RI/TI status bits. The sbd_intr_o is not asserted for these TX/RX packet transfer completion events.
  - `10` sbd_perch_* are level signals asserted on TX/RX packet transfer completion event when corresponding interrupts are enabled and de-asserted when the software clears the corresponding RI/TI status bits. However, the signal is asserted again if the same event occurred again before it was cleared. The sbd_intr_o is not asserted for these TX/RX packet transfer completion events.
  - `11` Reserved See table "Transfer Complete Interrupt Behavior" for more information.
  - `00b` See above description
  - `01b` See above description
  - `10b` See above description
  - `11b` Reserved
- **[14:12] PR** - Priority Ratio. Controls the priority ratio in weighted round-robin arbitration between the Rx DMA and Tx DMA. These fields are valid only when DMA_Mode[DA] resets. The priority ratio is Rx:Tx or Tx:Rx depending on whether DMA_Mode[TXPR] = 1 or it resets.
  - `000b` The priority ratio is 1:1
  - `001b` The priority ratio is 2:1
  - `010b` The priority ratio is 3:1
  - `011b` The priority ratio is 4:1
  - `100b` The priority ratio is 5:1
  - `101b` The priority ratio is 6:1
  - `110b` The priority ratio is 7:1
  - `111b` The priority ratio is 8:1
- **[11] TXPR** - Transmit Priority. Indicates whether the transmit priority is enabled. When this field is 1, it indicates that the Tx DMA has higher priority than the Rx DMA during arbitration for the system-side bus.
  - `0b` Disabled
  - `1b` Enabled
- **[9] mayARBC** - Is reserved for NXP internal use. This field must always be 0 unless instructed by NXP. Writing 1 to this field. cause unexpected behavior.
  - `0b` NXP reserved field disabled
  - `1b` NXP reserved field enabled up on NXP request
- **[4:2] TAA** - Transmit Arbitration Algorithm. Selects the arbitration algorithm for the transmit side when you select multiple transit DMAs.
  - `000b` Fixed priority (Channel 0 has the lowest priority and the last channel has the highest priority)
  - `001b` Weighted Strict Priority (WSP)
  - `010b` Weighted Round-Robin (WRR)
  - `011b` Reserved (for 3'b011 to 3'b111)
- **[1] DA** - DMA Tx or Rx Arbitration Scheme. Specifies the arbitration scheme between the transmit and receive paths of all channels.
  - `0` Weighted round-robin with Rx:Tx or Tx:Rx The priority between the paths is according to the priority specified in bits[14:12] and the priority weight is specified in DMA_Mode[TXPR].
  - `1` Fixed Priority The transit path has priority over the receive path when DMA_Mode[TXPR] = 1. Otherwise, the receive path has priority over the transit path.
  - `0b` Weighted Round-Robin with Rx:Tx or Tx:Rx
  - `1b` Fixed Priority
- **[0] SWR** - Software Reset. Indicates whether the software reset is enabled. When this field is 1, it indicates that the MAC and the DMA controller resets the logic and all internal registers of the DMA, MTL, and MAC. This field automatically clears after the reset operation completes in all module clock domains. A value of zero should be read in this field before reprogramming any module register. When this field is 1, it indicates that this field must read at least 4 CSR clock cycles.
NOTE: The reset operation completes only when all resets in all active clock domains de-assert. Therefore, to complete software reset, it is essential that all PHY input clocks (applicable for the selected PHY interface) are present. The time to complete the software reset operation depends on the frequency of the slowest active clock.
Access restriction apply to this field. It clears automatically. Writing 1 sets this field and writing 0 has no effect.
  - `0b` Disabled
  - `1b` Enabled

#### DMA_SysBus_Mode - DMA System Bus Mode  <sub>(§75.17.240, PDF p.3804)</sub>
- Offset: `1004h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the behavior of the AHB or AXI master. It mainly controls burst splitting and the number of outstanding requests.

- **[15] RB** - Rebuild INCRx Burst. Indicates whether the rebuild INCRx burst is enabled. When this field is 1 and the AHB master gets SPLIT, RETRY, or Early Burst Termination (EBT) response, it indicates that the AHB master interface rebuilds the pending beats of any initiated burst transfer with INCRx and SINGLE transfers. By default, the AHB master interface rebuilds pending beats of an EBT with an unspecified (INCR) burst.
  - `0b` Disabled
  - `1b` Enabled
- **[14] MB** - Mixed Burst. Indicates whether the mixed burst is enabled. When this field is 1 and DMA_SysBus_Mode[FB] is 0, it indicates that the AHB master performs an undefined bursts transfers (INCR) for burst length of 16 or more. The AHB master performs fixed burst transfers (INCRx and SINGLE), for burst length of 16 or less.
  - `0b` Disabled
  - `1b` Enabled
- **[12] AAL** - Address-Aligned Beats. Indicates whether the address-aligned beats are enabled. When this field is 1, it indicates that the EQOS-AXI or EQOS-AHB master performs address-aligned burst transfers on read and write channels.
  - `0b` Disabled
  - `1b` Enabled
- **[0] FB** - Fixed Burst Length. Indicates whether the fixed burst length is enabled. When this field is 1, it indicates that the AHB master initiates burst transfers of specified length (INCRx or SINGLE). When this field is 0, it indicates that the AHB master initiates transfers of unspecified length (INCR) or SINGLE transfers.
  - `0b` Disabled
  - `1b` Enabled

#### DMA_Interrupt_Status - DMA Interrupt Status  <sub>(§75.17.241, PDF p.3806)</sub>
- Offset: `1008h` | Width: 32 | Access: R | Reset: `0000_0000h`

The application reads this Interrupt Status register during interrupt service routine or polling to determine the interrupt status of DMA channels, MTL queues, and the MAC.

- **[17] MACIS** - MAC Interrupt Status. Indicates whether the MAC interrupt status is detected. You must read the corresponding register in the MAC to get the exact cause of the interrupt and clear its source, to reset this field to 1'b0.
  - `0b` Not detected
  - `1b` Detected
- **[16] MTLIS** - MTL Interrupt Status. Indicates whether the MTL interrupt status is detected. You must read the corresponding register in the MTL to get the exact cause of the interrupt and clear its source, to reset this field to 1'b0.
  - `0b` Not detected
  - `1b` Detected
- **[1] DC1IS** - DMA Channel 1 Interrupt Status. Indicates whether the DMA channel 1 interrupt status is detected. You must read the corresponding register in DMA channel 1 to get the exact cause of the interrupt and clear its source, to reset this field to 1'b0.
  - `0b` Not detected
  - `1b` Detected
- **[0] DC0IS** - DMA Channel 0 Interrupt Status. Indicates whether the DMA channel 0 interrupt status is detected. You must read the corresponding register in DMA channel 0 to get the exact cause of the interrupt and clear its source, to reset this field to 1'b0.
  - `0b` Not detected
  - `1b` Detected

#### DMA_Debug_Status0 - DMA Debug Status 0  <sub>(§75.17.242, PDF p.3808)</sub>
- Offset: `100Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the receive and transmit process status for DMA Channel 0-Channel 2 for debugging purpose.

- **[23:20] TPS1** - DMA Channel 1 Transmit Process State. Indicates the transmit DMA FSM state for channel 1. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or stop transmit command issued)
  - `0001b` Running (Fetching transmit transfer descriptor)
  - `0010b` Running (Waiting for status)
  - `0011b` Running (Reading data from system memory buffer and queuing it to the transmit buffer (Tx FIFO))
  - `0100b` Timestamp write state
  - `0101b` Reserved for future use
  - `0110b` Suspended (Transmit descriptor unavailable or transmit buffer underflow)
  - `0111b` Running (Closing transmit descriptor)
- **[19:16] RPS1** - DMA Channel 1 Receive Process State. Indicates the receive DMA FSM state for channel 1. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or Stop receive command issued)
  - `0001b` Running (Fetching receive transfer descriptor)
  - `0010b` Reserved for future use
  - `0011b` Running (Waiting for receive packet)
  - `0100b` Suspended (Receive descriptor unavailable)
  - `0101b` Running (Closing the receive descriptor)
  - `0110b` Timestamp write state
  - `0111b` Running (Transferring the received packet data from the receive buffer to the system memory)
- **[15:12] TPS0** - DMA Channel 0 Transmit Process State. Indicates the transmit DMA FSM state for channel 0. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or stop transmit command issued)
  - `0001b` Running (Fetching transmit transfer descriptor)
  - `0010b` Running (Waiting for status)
  - `0011b` Running (Reading data from system memory buffer and queuing it to the transmit buffer (Tx FIFO))
  - `0100b` Timestamp write state
  - `0101b` Reserved for future use
  - `0110b` Suspended (Transmit descriptor unavailable or transmit buffer underflow)
  - `0111b` Running (Closing transmit descriptor)
- **[11:8] RPS0** - DMA Channel 0 Receive Process State. Indicates the receive DMA FSM state for channel 0. The MSB of this field always returns 0. This field does not generate an interrupt.
  - `0000b` Stopped (Reset or stop receive command issued)
  - `0001b` Running (Fetching receive transfer descriptor)
  - `0010b` Reserved for future use
  - `0011b` Running (Waiting for receive packet)
  - `0100b` Suspended (Receive descriptor unavailable)
  - `0101b` Running (Closing the receive descriptor)
  - `0110b` Timestamp write state
  - `0111b` Running (Transferring the received packet data from the receive buffer to the system memory)
- **[0] AXWHSTS** - AHB Master Status. Indicates whether the AXI master write channel or AHB master status is detected. When this field is 1, it indicates that the AHB master FSMs are in the non-idle state.
  - `0b` Not detected
  - `1b` detected

#### DMA_CH0_Control - DMA Channel 0 Control  <sub>(§75.17.245, PDF p.3813)</sub>
- Offset: `1100h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Specifies the MSS value for segmentation, length to skip between two descriptors, and also the features such as header splitting and 8xPBL mode.

- **[20:18] DSL** - Descriptor Skip Length. Specifies the Word, Dword, or Lword number (depending on the 32-bit, 64-bit, or 128-bit bus) to skip between two unchained descriptors. The address skipping starts from the end of the current descriptor to the start of the next descriptor. The DMA assumes the descriptor table as contiguous, when the DSL value is equal to zero.
- **[16] PBLx8** - 8xPBL mode. Indicates whether 8xPBL mode is enabled. When this field is 1, it indicates that the PBL value programmed in Bits[21:16] in DMA_CH(#i)_Tx_Control and Bits[21:16] in DMA_CH(#i)_Rx_Control is multiplied by eight times. Therefore, the DMA transfers the data in 8, 16, 32, 64, 128, and 256 beats depending on the PBL value.
  - `0b` Disabled
  - `1b` Enabled

#### DMA_CH0_Tx_Control - DMA Channel Tx Control  <sub>(§75.17.246, PDF p.3815)</sub>
- Offset: `1104h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the transmit features such as PBL, TCP segmentation, and transmit channel weights.

- **[28] EDSE** - Enhanced Descriptor Enable. Indicates whether an enhanced descriptor is enabled. When this field is 1, it indicates that the corresponding channel uses 32 bytes enhanced descriptors for both normal and context descriptors. When this field becomes 0, it indicates that the corresponding channel uses the 16 bytes descriptors.
  - `0b` Disabled
  - `1b` Enabled
- **[22] ETIC** - Early Transmit Interrupt Control. Indicates whether an early transmit interrupt is enabled. When this field is 1, it indicates that an early transmit interrupt (ETI) status = 1 after the data transfer from buffers of a transmit descriptor completes in which IOC bit (TDES2[31]) = 1. When this field becomes 1, it indicates that ETI = 1 only after a complete packet transfers to the MTL TX FIFO memory.
  - `0b` Disabled
  - `1b` Enabled
- **[21:16] TxPBL** - Transmit Programmable Burst Length. Indicates the maximum number of beats to transfer in one DMA block data transfer. DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of these values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. Perform these steps to transfer more than 32 beats: 1. Set DMA_CH0_Control[PBLx8]. 2. Set the TxPBL.
NOTE: The maximum value of TxPBL must be less than or equal to half the transit queue size (TQS field of MTL_TxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the transit queue has space to store at least another TxPBL worth of data while the MTL Tx queue controller transfers data to MAC. For example, in 64-bit data width configurations the total locations in transit queue of size 512 bytes is 64. You must program TxPBL and 8xPBL to less than or equal to 32.
- **[4] OSF** - Operate on Second Packet. Indicates whether the operation on second packet is enabled. When this field is 1, it instructs DMA to process the second packet of the transmit data even before you receive the status for the first packet.
  - `0b` Disabled
  - `1b` Enabled
- **[3:1] TCW** - Transmit Channel Weight. Indicates the weight assigned to the corresponding transmit channel. When reset completes, this field is 0 for all the channels by default, which results in equal weights to all channels.
- **[0] ST** - Start or Stop Transmission Command. Indicates whether to start or stop the transmission command. When this field is 1, it indicates that the transmission is in the running state. DMA checks the transmit list at the current position for a packet to be transmitted. DMA tries to acquire descriptor from either of these positions:
  - The current position in the list. This is the base address of the transmit list to which DMA_CH0_TxDesc_List_Address sets. • The position at which the transmission was previously stopped. The transmission enters the suspended state and DMA_CH0_Status[TBU] = 1, if DMA does not own the current descriptor. The start transmission command is effective only when the transmission stops. If the command is issued before setting DMA_CH0_TxDesc_List_Address, you cannot predict the DMA behavior. When this field becomes 0, it indicates that the transmission process is placed in the stopped state when the transmission of the current packet completes . The next descriptor position in the transmit list is saved, and it becomes the current position when you restart the transmission. To change the list address, you must program DMA_CH0_TxDesc_List_Address with a new value when this field becomes 0.You can consider the new value when this field is 1 again. The stop transmission command is effective only when the transmission of the current packet completes or the transmission is in the suspended state.
  - `0b` Stop
  - `1b` Start

#### DMA_CH0_Rx_Control - DMA Channel Rx Control  <sub>(§75.17.247, PDF p.3817)</sub>
- Offset: `1108h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the receive features such as PBL, buffer size, and extended status.

- **[31] RPF** - Rx Packet Flush. Indicates whether the receive packet flush is enabled. When this field is 1, it indicates that the module automatically flushes the packet from the receive queues destined to this DMA receive channel, when it stops. When this field remains 1 and the software driver re-starts DMA, the packets residing in the receive queues that were received when this RxDMA stops and flushes out. The packets that MAC receives after the RxDMA re-starts, route to the RxDMA. The flushing takes place on the read side of the receive queue. When this field is 0, it indicates that the module do not flush the packet in the receive queue destined to this RxDMA channel when it is in STOP state. This may cause head-of-line blocking in the corresponding receive queue.
NOTE: The packet flow from a receive DMA channel to the application by writing 1 to this field stops, only when there is one-to-one mapping of receive queue to receive DMA channels. In Dynamic mapping mode, writing 1 to this field in any DMA_CH(#i)_Rx_Control register might flush packets from an unintended receive queues which are destined to the stopped receive DMA channel.
  - `0b` Disabled
  - `1b` Enabled
- **[22] ERIC** - Early Receive Interrupt Control. Indicates whether an early receive interrupt is enabled. When this field is 1, it indicates that the early receive interrupt (ERI) status sets after every burst transfer of data from the Rx DMA to the buffer completes. When this field becomes 0, it indicates that ERI sets only after a complete buffer is filled by the RxDMA.
  - `0b` Disabled
  - `1b` Enabled
- **[21:16] RxPBL** - Receive Programmable Burst Length. Indicates the maximum number of beats to be transferred in one DMA block data transfer. DMA always attempts max burst as specified in PBL every time it starts a burst transfer on the application bus. You can program PBL with any of these values: 1, 2, 4, 8, 16, or 32. Any other value results in undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Set DMA_CH0_Control[PBLx8]. 2. Set the RxPBL.
NOTE: The maximum value of RxPBL must be less than or equal to half the receive queue size (RQS field of MTL_RxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the receive queue has space to store at least another Rx PBL worth of data while the receive DMA transfers a block of data. For example, in 64-bit data width configurations the total locations in receive queue of size 512 bytes is 64. You must program RxPBL and 8xPBL to less than or equal to 32.
- **[14:3] RBSZ_13_y** - Receive Buffer size High. RBSZ[13:0] splits into two fields, higher field is RBSZ_13_y and lower field is RBSZ_x_0. RBSZ[13:0] field indicates the receive buffers size specified in bytes. The maximum buffer size is limited to 16K bytes. The buffer size is applicable to payload buffers when split headers are enabled.
NOTE: The buffer size must be a multiple of 4, 8, or 16 depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). This is required even if the buffer address pointer value is not aligned with data bus width. Hence the lower RBSZ_x_0 fields are read-only and the value is considered as all-zero. Thus RBSZ_13_y field indicates the buffer size in terms of locations (with the width same as bus-width).
- **[2:1] RBSZ_x_0** - Receive Buffer size Low. RBSZ[13:0] splits into two fields RBSZ_13_y and RBSZ_x_0. The RBSZ_x_0 is the lower field whose width is based on data bus width of the configuration. The field width is of 2, 3, or 4 bits for 32-bit, 64-bit, or 128-bit data bus width respectively. This field is read-only (RO).
- **[0] SR** - Start or Stop Receive. Indicates whether to start or stop receive. When this field is 1, it indicates that the DMA tries to acquire the descriptor from the receive list and processes the incoming packets. DMA tries to acquire descriptor from either of these positions:
  - The current position in the list. This is the address which DMA_CH0_RxDesc_List_Address sets. • The position at which the receive process was previously stopped. If DMA does not own the current descriptor, the reception is suspended and DMA_CH0_Status[RBU] = 1. The start receive command is effective only when the reception stops. If the command is issued before setting DMA_CH0_RxDesc_List_Address, the DMA behavior is unpredictable. When this field becomes 0, it indicates that the receive DMA operation stops after the transfer of the current packet. The next descriptor position in the receive list is saved, and it becomes the current position after the receive process restarts. The stop receive command is effective only when the receive process is in the running (waiting for receive packet) or suspended state.
  - `0b` Stop
  - `1b` Start

#### DMA_CH0_TxDesc_List_Address - DMA Channel 0 Tx Descriptor List Address  <sub>(§75.17.248, PDF p.3820)</sub>
- Offset: `1114h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_List_ 1114h ; Address

Specifies DMA to the start of transmit descriptor list. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). DMA internally converts it to bus width aligned address by making the corresponding LSB low. You can write to this register only when the transit DMA stops, that is, DMA_CH0_Tx_Control[ST] = 0. When stopped, write this register with a new descriptor list address. When DMA_CH0_Tx_Control[ST] = 1, DMA uses the newly-programmed descriptor base address. If this register does not change when DMA_CH0_Tx_Control[ST] = 0, DMA uses the descriptor address where it was stopped earlier.

- **[31:2] TDESLA** - Start of Transmit List. Contains the base address of the first descriptor in the transmit descriptor list. DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH0_RxDesc_List_Address - DMA Channel 0 Rx Descriptor List Address  <sub>(§75.17.249, PDF p.3821)</sub>
- Offset: `111Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_RxDesc_List | 111Ch ; _Address

Specifies DMA to the start of receive descriptor list. The descriptor lists reside in the physical memory space of the application and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). DMA internally converts it to bus width aligned address by making the corresponding LS bits low. You can write to this register only when reception stops. When stopped, write this register before the receive start command is given. You can write to this register only when Rx DMA stops, that is, DMA_CH0_Rx_Control[SR] = 0. When stopped, write this register with a new descriptor list address. When DMA_CH0_Rx_Control[SR] = 1, it indicates that DMA takes the newly programmed descriptor base address.

- **[31:2] RDESLA** - Start of Receive List. Contains the base address of the first descriptor in the receive descriptor list. DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally takes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH0_TxDesc_Tail_Pointer - DMA Channel 0 Tx Descriptor Tail Pointer  <sub>(§75.17.250, PDF p.3822)</sub>
- Offset: `1120h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_Tail_ 1120h ; Pointer

Points to an offset from the base and indicates the location of the last valid descriptor.

- **[31:2] TDTP** - Transmit Descriptor Tail Pointer. Contains the tail pointer for the transit descriptor ring. You must write the tail pointer to add more descriptors to the transit channel. The hardware tries to transmit all packets to the descriptors referenced between the head and the tail pointer registers. The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH0_RxDesc_Tail_Pointer - DMA Channel 0 Rx Descriptor List Pointer  <sub>(§75.17.251, PDF p.3823)</sub>
- Offset: `1128h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_RxDesc_Tail | 1128h ; _Pointer

Specifies an offset from the base and indicates the location of the last valid descriptor.

- **[31:2] RDTP** - Receive Descriptor Tail Pointer. Contains the tail pointer for the receive descriptor ring. You must write the tail pointer to add more descriptors to the receive channel. The hardware tries to write all received packets to the descriptors referenced between the head and the tail pointer registers. The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH0_TxDesc_Ring_Length - DMA Channel 0 Tx Descriptor Ring Length  <sub>(§75.17.252, PDF p.3824)</sub>
- Offset: `112Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_TxDesc_Ring 112Ch ; _Length

Contains the length of the transmit descriptor ring.

- **[9:0] TDRL** - Transmit Descriptor Ring Length. Sets the maximum number of transmit descriptors in the circular descriptor ring. The maximum number of descriptors are limited to 1K descriptors. NXP recommends a minimum ring descriptor length of 4. For example, you can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. Program this field to a value of 0x9, if you want to have 10 descriptors.

#### DMA_CH0_RxDesc_Ring_Length - DMA Channel 0 Rx Descriptor Ring Length  <sub>(§75.17.253, PDF p.3825)</sub>
- Offset: `1130h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_RxDesc_Rin | 1130h ; g_Length

Contains the length of the receive descriptor circular ring.

- **[9:0] RDRL** - Receive Descriptor Ring Length. Sets the maximum number of receive descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1K descriptors. For example, you can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. Program this field to a value of 0x9, if you want to have 10 descriptors.

#### DMA_CH0_Interrupt_Enable - DMA Channel 0 Interrupt Enable  <sub>(§75.17.254, PDF p.3826)</sub>
- Offset: `1134h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_Interrupt_Ena 1134h ; ble

Enables the interrupts which the status register report.

- **[15] NIE** - Normal Interrupt Summary Enable. Enables or disables the normal interrupt summary. When this field is 1, it enables the normal interrupt summary. This field also enables the following interrupts in DMA_CH0_Status: -Bit 0 - Transmit interrupt Bit 2 - Transmit buffer unavailable Bit 6 - Receive interrupt Bit 11 - Early receive interrupt When this field becomes 0, it disables the normal interrupt summary.
  - `0b` Disable
  - `1b` Enable
- **[14] AIE** - Abnormal Interrupt Summary Enable. Enables or disables the abnormal interrupt summary. When this field is 1, it enables the abnormal interrupt summary. This field also enables the following interrupts in DMA_CH0_Status: Bit 1 - Transmit process stopped Bit 7 - Rx buffer unavailable Bit 8 - Receive process stopped Bit 9 - Receive watchdog timeout Bit 10 - Early transmit interrupt Bit 12 - Fatal bus error Bit 13 - Context descriptor error
When this field becomes 0, it disables the abnormal interrupt summary.
  - `0b` Disable
  - `1b` Enable
- **[13] CDEE** - Context Descriptor Error Enable. Enables or disables the context descriptor error. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the descriptor error interrupt. When this field becomes 0, it disables the descriptor error interrupt.
  - `0b` Disable
  - `1b` Enable
- **[12] FBEE** - Fatal Bus Error Enable. Enables or disables the fatal bus error. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the fatal bus error interrupt. When this field becomes 0, it disables the fatal bus error interrupt.
  - `0b` Disable
  - `1b` Enable
- **[11] ERIE** - Early Receive Interrupt Enable. Enables or disables the early receive interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the early receive interrupt. When this field becomes 0, it disables the early receive interrupt.
  - `0b` Disable
  - `1b` Enable
- **[10] ETIE** - Early Transmit Interrupt Enable. Enables or disables the early transmit interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the early transmit interrupt. When this field becomes 0, it disables the early transmit interrupt.
  - `0b` Disable
  - `1b` Enable
- **[9] RWTE** - Receive Watchdog Timeout Enable. Enables or disables the receive watchdog timeout. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the receive watchdog timeout interrupt. When this field becomes 0, it disables the receive watchdog timeout interrupt.
  - `0b` Disable
  - `1b` Enable
- **[8] RSE** - Receive Stopped Enable. Enables or disables the receive stopped interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the receive stopped interrupt. When this field becomes 0, it disables the receive stopped interrupt.
  - `0b` Disable
  - `1b` Enable
- **[7] RBUE** - Receive Buffer Unavailable Enable. Enables or disables the receive buffer unavailable interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the receive buffer unavailable interrupt. When this field becomes 0, it disables the receive buffer unavailable interrupt.
  - `0b` Disable
  - `1b` Enable
- **[6] RIE** - Receive Interrupt Enable. Enables or disables the receive interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the receive interrupt. When this field becomes 0, it disables the receive interrupt.
  - `0b` Disable
  - `1b` Enable
- **[2] TBUE** - Transmit Buffer Unavailable Enable. Enables or disables the transmit buffer unavailable interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the transmit buffer unavailable interrupt. When this field becomes 0, it disables the transmit buffer unavailable interrupt.
  - `0b` Disable
  - `1b` Enable
- **[1] TXSE** - Transmit Stopped Enable. Enables or disables the transmit stopped interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the transmission stopped interrupt. When this field becomes 0, it disables the transmission stopped interrupt.
  - `0b` Disable
  - `1b` Enable
- **[0] TIE** - Transmit Interrupt Enable. Enables or disables the transmit interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the transmit interrupt. When this field becomes 0, it disables the transmit interrupt.
  - `0b` Disable
  - `1b` Enable

#### DMA_CH0_Rx_Interrupt_Watchdog_Timer - DMA Channel 0 Rx Interrupt Watchdog Timer  <sub>(§75.17.255, PDF p.3830)</sub>
- Offset: `1138h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH0_Rx_Interrupt_ 1138h ; Watchdog_Timer

Indicates the watchdog timeout for receive interrupt (RI) from DMA. When you write this register with a non-zero value, it enables the watchdog timer for the RI bit of the DMA_CHi_Status register.

- **[17:16] RWTU** - Receive Interrupt Watchdog Timer Count Units. Indicates the system clock cycles number corresponding to one unit in DMA_CH0_Rx_Interrupt_Watchdog_Timer[RWT].
2'b00 - 256 2'b01 - 512 2'b10 - 1024 2'b11 - 2048 For example, when DMA_CH0_Rx_Interrupt_Watchdog_Timer[RWT] = 2 and DMA_CH0_Rx_Interrupt_Watchdog_Timer[RWTU] = 1, the watchdog timer sets for 2*512=1024 system clock cycles.
- **[7:0] RWT** - Receive Interrupt Watchdog Timer Count. Indicates the number of system clock cycles, multiplied by factor which DMA_CH0_Rx_Interrupt_Watchdog_Timer[RWTU] indicates, for which you set the watchdog timer. The watchdog timer triggers with the programmed value after the receive DMA completes the packet transfer for which the RI bit is not set in the DMA_CH(#i)_Status register, because of the setting of interrupt enable bit in the corresponding descriptor RDES3[30]. When the watchdog timer runs out, it indicates that the RI bit is 1 and the timer stops. The watchdog timer resets when the RI bit is 1 because of automatic setting of RI per the interrupt enable bit RDES3[30] of any received packet.

#### DMA_CH0_Slot_Function_Control_Status - DMA Channel 0 Slot Function Control Status  <sub>(§75.17.256, PDF p.3831)</sub>
- Offset: `113Ch` | Width: 32 | Access: RW | Reset: `0000_07C0h`
- Offset table: DMA_CH0_Slot_Functio | 113Ch ; n_Control_Status

Contains the control bits for slot function and the status for transmit path.

- **[19:16] RSN** - Reference Slot Number. Provides the current value of the reference slot number in DMA. It is used for slot comparison.
- **[15:4] SIV** - Slot Interval Value. Controls the period of the slot interval in which the TxDMA fetches the scheduled packets. A value of 0 specifies the slot interval of 1 us while the maximum value 4095 specifies the slot interval of 4096 us. The default or reset value is 0x07C which corresponds to slot interval of 125 us
- **[1] ASC** - Advance Slot Check. Indicates whether the advance slot check is enabled. When this field is 1, it enables DMA to fetch the data from the buffer when the slot number (SLOTNUM) programmed in the transit descriptor is either: Equal to the reference slot number given in DMA_CH0_Slot_Function_Control_Status[RSN], or Ahead of the reference slot number by up to two slots. This field is applicable only when DMA_CH0_Slot_Function_Control_Status[ESC] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[0] ESC** - Enable Slot Comparison. Indicates whether the slot comparison is enabled.
When this field is 1, it enables the checking of the slot numbers programmed in the transit descriptor with the current reference given in DMA_CH0_Slot_Function_Control_Status[RSN]. DMA fetches the data from the corresponding buffer only when the slot number is either:
  - Equal to the reference slot number, or • Ahead of the reference slot number by one slot. When this field becomes 0, it disables the checking of the slot numbers. DMA fetches the data immediately after you process the descriptor.
NOTE: You must not enable the UFO (UDP Fragmentation over IPv4)/TSO/USO along with TBS/AVB slot number check. The UFO/TSO/USO involves multiple packets/segments/ fragments transmission for single packet received from application and the slot number check are applicable for fetching only first segment/fragment. As a result it might be difficult for you to specify slot number for subsequent packets.
  - `0b` Disabled
  - `1b` Enabled

- **DMA_CH0_Current_App_TxDesc** @`1144h` (§75.17.257, p.3833) DMA Channel 0 Current Application Transmit Descriptor - [31:0] `CURTDESAPTR`: Indicates that DMA updates this pointer during the transit operation. This pointer clears when reset.
- **DMA_CH0_Current_App_RxDesc** @`114Ch` (§75.17.258, p.3834) DMA Channel 0 Current Application Receive Descriptor - [31:0] `CURRDESAPTR`: Indicates that the DMA updates this pointer during the receive operation. This pointer clears when reset.
- **DMA_CH0_Current_App_TxBuffer** @`1154h` (§75.17.259, p.3835) DMA Channel 0 Current Application Transmit Descriptor - [31:0] `CURTBUFAPTR`: Indicates that DMA updates this pointer during the transit operation. This pointer clears when reset.
- **DMA_CH0_Current_App_RxBuffer** @`115Ch` (§75.17.260, p.3835) DMA Channel 0 Current Application Receive Buffer - [31:0] `CURRBUFAPTR`: Indicates that DMA updates this pointer during the receive operation. This pointer clears when reset.
#### DMA_CH0_Status - DMA Channel 0 Status  <sub>(§75.17.261, PDF p.3836)</sub>
- Offset: `1160h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Indicates that the software driver (application) reads the status register during an interrupt service routine or polling to determine the DMA status.

NOTE The number of DMA_CH(#i)_Status register in the configuration is the higher of number of receive DMA channels and transit DMA channels.

- **[21:19] REB** - Rx DMA Error Bits. Indicates the type of error that causes a bus error. For example, error response on the AHB or AXI interface. Bit 21 1'b1 - Error during data transfer by Rx DMA 1'b0 - No Error during data transfer by Rx DMA Bit 20 1'b1 - Error during descriptor access 1'b0 - Error during data buffer access Bit 19 1'b1 - Error during read transfer 1'b0 - Error during write transfer This field is valid only when DMA_CH0_Status[FBE] = 1. This field does not generate an interrupt.
- **[18:16] TEB** - Tx DMA Error Bits. Indicates the type of error that causes a bus error. For example, error response on the AHB or AXI interface. Bit 18 1'b1 - Error during data transfer by Tx DMA 1'b0 - No Error during data transfer by Tx DMA Bit 17 1'b1 - Error during descriptor access 1'b0 - Error during data buffer access
Bit 16 1'b1 - Error during read transfer 1'b0 - Error during write transfer This field is valid only when DMA_CH0_Status[FBE] = 1. This field does not generate an interrupt.
- **[15] NIS** - Normal Interrupt Summary. Indicates whether the normal interrupt summary status is detected. This field is the logical OR of the following bits when you enables the corresponding interrupt bits in DMA_CH0_Interrupt_Enable: Bit 0 - Transmit interrupt Bit 2 - Transmit buffer unavailable Bit 6 - Receive interrupt Bit 11 - Early receive interrupt Only unmasked bits (interrupts for which interrupt enable sets in DMA_CH0_Interrupt_Enable) affect this field. This is a sticky bit. You must clear this field by writing 1 to it each time a corresponding field which sets this field clears. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[14] AIS** - Abnormal Interrupt Summary. Indicates whether an abnormal interrupt summary status is detected. This field is the logical OR of the following bits when you enables the corresponding interrupt bits in DMA_CH0_Interrupt_Enable: Bit 1 - Transmit process stopped Bit 7 - Receive buffer unavailable Bit 8 - Receive process stopped Bit 10 - Early transmit interrupt Bit 12 - Fatal bus error Bit 13 - Context descriptor error Only unmasked bits affect this field. This is a sticky bit. You must clear this field by writing 1 to it each time a corresponding field, which sets this field, clears. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[13] CDE** - Context Descriptor Error. Indicates whether the context descriptor error status is detected. This field indicates that the DMA Tx/Rx engine receives a descriptor error, which indicates an invalid context in the middle of packet flow ( intermediate descriptor) or all one's descriptor in transit case and on receive side it indicates DMA has read a descriptor with either of the buffer address as ones which is considered to be invalid. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[12] FBE** - Fatal Bus Error. Indicates whether the fatal bus error status is detected. This field indicates that a bus error occurred (as described in the EB field). When this field is 1, it indicates that the corresponding DMA channel engine disables all bus accesses. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[11] ERI** - Early Receive Interrupt. Indicates whether an early receive interrupt status is detected. When this field is 1, it indicates that the RxDMA completes the packet data transfer to the memory. In configs supporting ERIC, this field is 1 only after the receive DMA fills a complete receive buffer with packet data, when DMA_CH0_Rx_Control[ERIC] = 0. This field is 1 after every burst transfer of data from the receive DMA to the buffer, when DMA_CH0_Rx_Control[ERIC] = 1. Writing 1 to RI field automatically clears this field. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[10] ETI** - Early Transmit Interrupt. Indicates whether an early transmit interrupt status is detected. When this field is 1, it indicates that the TxDMA completes the packet data transfer to the MTL TXFIFO memory.
In configs supporting ERIC: this field is 1 only after the transit DMA transfers a complete packet to MTL, when DMA_CH0_Tx_Control[ETIC] = 0. This field is 1 after packet data transfers from buffer completes (partial) in the transmit descriptor in which IOC = 1, when DMA_CH0_Tx_Control[ETIC] = 1. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[9] RWT** - Receive Watchdog Timeout. Indicates whether the receive watchdog timeout status is detected. Asserts when you receives a packet with length greater than 2,048 bytes (10,240 bytes when Jumbo Packet mode is enabled).
  - `0b` Not detected
  - `1b` Detected
- **[8] RPS** - Receive Process Stopped. Indicates whether the receive process stopped status is detected. Asserts when the receive process enters the stopped state. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[7] RBU** - Receive Buffer Unavailable. Indicates whether the receive buffer unavailable status is detected. This field indicates that the application owns the next descriptor in the receive list, and DMA cannot acquire it. The receive process is suspended. To resume processing receive descriptors, the application must change the ownership of the descriptor and issue a receive poll demand command. If this command is not issued, the receive process resumes when you receive the next recognized incoming packet. In ring mode, the application must advance the receive descriptor tail pointer register of a channel. This field is 1 only when DMA owns the previous receive descriptor. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[6] RI** - Receive Interrupt. Indicates that the receive interrupt status is detected.
This field indicates that the packet reception is complete. When packet reception completes, bit 31 of RDES3 resets in the last descriptor, and you can update the specific packet status information in the descriptor. The reception remains in the running state. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[2] TBU** - Transmit Buffer Unavailable. Indicates whether the transmit buffer unavailable status is detected. This field indicates that the application owns the next descriptor in the transmit list, and the DMA cannot acquire it. Transmission is suspended. DMA_Debug_Status0[TPS0] explains the transmit process state transitions. To resume processing the transmit descriptors, the application must perform these steps: 1. Change the ownership of the descriptor by writing 1 to bit 31 of TDES3. 2. Issue a transmit poll demand command. For Ring mode, the application must advance the transmit descriptor tail pointer register of a channel. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[1] TPS** - Transmit Process Stopped. Indicates whether the transmit process stopped status is detected. This field is 1 when the transmission stops. Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[0] TI** - Transmit Interrupt. Indicates whether the transmit interrupt status is detected. This field indicates that the packet transmission is complete. When transmission completes, Bit 31 of TDES3 resets in the last descriptor, and you can update the specific packet status information in the descriptor.
Access restriction apply to this field. It automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected

#### DMA_CH0_Miss_Frame_Cnt - DMA Channel 0 Miss Frame Counter  <sub>(§75.17.262, PDF p.3842)</sub>
- Offset: `1164h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH0_Miss_Frame_ 1164h ; Cnt

Indicates the number of packet counter that DMA drops either due to bus error or due to programming RPF field in DMA_CH$ {i}_Rx_Control register.

- **[15] MFCO** - Overflow status of the MFC Counter. Indicates whether the miss frame counter overflow has occurred. When this field is 1, it indicates that the MFC counter does not increment further. This field is 0 when this register is read.
Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not occurred
  - `1b` Occurred
- **[10:0] MFC** - Dropped Packet Counters. Indicates the number of packet counters that DMA drops either because of bus error or because of programing RPF field in DMA_CH${i}_Rx_Control register. This field is 0 when this register is read. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### DMA_CH0_RX_ERI_Cnt - DMA Channel 0 Rx ERI Count  <sub>(§75.17.264, PDF p.3844)</sub>
- Offset: `116Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the count of the number of times ERI is asserted.

- **[11:0] ECNT** - ERI Counter. Indicates that when ERIC bit of DMA_CH(#i)_RX_Control register is 1, this counter increments for burst transfer which the receive DMA completes from the start of packet transfer. This field becomes 0 at the start of new packet.

#### DMA_CH1_Control - DMA Channel 1 Control  <sub>(§75.17.265, PDF p.3845)</sub>
- Offset: `1180h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Specifies the MSS value for segmentation, length to skip between two descriptors, and also the features such as header splitting and 8xPBL mode.

- **[20:18] DSL** - Descriptor Skip Length. Specifies the Word, Dword, or Lword number (depending on the 32-bit, 64-bit, or 128-bit bus) to skip between two unchained descriptors. The address skipping starts from the end of the current descriptor to the start of the next descriptor. When this field is 0, it indicates that DMA takes the descriptor table as contiguous.
- **[16] PBLx8** - 8xPBL mode. Indicates whether the 8xPBL mode is enabled. When this field is 1, it indicates that you must program the PBL value in Bits[21:16] in DMA_CH(#i)_Tx_Control and Bits[21:16] in DMA_CH(#i)_Rx_Control and multiply it eight times. Therefore, DMA transfers the data in 8, 16, 32, 64, 128, and 256 beats depending on the PBL value.
  - `0b` Disabled
  - `1b` Enabled

#### DMA_CH1_Tx_Control - DMA Channel 1 Tx Control  <sub>(§75.17.266, PDF p.3846)</sub>
- Offset: `1184h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the transmit features such as PBL, TCP segmentation, and transmit channel weights.

- **[28] EDSE** - Enhanced Descriptor Enable. Indicates whether an enhanced descriptor is enabled. When this field is 1, it indicates that the corresponding channel uses enhanced descriptors that are 32 Bytes for both normal and context descriptors. When this field becomes 0, it indicates that the corresponding channel uses the descriptors that are 16 Bytes.
  - `0b` Disabled
  - `1b` Enabled
- **[22] ETIC** - Early Transmit Interrupt Control. Indicates whether an early transmit interrupt is enabled. When this field is 1, it indicates that an early transmit interrupt (ETI) status sets after the data transfer completes from buffers of a transmit descriptor in which IOC bit (TDES2[31]) sets. When this field becomes 0, it indicates that the ETI sets only after a complete packet transfers to the MTL TX FIFO memory.
  - `0b` Disabled
  - `1b` Enabled
- **[21:16] TxPBL** - Transmit Programmable Burst Length. Indicates the maximum number of beats to transfer in one DMA block data. DMA always attempts max burst as specified in PBL each time it starts a burst transfer on the application bus. You can program PBL with any of these values: 1, 2, 4, 8, 16, or 32. Any other value results in an undefined behavior. To transfer more than 32 beats, perform the following steps: 1. Write 1 to DMA_CH0_Control[PBLx8]. 2. Write 1 to this field.
NOTE: The maximum value of this field must be less than or equal to half the transit queue size (TQS field of MTL_TxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the transit queue has space to store at least another Tx PBL worth of data while the MTL Tx Queue controller transfers data to MAC. For example, in 64-bit data width configurations the total locations in transit queue of size 512 bytes is 64. You must program TxPBL and 8xPBL to less than or equal to 32.
- **[4] OSF** - Operate on Second Packet. Indicates whether an operation on second packet is enabled. When this field is 1, it instructs DMA to process the second packet of the transmit data even before the first packet status is obtained.
  - `0b` Disabled
  - `1b` Enabled
- **[3:1] TCW** - Transmit Channel Weight. Indicates the weight assigned to the corresponding transmit channel. When reset completes, this field becomes 0 for all channels by default, resulting in equal weights to all channels.
- **[0] ST** - Start or Stop Transmission Command. Indicates whether to start or stop transmission command. When this field is 1, it indicates that the transmission is placed in the running state. DMA checks the transmit list at the current position to transmit a packet.
DMA tries to acquire descriptor from either of the following positions:
  - The current position in the list. This is the base address of the transmit list which DMA_CH0_TxDesc_List_Address sets. • The position at which the transmission was previously stopped If DMA does not own the current descriptor, the transmission enters the suspended state and DMA_CH0_Status[TBU] = 1. The start transmission command is effective only when the transmission stops. If you issue the command before writing 1 to DMA_CH0_TxDesc_List_Address, then DMA behavior is unpredictable. When this field becomes 0, it indicates that the transmission process is placed in the stopped state after the transmission of the current packet completes. The next descriptor position in the transmit list is saved, and it becomes the current position when the transmission restarts. To change the list address, you must program DMA_CH0_TxDesc_List_Address with a new value when this field becomes 0. The new value is considered when this field is 1 again. The stop transmission command is effective only when the transmission of the current packet completes or the transmission is in the suspended state.
  - `0b` Stop
  - `1b` Start

#### DMA_CH1_Rx_Control - DMA Channel 1 Rx Control  <sub>(§75.17.267, PDF p.3849)</sub>
- Offset: `1188h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Controls the receive features such as PBL, buffer size, and extended status.

- **[31] RPF** - Rx Packet Flush. Indicates whether the receive packet flush is enabled. When this field is 1, it indicates that the module automatically flushes the packet from the receive queues destined to this DMA receive channel, when it stops. When this field remains 1 and the software driver re-starts DMA, the packets residing in the receive queues that were received when this RxDMA was stopped, flushes out. Route the packets to the RxDMA that the MAC receives after the RxDMA re-starts. The flushing takes place on the read side of the receive queue. When this field is 0, it indicates that the module do not flush the packet in the receive queue destined to this RxDMA channel when it is in stop state. This might in turn cause head-of-line blocking in the corresponding RxQueue.
NOTE: The stopping of packet flow from a Rx DMA Channel to the application by writing 1 to this field works only when there is one-to-one mapping of receive queue to the receive DMA channels. In Dynamic mapping mode, writing 1 to this field in any DMA_CH(#i)_Rx_Control register might flush packets from unintended receive queues which are destined to the stopped Rx DMA Channel.
  - `0b` Disabled
  - `1b` Enabled
- **[22] ERIC** - Early Receive Interrupt Control. Indicates whether an early receive interrupt control status is enabled. When this field is 1, it indicates that an early receive interrupt (ERI) status sets after every burst transfer of data from the receive DMA to the buffer completes. When this field becomes 0, it indicates that ERI sets only after the RxDMA fills the complete buffer is filled.
  - `0b` Disabled
  - `1b` Enabled
- **[21:16] RxPBL** - Receive Programmable Burst Length. Indicates the maximum number of beats to transfer in one DMA block data. DMA always attempts max burst as specified in PBL, each time it starts a burst transfer on the application bus. You can program PBL with any of the following values: 1, 2, 4, 8, 16, or 32. Any other value results in an undefined behavior. To transfer more than 32 beats, perform the following steps:
1. Write 1 to DMA_CH0_Control[PBLx8]. 2. Write 1 to RxPBL.
NOTE: The maximum value of RxPBL must be less than or equal to half the receive queue size (RQS field of MTL_RxQ(#i)_Operation_Mode register) in terms of beats. This is required so that the receive queue has space to store at least another Rx PBL worth of data when the receive DMA transfers a block of data. For example, in 64-bit data width configurations the total locations in receive queue of size 512 bytes is 64, so you must program RxPBL and 8xPBL to less than or equal to 32.
- **[14:3] RBSZ_13_y** - Receive Buffer size High. Indicates that RBSZ[13:0] splits into two fields higher RBSZ_13_y and lower RBSZ_x_0. RBSZ[13:0] field indicates the size of the receive buffers specified in bytes. The maximum buffer size is limited to 16K bytes. The buffer size is applicable to payload buffers when you enable split headers.
NOTE: The buffer size must be a multiple of 4, 8, or 16 depending on the data bus widths (32-bit, 64-bit, or 128-bit respectively). This is required even if the value of buffer address pointer is not aligned to data bus width. Hence the lower RBSZ_x_0 bits are read-only and the value is considered as all-zero. Thus RBSZ_13_y indicates the buffer size in terms of locations (with the width same as bus-width).
- **[2:1] RBSZ_x_0** - Receive Buffer size Low. Indicates that RBSZ[13:0] splits into two fields RBSZ_13_y and RBSZ_x_0. RBSZ_x_0 is the lower field whose width is based on data bus width of the configuration. This field width is of 2, 3, or 4 bits for 32-bit, 64-bit, or 128-bit data bus width respectively. This field is read-only (RO).
- **[0] SR** - Start or Stop Receive. Indicates whether to start or stop receive. When this field is 1, it indicates that DMA tries to acquire the descriptor from the receive list and processes the incoming packets. DMA tries to acquire descriptor from either of the following positions:
  - The current position in the list. This is the address that DMA_CH0_RxDesc_List_Address sets. • The position at which the receive process was previously stopped If DMA does not own the current descriptor, the reception suspends and DMA_CH0_Status[RBU] = 1. The start receive command is effective only when the reception stops. If the command is issued before writing 1 to DMA_CH0_RxDesc_List_Address, DMA behavior is unpredictable.
When this field becomes 0, it indicates that the receive DMA operation stops after the transfer of the current packet. The next descriptor position in the receive list is saved, and it becomes the current position after the receive process restarts. The stop receive command is effective only when the receive process is in the running (waiting for Rx packet) or suspended state.
  - `0b` Stop
  - `1b` Start

#### DMA_CH1_TxDesc_List_Address - DMA Channel 1 Tx Descriptor List Address  <sub>(§75.17.268, PDF p.3852)</sub>
- Offset: `1194h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_List_ 1194h ; Address

Specifies DMA to the start of transmit descriptor list. The descriptor lists reside in the application's physical memory space and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). The DMA converts the corresponding LSB bits to low to internally convert the descriptor lists to bus width aligned address. You can write to this register only when the transmit DMA stops, that is, DMA_CH0_Tx_Control[ST] = 0. When stopped, you can write this register with a new descriptor list address. When DMA_CH0_Tx_Control[ST] = 1, the DMA takes the newly-programmed descriptor base address. If this register do not change when DMA_CH0_Tx_Control[ST] = 0, DMA takes the descriptor address where it was stopped earlier.

- **[31:2] TDESLA** - Start of Transmit List. Contains the first descriptor base address in the transmit descriptor list. DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally assumes these bits as all-zero. Therefore, these LSB bits are read-only (RO). The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH1_RxDesc_List_Address - DMA Channel 1 Rx Descriptor List Address  <sub>(§75.17.269, PDF p.3853)</sub>
- Offset: `119Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_RxDesc_List | 119Ch ; _Address

Specifies DMA to the start of receive descriptor list. The descriptor lists resides in the application's physical memory space and must be Word, Dword, or Lword-aligned (for 32-bit, 64-bit, or 128-bit data bus). DMA converts the corresponding LS bits low to internally convert the descriptor lists to bus width aligned address. You can write to this register only when reception stops. When stopped, you must write this register before the receive start command is given. You can write to this register when receive DMA has stopped, that is, DMA_CH0_Rx_Control[SR] = 0. When stopped, you can this register with a new descriptor list address. When DMA_CH0_Rx_Control[SR] = 1, DMA takes the newly programmed descriptor base address.

- **[31:2] RDESLA** - Start of Receive List. Contains the first descriptor base address in the receive descriptor list. DMA ignores the LSB bits (1:0, 2:0, or 3:0) for 32-bit, 64-bit, or 128-bit bus width and internally assume these bits as all-zero. Therefore, these LSB bits are read-only (RO). The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH1_TxDesc_Tail_Pointer - DMA Channel 1 Tx Descriptor Tail Pointer  <sub>(§75.17.270, PDF p.3854)</sub>
- Offset: `11A0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_Tail_ 11A0h ; Pointer

Specifies to an offset from the base and indicates the location of the last valid descriptor.

- **[31:2] TDTP** - Transmit Descriptor Tail Pointer. Contains the tail pointer for the transit descriptor ring. The software writes the tail pointer to add more descriptors to the transit channel. The hardware tries to transmit all the packets which the descriptors referenced between the head and the tail pointer registers. The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH1_RxDesc_Tail_Pointer - DMA Channel 1 Rx Descriptor Tail Pointer  <sub>(§75.17.271, PDF p.3855)</sub>
- Offset: `11A8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_RxDesc_Tail | 11A8h ; _Pointer

Specifies to an offset from the base and indicates the location of the last valid descriptor.

- **[31:2] RDTP** - Receive Descriptor Tail Pointer. Contains the tail pointer for the receive descriptor ring. The software writes the tail pointer to add more descriptors to the receive channel. The hardware tries to write all received packets to the descriptors referenced between the head and the tail pointer registers. The field width depends on the configuration: 31:2 for 32-bit configuration 31:3 for 64-bit configuration 31:4 for 128-bit configuration

#### DMA_CH1_TxDesc_Ring_Length - DMA Channel 1 Tx Descriptor Ring Length  <sub>(§75.17.272, PDF p.3856)</sub>
- Offset: `11ACh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_TxDesc_Ring 11ACh ; _Length

Contains the length of the transmit descriptor ring.

- **[9:0] TDRL** - Transmit Descriptor Ring Length. Sets the maximum number of transmit descriptors in the circular descriptor ring. The maximum number of descriptors is limited to 1 K descriptors. NXP recommends a minimum ring descriptor length of 4. For example, you can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. Program it to a value of 0x9 if you want to have 10 descriptors.

#### DMA_CH1_RxDesc_Ring_Length - DMA Channel 1 Rx Descriptor Ring Length  <sub>(§75.17.273, PDF p.3857)</sub>
- Offset: `11B0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_RxDesc_Rin | 11B0h ; g_Length

Contains the length of the receive descriptor circular ring.

- **[9:0] RDRL** - Receive Descriptor Ring Length. Sets the maximum number of receive descriptors in the circular descriptor ring. The maximum number of descriptors are limited to 1 K descriptors. For example, you can program any value up to 0x3FF in this field. This field is 10 bits wide, if you program 0x3FF, you can have 1024 descriptors. Program it to a value of 0x9 if you want to have 10 descriptors.

#### DMA_CH1_Interrupt_Enable - DMA Channel 1 Interrupt Enable  <sub>(§75.17.274, PDF p.3858)</sub>
- Offset: `11B4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_Interrupt_Ena 11B4h ; ble

Enables the interrupts which the status register reports.

- **[15] NIE** - Normal Interrupt Summary Enable. Enables or disables the normal interrupt summary. When this field is 1, it enables the normal interrupt summary. This field also enables the following interrupts in DMA_CH0_Status: Bit 0 - Transmit interrupt Bit 2 - Transmit buffer unavailable Bit 6 - Receive interrupt Bit 11 - Early receive interrupt When this field becomes 0, it disables the normal interrupt summary.
  - `0b` Disable
  - `1b` Enable
- **[14] AIE** - Abnormal Interrupt Summary Enable. Enables or disables the abnormal interrupt summary. When this field is 1, it enables the abnormal interrupt summary. This field also enables the following interrupts in DMA_CH0_Status: Bit 1 - Transmit process stopped Bit 7 - Rx buffer unavailable Bit 8 - Receive process stopped Bit 9 - Receive watchdog timeout Bit 10 - Early transmit interrupt Bit 12 - Fatal bus error Bit 13 - Context descriptor error When this field becomes 0, it disables the abnormal interrupt summary.
  - `0b` Disable
  - `1b` Enable
- **[13] CDEE** - Context Descriptor Error Enable. Enables or disables the context descriptor error. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the descriptor error interrupt. When this field becomes 0, it disables the descriptor error interrupt.
  - `0b` Disable
  - `1b` Enable
- **[12] FBEE** - Fatal Bus Error Enable. Enables or disables fatal bus error. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the fatal bus error interrupt. When this field becomes 0, it disables the fatal bus error interrupt.
  - `0b` Disable
  - `1b` Enable
- **[11] ERIE** - Early Receive Interrupt Enable. Enables or disables the early receive interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the early receive interrupt. When this field becomes 0, it disables the early receive interrupt.
  - `0b` Disable
  - `1b` Enable
- **[10] ETIE** - Early Transmit Interrupt Enable. Enables or disables the early transmit interrupt.
When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the early transmit interrupt. When this field becomes 0, it disables the early transmit interrupt.
  - `0b` Disable
  - `1b` Enable
- **[9] RWTE** - Receive Watchdog Timeout Enable. Enables or disables the receive watchdog timeout interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the receive watchdog timeout interrupt. When this field becomes 0, it disables the receive watchdog timeout interrupt.
  - `0b` Disable
  - `1b` Enable
- **[8] RSE** - Receive Stopped Enable. Enables or disables the receive stopped interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], It enables the receive stopped interrupt. When this field becomes 0, it disables the receive stopped interrupt.
  - `0b` Disable
  - `1b` Enable
- **[7] RBUE** - Receive Buffer Unavailable Enable. Enables or disables the receive buffer unavailable interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the receive buffer unavailable interrupt. When this field becomes 0, it disables the receive buffer unavailable interrupt.
  - `0b` Disable
  - `1b` Enable
- **[6] RIE** - Receive Interrupt Enable. Enables or disables the receive interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the receive interrupt. When this field becomes 0, it disables the receive interrupt.
  - `0b` Disable
  - `1b` Enable
- **[2] TBUE** - Transmit Buffer Unavailable Enable. Enables or disables the transmit buffer unavailable interrupt.
When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the transmit buffer unavailable interrupt. When this field becomes 0, it disables the transmit buffer unavailable interrupt.
  - `0b` Disable
  - `1b` Enable
- **[1] TXSE** - Transmit Stopped Enable. Enables or disables the transmit stopped interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[AIE], it enables the transmission stopped interrupt. When this field becomes 0, it disables the transmission Stopped interrupt.
  - `0b` Disable
  - `1b` Enable
- **[0] TIE** - Transmit Interrupt Enable. Enables or disables the transmit interrupt. When this field is 1 along with DMA_CH0_Interrupt_Enable[NIE], it enables the transmit interrupt. When this field becomes 0, it disables the transmit interrupt.
  - `0b` Disable
  - `1b` Enable

#### DMA_CH1_Rx_Interrupt_Watchdog_Timer - DMA Channel 1 Rx Interrupt Watchdog Timer  <sub>(§75.17.275, PDF p.3861)</sub>
- Offset: `11B8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: DMA_CH1_Rx_Interrupt_ 11B8h ; Watchdog_Timer

Indicates the watchdog timeout for receive interrupt (RI) from DMA. When you write this register with a non-zero value, it enables the watchdog timer for the RI bit of the DMA_CHi_Status register.

- **[17:16] RWTU** - Receive Interrupt Watchdog Timer Count Units. Indicates the number of system clock cycles corresponding to one unit in DMA_CH1_Rx_Interrupt_Watchdog_Timer[RWT]. 2'b00 - 256 2'b01 - 512 2'b10 - 1024 2'b11 - 2048 For example, the watchdog timer sets for 2*512=1024 system clock cycles, when DMA_CH1_Rx_Interrupt_Watchdog_Timer[RWT] = 2 and DMA_CH1_Rx_Interrupt_Watchdog_Timer[RWTU] = 1.
- **[7:0] RWT** - Receive Interrupt Watchdog Timer Count. Indicates the number of system clock cycles, multiplied by factor indicated in DMA_CH1_Rx_Interrupt_Watchdog_Timer[RWTU], for which the watchdog timer sets. The watchdog timer triggers with the programmed value after the receive DMA completes the packet transfer for which the RI bit is not 1 in DMA_CH(#i)_Status register, because of the setting of interrupt enable bit in the corresponding descriptor RDES3[30]. RI bit is 1 and the timer stops when the watchdog timer runs out. The watchdog timer becomes 0 when RI bit is 1 because RI sets automatically per the interrupt enable bit RDES3[30] of any received packet.

#### DMA_CH1_Slot_Function_Control_Status - DMA Channel 1 Slot Function Control Status  <sub>(§75.17.276, PDF p.3863)</sub>
- Offset: `11BCh` | Width: 32 | Access: RW | Reset: `0000_07C0h`
- Offset table: DMA_CH1_Slot_Functio | 11BCh ; n_Control_Status

Contains the control field for slot function and the status for transmit path.

- **[19:16] RSN** - Reference Slot Number. Provides the current value of the reference slot number in DMA. It is used for slot comparison.
- **[15:4] SIV** - Slot Interval Value. Controls the period of the slot interval in which the TxDMA fetches the scheduled packets. A value of 0 specifies the slot interval of 1 us while the maximum value 4095 specifies the slot interval of 4096 us. The default or reset value is 0x07C which corresponds to slot interval of 125 us.
- **[1] ASC** - Advance Slot Check. Indicates whether an advance slot check is enabled. When this field is 1, it enables DMA to fetch the data from the buffer when the slot number (SLOTNUM) programmed in the transmit descriptor is:
  - Equal to the reference slot number given in DMA_CH1_Slot_Function_Control_Status[RSN], or • Ahead of the reference slot number by up to two slots. This field is applicable only when DMA_CH1_Slot_Function_Control_Status[ESC] = 1.
  - `0b` Disabled
  - `1b` Enabled
- **[0] ESC** - Enable Slot Comparison. Enables slot comparison. When this field is 1, it enables the checking of the slot numbers programmed in the transmit descriptor with the current reference given in DMA_CH1_Slot_Function_Control_Status[RSN]. DMA fetches the data from the corresponding buffer only when the slot number is:
  - Equal to the reference slot number, or • Ahead of the reference slot number by one slot. When this field becomes 0, it disables the checking of the slot numbers. DMA fetches the data immediately after you process the descriptor.
NOTE: You must not enable the UFO (UDP Fragmentation over IPv4)/TSO/USO along with TBS/AVB slot number check. The UFO/TSO/USO involves multiple packets or segments or fragments transmission for single packet received from application and the slot number check are applicable for fetching only first segment/fragment. As a result it might be difficult for you to specify slot number for subsequent packets.
  - `0b` Disable
  - `1b` Enable

- **DMA_CH1_Current_App_TxDesc** @`11C4h` (§75.17.277, p.3864) DMA Channel 1 Current Application Transmit Descriptor - [31:0] `CURTDESAPTR`: Indicates that DMA updates this pointer during the transmit operation. This pointer is 0 on reset.
- **DMA_CH1_Current_App_RxDesc** @`11CCh` (§75.17.278, p.3865) DMA Channel 1 Current Application Receive Descriptor - [31:0] `CURRDESAPTR`: Indicates that DMA updates this pointer during the receive operation. This pointer is 0 on reset.
- **DMA_CH1_Current_App_TxBuffer** @`11D4h` (§75.17.279, p.3866) DMA Channel 1 Current Application Transmit Buffer - [31:0] `CURTBUFAPTR`: Indicates that DMA updates this pointer during the transmit operation. This pointer is 0 on reset.
- **DMA_CH1_Current_App_RxBuffer** @`11DCh` (§75.17.280, p.3867) DMA Channel 1 Current Application Receive Buffer - [31:0] `CURRBUFAPTR`: Indicates that DMA update this pointer during the receive operation. This pointer is 0 on reset.
#### DMA_CH1_Status - DMA Channel 1 Status  <sub>(§75.17.281, PDF p.3867)</sub>
- Offset: `11E0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Indicates that to determine the status of DMA, the application reads the status register during an interrupt service routine or polling.

NOTE The number of DMA_CH(#i)_Status register in the configuration is the higher of number of receive DMA Channels and transmit DMA Channels.

- **[21:19] REB** - Rx DMA Error Bits. Indicates the type of error that causes a bus error. For example, an error response on the AHB or AXI interface. Bit 21 1'b1 - Error during data transfer by Rx DMA 1'b0 - No Error during data transfer by Rx DMA Bit 20 1'b1 - Error during descriptor access 1'b0 - Error during data buffer access Bit 19 1'b1 - Error during read transfer 1'b0 - Error during write transfer This field is valid only when DMA_CH1_Status[FBE] = 1. It does not generate an interrupt.
- **[18:16] TEB** - Tx DMA Error Bits. Indicates the type of error that causes a bus error. For example, error response on the AHB or AXI interface. Bit 18 1'b1 - Error during data transfer by Tx DMA 1'b0 - No Error during data transfer by Tx DMA Bit 17 1'b1 - Error during descriptor access
1'b0 - Error during data buffer access Bit 16 1'b1 - Error during read transfer 1'b0 - Error during write transfer This field is valid only when DMA_CH1_Status[FBE] = 1. It does not generate an interrupt.
- **[15] NIS** - Normal Interrupt Summary. Indicates whether the normal interrupt summary status is detected. The field value is the logical OR of the following bits when the corresponding interrupt bits enable in DMA_CH0_Interrupt_Enable: Bit 0 - Transmit interrupt Bit 2 - Transmit buffer unavailable Bit 6 - Receive interrupt Bit 11 - Early receive interrupt Only unmasked bits (interrupts for which interrupt enable sets in DMA_CH0_Interrupt_Enable) affect this field. This is a sticky field. You must clear this field (by writing 1 to this field) each time a corresponding bit which sets it, clears. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[14] AIS** - Abnormal Interrupt Summary. Indicates whether an abnormal interrupt summary status is detected. The field value is the logical OR of the following bits when the corresponding interrupt bits enable in DMA_CH0_Interrupt_Enable: Bit 1 - Transmit process stopped Bit 7 - Receive buffer unavailable Bit 8 - Receive process stopped Bit 10 - Early transmit interrupt Bit 12 - Fatal bus error Bit 13 - Context descriptor error Only unmasked bits affect this field. This is a sticky bit. You must clear this field (by writing 1 to this bit) each time a corresponding bit, which sets it, clears.
Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[13] CDE** - Context Descriptor Error. Indicates whether the context descriptor error status is detected. This field indicates that the DMA Tx/Rx engine receive a descriptor error, which indicates an invalid context in the middle of packet flow ( intermediate descriptor) or all one's descriptor in transmit case and on receive side. It indicates that DMA has read a descriptor with either of the buffer address as ones which you can consider invalid. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[12] FBE** - Fatal Bus Error. Indicates whether the fatal bus error status is detected. This field indicates that a bus error has occurred (as described in the EB field). When this field is 1, it indicates that the corresponding DMA channel engine disables all bus accesses. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[11] ERI** - Early Receive Interrupt. Indicates whether an early receive interrupt status is detected. When this field is 1, it indicates that the RxDMA has completed the packet data transfer to the memory. In configs supporting ERIC, When DMA_CH1_Rx_Control[ERIC] = 0, this field is 1 only after the Rx DMA fills a complete receive buffer with packet data. When DMA_CH1_Rx_Control[ERIC] = 1, this field is 1 after every burst data transfer from the receive DMA to the buffer. If DMA_CH1_Status[RI] = 1, this field clears automatically. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[10] ETI** - Early Transmit Interrupt. Indicates whether an early transmit interrupt status is detected.
When this field is 1, it indicates that the TxDMA has completed the packet data transfer to the MTL TXFIFO memory. In configs supporting ERIC: When DMA_CH1_Tx_Control[ETIC] = 0, this field is 1 only after the Tx DMA transfers a complete packet to MTL. When DMA_CH1_Tx_Control[ETIC] = 1, this field is 1 after the packet data transfer completes (partial) from buffers in the Transmit descriptor in which IOC=1. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[9] RWT** - Receive Watchdog Timeout. Indicates whether a receive watchdog timeout status is detected. This field asserts when it receives a packet with length greater than 2,048 bytes (10,240 bytes when Jumbo Packet mode is enabled).
  - `0b` Not detected
  - `1b` Detected
- **[8] RPS** - Receive Process Stopped. Indicates whether a receive process stopped status is detected. This field asserts when the receive process enters the stopped state. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[7] RBU** - Receive Buffer Unavailable. Indicates whether a receive buffer unavailable status is detected. This field indicates that the application owns the next descriptor in the receive list, and the DMA cannot acquire it. The receive process is suspended. To resume processing receive descriptors, the application must change the ownership of the descriptor and issue a receive poll demand command. If this command is not issued, the receive process resumes when you receives the next recognized incoming packet. In Ring mode, the application must advance the receive descriptor tail pointer register of a channel. This field is 1 only when the DMA owns the previous receive descriptor. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[6] RI** - Receive Interrupt. Indicates whether the receive interrupt status is detected.
This field indicates that the packet reception is complete. Bit 31 of RDES3 resets in the last descriptor, and updates the specific packet status information in the descriptor, when the packet reception is complete. The reception remains in the running state. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[2] TBU** - Transmit Buffer Unavailable. Indicates whether the transmit buffer unavailable status is detected. This field indicates that the application owns the next descriptor in the transmit list, and the DMA cannot acquire it. Transmission is suspended. DMA_Debug_Status0[TPS0] explains the transmit process state transitions. The application must perform these actions, to resume the processing of transmit descriptors: 1. Write 1 to bit 31 of TDES3 to change the ownership of the descriptor. 2. Issue a transmit poll demand command. For Ring mode, the application must advance the transmit descriptor tail pointer register of a channel. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[1] TPS** - Transmit Process Stopped. Indicates that the transmit process stopped status is detected. This field is 1 when the transmission stops. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected
- **[0] TI** - Transmit Interrupt. Indicates whether the transmit interrupt status is detected. This field indicates that the packet transmission is complete. When transmission completes, bit 31 of TDES3 resets in the last descriptor, and the specific packet status information is updated in the descriptor. Access restriction apply to this field. Automatically becomes 1 on an internal event occurrence. Writing 1 clears this field and writing 0 has no effect.
  - `0b` Not detected
  - `1b` Detected

#### DMA_CH1_Miss_Frame_Cnt - DMA Channel 1 Miss Frame Counter  <sub>(§75.17.282, PDF p.3873)</sub>
- Offset: `11E4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH1_Miss_Frame_ 11E4h ; Cnt

Provides the number of packet counter that the DMA drops either because of bus error or programming RPF field in DMA_CH${i}_Rx_Control register.

- **[15] MFCO** - Overflow status of the MFC Counter. Indicates whether the miss frame counter overflow has occurred. When this field is 1, it indicates that the MFC counter does not increments further. This field becomes 0 when this register is read. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.
  - `0b` Not occurred
  - `1b` Occurred
- **[10:0] MFC** - Dropped Packet Counters. Indicates the number of packet counters that DMA drops either because of bus error or programing RPF field in DMA_CH${i}_Rx_Control register. This counter is 0 when this register is read. Access restriction apply to this field. It clears on read and automatically becomes 1 on an internal event occurrence.

#### DMA_CH1_RX_ERI_Cnt - DMA Channel 1 Rx ERI Count  <sub>(§75.17.284, PDF p.3875)</sub>
- Offset: `11ECh` | Width: 32 | Access: R | Reset: `0000_0000h`

Provides the count of the number of times ERI asserts.

- **[11:0] ECNT** - ERI Counter. ERI Counter When ERIC bit of DMA_CH(#i)_RX_Control register is 1, it indicates that this counter increments for burst transfer which the Rx DMA completes from the start of packet transfer. This counter resets at the start of new packet.
