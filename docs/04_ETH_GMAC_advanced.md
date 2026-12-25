# S32K3xx - Gigabit Ethernet MAC (GMAC) - ADVANCED / OPTIONAL FEATURES

> Companion of `04_ETH_GMAC.md`: VLAN, packet parser, IEEE 1588/PTP, EST/FPE/TBS/AVB, safety (ECC/FSM), L3/L4 filters and their registers. Same source and conventions.

## 76.6 VLAN and double VLAN insertion, deletion, replacement and tagging  <sub>(PDF p.3897)</sub>

This section and all its sub-sections are Synopsys proprietary. These are used with permission. The following sections describe the VLAN and double VLAN features.

### 76.6.1 Double VLAN processing  <sub>(PDF p.3897)</sub>

In the double VLAN tagging processing, the module supports the processing of two VLAN tags. The two VLAN tags are:
1. Inner VLAN tag (C-VLAN)
2. Outer VLAN tag (S-VLAN) If there is only one tag in a packet then it is considered as an outer tag. The module uses MAC_VLAN_Incl and MAC_Inner_VLAN_Incl and MAC_VLAN_Tag registers to support the following functions in a double VLAN processing feature.
- Insertion, replacement, or deletion of up to two VLAN tags in the transmit path.
- Packet filtering and stripping on the basis of any one of the two VLAN tags in the receive path. Stripping and providing up to two VLAN tags in the receive path as a part of the receive status.

#### 76.6.1.1 Transmit path  <sub>(PDF p.3897)</sub>

**Table 624. Double VLAN processing features in transmit path**

```text
Feature   Description

Support for C-VLAN and   The inner or outer VLAN tag can be of C-VLAN and S-VLAN type. MAC_VLAN_Incl[CSVL] and
S-VLAN tag types   MAC_Inner_VLAN_Incl[CSVL] specifies the VLAN type.
                              The module supports the processing of any sequence of outer and inner VLAN tags.
```

NOTE The module does not support the C-VLAN and S-VLAN sequence.

MAC does not examine whether the packet, which the application provides has a valid sequence of the VLAN tag types or the insertion or replacement operation results in an invalid sequence of VLAN tag type. Therefore, the application must provide a correct sequence of VLAN tag types and program the MAC in such a way that it results in correct sequence of VLAN tag types in the transmitted packet. The application must ensure the following:
- The inner tag should not be S-VLAN when outer C-VLAN Tag insertion is enabled.

**Table 624. Double VLAN processing features in transmit path (continued)**

```text
Feature   Description
```

- The outer tag should not be C-VLAN when inner S-VLAN Tag insertion is enabled.
- The inner tag should not be S-VLAN when C-VLAN replaces the outer tag.
- The outer tag should not be C-VLAN when S-VLAN replaces the inner tag.

```text
VLAN tag deletion   MAC_VLAN_Incl[VLC] or MAC_Inner_VLAN_Incl[VLC] respectively enables the VLAN tag deletion
                              for an outer or inner tag. When you enable the VLAN deletion, MAC deletes the tag present at the
                              corresponding position. When a packet has only one tag, it is considered as the outer tag. If you
                              enable the inner tag deletion and if there is only one tag in the packet, then the MAC does not delete
                              the tag.

VLAN tag insertion   MAC_VLAN_Incl[VLC] or MAC_Inner_VLAN_Incl[VLC] respectively enables the VLAN tag insertion
or replacement   or replacement for an outer or inner tag. When you enable the VLAN tag insertion or replacement,
                              the MAC_VLAN_Incl[VLTI] or
                              MAC_Inner_VLAN_Incl[VLTI] determines whether the VLAN tag must be fetched from the register
                              or from the control word.
```

#### 76.6.1.2 Receive path  <sub>(PDF p.3898)</sub>

**Table 625. Double VLAN processing in receive path**

```text
Feature   Description
```

Outer or inner VLAN tag- Mac can filter packets through the ERIVLT bit on the basis of the outer or inner VLAN tag. based filtering

```text
C-VLAN or S-VLAN tag-   Mac can filter packets through the ERSVLM bit on the basis of the C-VLAN or S-VLAN
based filtering   type.

Outer and inner VLAN   Mac can strip the outer and inner VLAN tags from received frame on the basis of the EVLS
tag stripping   and EIVLS bits.

16-bit outer and inner VLAN tag   Mac can provide the 16-bit outer and inner VLAN tag and type in the Rx status on the basis
and type in Rx status   of the EVLRXS and EIVLRXS bits, respectively.

Disabling or skipping checking of   Mac can disable or skip checking of an outer VLAN tag type to match C-VLAN or S-VLAN
outer VLAN tag type   on the basis of the DOVLTC bit.
```

#### 76.6.1.3 Source address and VLAN insertion, replacement, or deletion  <sub>(PDF p.3898)</sub>

This module supports the SA, and VLAN insertion, replacement and deletion feature. The SA and VLAN fields are Tx packet-related control information that interfaces provide as part of the control word. IP supports the feature to insert or replace the source address on the basis of the information in the MAC address registers, and it also supports the feature to insert, replace, or delete the VLAN fields (VLAN type and VLAN tag) on the basis of the setting of the MAC_VLAN_Incl[VLTI]. SA insertion or replacement feature is enabled for all the transmit packets or selective packets. Similarly, VLAN insertion, replacement, or deletion feature is enabled for all the Tx packets or selective packets.

#### 76.6.1.4 Programming source address insertion or replacement  <sub>(PDF p.3898)</sub>

You can use the SA insertion or replacement feature to instruct MAC to perform the following actions for Tx packets:

- Insert the content of the MAC address registers in the SA field
- Replace the content of the SA field with the content of the MAC address registers When SA insertion is enabled, the application must ensure that the packets sent to MAC do not have the SA field. The MAC does not check whether the SA field is present in the transmit packet and it inserts the content of MAC address registers in the SA field. Similarly, when the SA replacement is enabled, the application must ensure that the SA field is present in the packets sent to the MAC. MAC replaces the six bytes following the DA field in the transmit packet with the content of the MAC address registers.
- Configure MAC_Configuration[SARC] to enable the SA insertion or replacement for all Tx packets.
- Enable the SA insertion for selective packet by configuring the SA insertion control field (bits [25:23] of TDES3) in the first transmit descriptor of the packet. When you write 1 to bit 25 of TDES3, the SA insertion control field indicates insertion or replacement by MAC Address1 registers. When bit 25 of TDES3 resets, it indicates insertion or replacement by MAC Address 0 registers. If you do not enable the MAC Address1 registers, then the MAC Address0 registers are used for insertion or replacement irrespective of the value of the most-significant bit of the SA insertion control field.

#### 76.6.1.5 Programming VLAN insertion, replacement, or deletion  <sub>(PDF p.3899)</sub>

You can use the VLAN insertion, replacement, or deletion feature to instruct MAC to perform the following actions for the Tx packets:
- Delete the VLAN type and VLAN tag fields.
- Insert or replace the VLAN type and VLAN tag fields. Insertion or replacement is done on the basis of the setting of the MAC_VLAN_Incl[VLTI] as described in theTable 626:

**Table 626. VLAN insertion or replacement based on VLTI bit**

```text
Condition   Description

VLTI bit=1   MAC inserts or replaces the following:
                       • VLAN type field (C-VLAN or S-VLAN as indicated by the MAC_VLAN_Incl[CSVL])
                       • VLAN tag field depending on the content of the VT field of transmit context descriptor of the packet

VLTI bit resets   MAC inserts or replaces the following:
                       • VLAN type field (C-VLAN or S-VLAN as indicated by the MAC_VLAN_Incl[CSVL])
                       • VLAN tag field with the MAC_VLAN_Incl[VLT]
```

When the VLAN replacement or deletion is enabled, MAC checks whether the VLAN type field (0x8100 or 0x88a8) is present after the DA and SA fields in the transmit packet. The replace or delete operation does not occur if the VLAN type field is not detected in two bytes following the DA and SA fields. However, when the VLAN insertion is enabled, MAC does not check the presence of VLAN type field in the transmit packet and just inserts the VLAN type and VLAN tag fields. Configuring MAC_VLAN_Incl[VLC] and MAC_VLAN_Incl[VLP] enables the VLAN insertion, replacement, or deletion feature for all Tx packets. Configuring the VTIR field of TDES2 normal descriptor enables the VLAN insertion, replacement, or deletion for selective packets. In addition, the VLP (VLAN Priority control) field must reset in MAC_VLAN_Incl (for outer VLAN) and MAC_Inner_VLAN_Incl register (in inner VLAN) for MAC to take the control inputs from the host, depending on the configuration.

### 76.7.2 VLAN filtering  <sub>(PDF p.3903)</sub>

VLAN tag filter can be done either by perfect match or hash table. Depending upon the configuration, MAC can compare either lower 12 bits or all 16 bits of received VLAN tag for perfect match. MAC forward the VLAN tagged packet with match status when it drop all the packets which do not match. MAC uses 16-bit VLAN hash table for group address filtering on the basis of the VLAN tag. If MAC enables the hash filtering then the most significant 4-bit of CRC-32 of VLAN tag are used to index the content of the MAC_VLAN_Hash_Table. A value of 1 in the VLAN hash table register, corresponding to the index indicates that the VLAN tag of the packet has matched and the packet should be forwarded. A value of 0 indicates that VLAN-tagged packet should be dropped. MAC supports the inverse matching for VLAN packets. In the Inverse matching mode, the packet must be dropped when the VLAN tag of a packet matches the perfect or hash filter. If MAC enables the VLAN perfect and VLAN hash match, then a packet is considered as matched if either the VLAN hash or the VLAN perfect filter matches. When inverse match is set, MAC forwards a packet only when both the perfect and hash filters indicate mismatch. Table 629 specifies the different possibilities for VLAN matching and the final VLAN match status. When you write 1 to MAC_Packet_Filter[RA] all packets are received and it indicates the VLAN match status in the VF field of RDES2 normal descriptor (write-back format). When the RA field is not set and when you write 1 to MAC_Packet_Filter[VTFE] the packet drops if the final VLAN match status fails When VLAN VID programs to 0 in the VL field of MAC_VLAN_Tag register, consider that all the VLAN-tagged packets are perfectly matched but the status of the VLAN hash match depends on the VTHM and VTIM fields in MAC_VLAN_Tag register.

**Table 629. VLAN match status**

```text
                   VLAN perfect filter   VLAN hash filter
VID   match result   VTHM bit   match result   VTIM bit   Final VLAN match status

VID = 0   Pass   0   X   X   Pass

                   Pass   1   X   0   Pass

                   Pass   1   Fail   1   Pass

                   Pass   1   Pass   1   Fail

VID1= 0   Pass   X   X   0   Pass

                   Fail   0   X   0   Fail

                   Fail   1   Fail   0   Fail

                   Fail   1   Pass   0   Pass

                   Fail   0   X   1   Pass

                   Pass   X   X   1   Fail

                   Fail   1   Pass   1   Fail

                   Fail   1   Fail   1   Pass
```

In Table 629, X represents any value.

### 76.7.3 VLAN filter fail packets queue  <sub>(PDF p.3904)</sub>

When you enable VLAN filtering, route the VLAN filter fail packets to a programmable queue (VFFQ) when the value of MAC_Packet_Filter[RA] = 1 or MAC_Packet_Filter[VTFE] = 0 and write 1 to MAC_RxQ_Ctrl4[VFFQE] for the queue. Route the packets that passes the VLAN filtering to Rx queues on the basis of the VLAN tag priority field by configuring the PSRQ field in the corresponding MAC_RxQ_Ctrl2 and MAC_RxQ_Ctrl3 registers. Discard the packets that fail the VLAN filter if RA=0 or VTFE=1. However, when RA=1 or VTFE=0, forward the VLAN filter fail packets to the application. In such case, when you write 1 to the VLAN filter fail queue enable (VFFQE) field, the VLAN filter fail packets forward to the Rx queue number programmed in the VFFQ field. If the value of VFFQE=0, the VLAN priority mapping determines the Rx queue number per the PSRQ fields. Table 630 shows the Rx queue routing table for unicast tagged packets, with DA or SA filter enabled.

**Table 630. Rx queue routing table for unicast tagged packets**

```text
RA   VFTE   SA or DA filter result   VLAN filter result   VFFQE   Queue routing

X   X   Pass   Pass   X   PSRQ

0   0   Pass   Fail   0   PSRQ

0   0   Pass   Fail   1   VFFQ

0   X   Fail   X   X   Dropped

0   1   Pass   Fail   X   Dropped

1   X   Fail   X   0   UFFQ*/PSRQ

1   X   Fail   X   1   UFFQ*/VFFQ

1   X   Pass   Fail   0   PSRQ

1   X   Pass   Fail   1   VFFQ
```

X : Don't care condition * : When UFFQE is enabled else PSRQ.

### 76.7.4 Extended receive VLAN filtering and routing  <sub>(PDF p.3904)</sub>

When the extended Rx VLAN filtering and routing is enabled then both the perfect filtering and hash filtering can be enabled. The overall VLAN filter result is based on the perfect filter result and hash filter result (if enabled). Filter result is passed to application as part of the status bit. Extended routing will take place only if VLAN filter has passed. Routing is only based on perfect filter result. Each perfect filter has a DMA channel enable and DMA channel number filed which must be programmed for routing. See the extended VLAN based DMA selection in Dynamic (per packet) mapping for more information about routing.

#### 76.7.4.1 Comparison mode  <sub>(PDF p.3904)</sub>

Application has these comparison option for each VLAN tag filter:
- Programs MAC to compare the inner or outer VLAN tag either with 12 bits or 16 bits programmed VID.
- Selects whether the VID comparison is for SVLAN or CVLAN type frames, if type check is enabled for a filter.

#### 76.7.4.2 Filtering  <sub>(PDF p.3904)</sub>

Perfect filtering is done on the basis of the MAC_VLAN_Tag_Filter registers. MAC compares the relevant VLAN tag ID and gives a result for each VLAN tag filter. The results for each VLAN tag filter are:

- Pass- If any one of the VLAN tag filters gives a match.
- Fail- If the frame mismatches all the filters. This behavior is applicable only when the inverse filtering is not enabled in MAC_VLAN_Tag_Ctrl. If inverse filtering is enabled and the frame mis-matches all the relevant filters then it is considered to have passed the VLAN filter. If the frame matches any one of the relevant filters then it is considered to have failed. The frame is bypassed to the application if none of the enabled filters can perform a comparison or if none of the filters are enabled. The overall filter result and the programming on MAC_Packet_Filter[VTFE] and MAC_Packet_Filter[RA] determines if the frame will drop or it is forwarded to the application. If the value of RA = 1 or VTFE = 0, then the frame is always forwarded whether the filter result is a pass or fail, . If the value of RA = 0 and VTFE = 1, only then, if the VLAN tag filter result is a pass the MAC forwards the frame. If the frame is forwarded to the application, then the relevant filter result is indicated through the status bits.

#### 76.7.4.3 Filter status  <sub>(PDF p.3905)</sub>

The extended receive VLAN filtering and routing feature provides two status fields to show the comparison result of the VLAN tags. By default, MAC indicates the VLAN filter status through one bit in the status VF field in RDES2. When you enable the extended RX VLAN filtering and routing, two status fields will show the comparison result of the VLAN tags. The outer VLAN tag filter pass and inner VLAN tag filter pass bits are defined in the following positions. The status indicated through these fields depends on the programming as described below. In RDES2:
- Bit 15 – Outer VLAN tag filter status
- Bit 14 – Inner VLAN tag filter status In ARI status: MAC filter status:
- Bit 15 – Outer VLAN tag filter status
- Bit 14 – Inner VLAN tag filter status In MRI status:
- Bit 47 – Outer VLAN tag filter status
- Bit 46 – Inner VLAN tag filter status Outer VLAN tag filter status (OTS)
- In perfect filtering, without enabling inverse filtering, if you write 1 to this field, it indicates that the frame’s outer VLAN tag has matched one of the VLAN tag filters.
- If this field resets, it indicates that the frame’s outer VLAN tag has either failed the relevant outer VLAN tag filters or bypassed them.
- This field resets if none of the filters are enabled for outer VLAN tag comparison.
- If inverse filtering is enabled and if you write 1 to this field, then the frame’s VLAN tag has passed all the relevant VLAN tag filters. If it is resets, then it has failed at least one filter or bypassed all the filters programmed for outer VLAN tag comparison.
- This bit is valid for both single and double VLAN tagged frames. Inner VLAN tag filter status (ITS)
- In perfect Filtering, without enabling inverse filtering, if you write 1 to this field, it indicates that the frame’s inner VLAN tag has matched one of the VLAN tag filters.
- If this field resets, it indicates that the frame’s inner VLAN tag has either failed the relevant inner VLAN tag filters or bypassed them.
- This field resets if none of the filters are enabled for inner VLAN tag comparison.
- If Inverse Filtering is enabled and if you write 1 to this field, then the frame’s VLAN tag has passed all the relevant VLAN tag filters. If it resets, then it has failed at least one filter or bypassed all the filters programmed for inner VLAN tag comparison.

- This bit is valid for only double VLAN tagged frames, when double VLAN processing is enabled. The application must observe the status fields and the program to determine if the frame has passed or failed the VLAN filter. Table 631 and Table 632 describes the possible filter combinations and the corresponding filter results and they also explain the scenarios when the double VLAN processing and the hash VLAN filter are enabled in the design. Legend for the table OTS and ITS Bit Values with at least 1 perfect filter enabled
- VTIM: VLAN tag inverse match enable – bit 17 in VLAN_Tag_Ctrl register.
- HFO: Hash filter enabled for outer VLAN tag comparison - bit 25 and bit 27 in VLAN_Tag_Ctrl register.
- HFI: Hash filter enabled for inner VLAN tag comparison – bit 25 and bit 27 in VLAN_Tag_Ctrl register.
- PFO – Perfect filter comparison enabled for outer VLAN tag - Any of the MAC_VLAN_Tag_Filter registers is enabled (write 1 to bit 16) and programmed for outer VLAN tag comparison (write 0 to bit 20).
- PFI – Perfect filter comparison enabled for Inner VLAN Tag - Any of the MAC_VLAN_Tag_Filter registers is enabled (write 1 to bit 16) and programmed for inner VLAN tag comparison (write 1 to bit 20).
- OTS – Outer VLAN tag filter status
- ITS – Inner VLAN tag filter status Table 631 shows the possible values of status bits (OTS and ITS) when at least one perfect filter is enabled.

**Table 631. OTS and ITS bit values with at least 1 perfect filter enabled**

```text
VTIM   HFO   HFI   PFO   PFI   OTS   ITS

0   0   0   0   1   0   1/0

0   0   0   1   0   1/0   0

0   0   0   1   1   1/0   1/0

0   1   0   1   1   1/0   1/0

0   1   0   1   0   1/0   0

0   1   0   0   1   1/0   1/0

0   0   1   1   1   1/0   1/0

0   0   1   1   0   1/0   1/0

0   0   1   0   1   0   1/0

1   0   0   0   1   0   1/0

1   0   0   1   0   1/0   0

1   0   0   1   1   1/0   1/0

1   1   0   1   1   1/0   1/0

1   1   0   1   0   1/0   0

1   1   0   0   1   1/0   1/0
```

**Table 631. OTS and ITS bit values with at least 1 perfect filter enabled (continued)**

```text
VTIM   HFO   HFI   PFO   PFI   OTS   ITS

1   0   1   1   1   1/0   1/0

1   0   1   1   0   1/0   1/0

1   0   1   0   1   0   1/0
```

Table 632 shows the possible values of status bits (OTS and ITS) when no perfect filters are enabled except the VLAN hash filter is enabled.

**Table 632. OTS and ITS bit values with only VLAN hash filter enabled**

```text
VTIM   HFO   HFI   OTS   ITS

0   0   0   0   0

0   1   0   1/0   0

0   0   1   1/0   1/0

1   0   0   1/0   0

1   1   0   1/0   0

1   0   1   1/0   1/0
```

With no perfect filters enabled, any VLAN packet is considered to have bypassed the perfect filter. If Hash Filter is enabled for one of the Tags, then the respective Status bit depends on the Filter's result. The Status bits are set to 0 if VLAN Hash Filter is also not enabled. If the value of ITS/OTS is shown as 1/0; then it indicates that the final result is dependent on the enabled relevant filter's result. Example 1: The second row of OTS and ITS bit values with only VLAN hash filter enabled indicates that at least one Perfect Filter is enabled for Outer VLAN tag comparison and none of the filters are enabled for Inner VLAN tag comparison. Inverse VLAN Filtering is not enabled. The bit OTS is given as 1/0. If the received frame passes atleast one of the enabled Outer VLAN Tag filters then the bit is set to 1. If the frame doesn't pass any of the enabled Outer VLAN Tag filters, then the bit is set to 0. Example 2: The last row of table "OTS and ITS bit values with only VLAN hash filter enabled" indicates that the inverse filtering is enabled, hash filter and at least one perfect filter is enabled for Inner VLAN Tag comparison, then if the received frame's Inner VLAN tag mismatches with both the Hash Filter and all the enabled Perfect filters, then the frame will have the ITS bit set to 1 else it is set to 0. OTS will be set to 0 as no comparison is performed.

#### 76.7.4.4 Stripping  <sub>(PDF p.3907)</sub>

Each VLAN tags has individual control over stripping. The programming options of always strip, never strip, strip on pass and strip on fail are available. Inner or outer VLAN tag stripping is based on the pass or fail results of the individual tag. If all the relevant filters bypasses a tag, stripping is not applicable for the tag.
- If strip on pass is enabled for the outer VLAN tag, then the stripping occurs only if the outer VLAN tag has passed the relevant filters. The outer VLAN tag filter result field will be 1.
- If strip on fail is enabled for the outer VLAN tag, then the stripping occurs only if the outer VLAN tag has failed relevant filters. The outer VLAN tag filter result field will reset.
- If the outer VLAN tag of the received frame is bypassed by the entire filter (no comparison has been made), then the tag is not stripped, though the status bit is 0.

- As multiple filters are enabled, it is possible that the received VLAN frame could have matched any one or more of the filters. The VLAN Tag's value is not always deterministic from the filter status bits. If an application strips the VLAN tag on the basis of the filter result, it might lose the VID. You can use it, if stripping is enabled for any of the tags, place the tag in the status. For this the software or application will enable the respective VLAN tag in status bit - 24 or 31 in the MAC VLAN tag control register. See section Programming guidelines for extended VLAN filtering and routing on receive for more information.

### 76.7.5 Layer 3 and layer 4 filtering  <sub>(PDF p.3908)</sub>

IP supports the layer 3 based packet filtering which is an IP source or destination address filtering in the IPv4 or IPv6 packets, and layer 4 based packet filtering which is a source or destination port number filtering in TCP or UDP. When you enable layer 3 and layer 4 packet filtering then packets are filtered in the following manner.
- Matched packets: MAC forward the packets that match all enabled fields to the application along with the status. It gives the matched field status only if MAC_Configuration[IPC] = 1 and if one of the following conditions is true: — All enabled layer 3 and layer 4 fields match — At least one enabled field matches and other fields are bypassed or disabled When you enable multiple layer 3 and layer 4 filters, any filter match is considered as a match. If more than one filter matches, MAC provides the status of the lowest filter where filter 0 is the lowest filter and filter 3 is the highest filter.
- Unmatched packets: MAC drop the packets that do not match any enabled fields. You can use the inverse match feature to block or drop a packet with specific TCP or UDP over IP fields and forward all other packets.
- Non-TCP or UDP IP packets: By default, all the non-TCP or UDP IP packets bypasses the layer 3 and layer 4 filters. You can optionally program MAC to drop all the non-TCP or UDP packets over IP packets.
- IP has a control register MAC_L3_L4_Control to control the layer L3 and L4 packet filtering along with address registers to program the layer L3 and L4 fields to be matched.

### 76.7.6 Flexible receive parser  <sub>(PDF p.3908)</sub>

When you enable this function, all incoming packets are parsed per the programmable instruction stored in memory. It perform these functions:
- Packet filter (Accept or reject)
- DMA channel selection Flexible receive parser block operates over the first 128 bytes data of receive packet on the basis of 64 bytes of instruction on each packet. Figure 456 shows the functional block diagram of flexible receive parser.

```text
MAC receive   MAC receive packet data
               (first 128-byte packet data)
                                                                              Packet drop or accept   MTL receive
                                                    Receive parser
                                                                                                         FIFO
                                              (application clock domain)
                                                                                                       controller
```

DMA channel number

```text
                                                                 Read
                     Memory indirect
                     access control
  Slave   Read/write
interface
```

Software parser instruction table (external memory)

**Figure 456. Functional block diagram of flexible receive parser**

#### 76.7.6.1 Instruction table format of the flexible receive parser  <sub>(PDF p.3909)</sub>

You must build the 96-bit wide instruction before enabling the receive parser feature and program each instruction as an entry in the instruction memory. Table 633 shows the format of each entry in the instruction table .

**Table 633. Rx parser instruction entry format**

```text
Field   Field Name   Description

31:0   MATCH_DATA   This is a 4-byte data. You can use it to compare with incoming packet data which starts at
                                       the frame offset as defined in [79:72] of the entry. The comparison is done only on those bits
                                       whose corresponding mask bits are 1 (MATCH_EN bits of [63:32]). See the notes (below this
                                       table) on the byte order relative to Ethernet arrival data and endianness which the QoS IP
                                       supports on the slave interface. The programming of this instruction table must adhere to
                                       the same.

62:32   MATCH_EN   When the MATCH_EN = 1, you can use the corresponding packet data bit for comparing.
                                       Otherwise, corresponding data bit is don’t care.

64   AF   Accept frame

65   RF   Reject frame

66   IM   Inverse match

67   NC   Next instruction control

71:68   Reserved   -
```

**Table 633. Rx parser instruction entry format (continued)**

```text
Field   Field Name   Description

79:72   Frame offset   [77:72] indicates the frame offset in terms of 4 bytes. (Here [79:78] always 0) Compare the
                                  frame offset in the packet data for Match. This is in terms of 4 bytes. The value of actual frame
                                  offset in bytes are 0 01 42 8… ..63 252
                                  The max value programmed in this instruction table is 128 B. The 'Actual frame offset' must
                                  not cross this limit.

87:80   OK index   If (NIC==0) the memory index you can use next when ENTRY_MATCH==1 and neither AF
                                  or RF = 1. If (NIC==1) the memory index you can use next when ENTRY_MATCH==0

95:88   DMA Ch No   Indicates the DMA channel number (1-bit for each). You can use this when ENTRY_MATCH
                                  ==1 and AF = 1 (Accept frame). The following bits give the encoding: bit[0]- DMA channel
                                  number o, bit[1]- DMA channel number , 1bit[2]- DMA channel number 2… bit[7]- DMA
                                  channel number 7.
```

NOTE You can encode the DMA channel number using bit wise as QoS IP support multicasting or broadcast across DMA channels. See section 3.3.12 for more information and proper usage.

```text
128:96   Reserved   0 (This field is only for software view and reserved for future enhancements. The memory
                                  width remains as 96-bits).
```

The parser begins parsing from the 0th entry, for each received packet. The subsequent parsing entry location (next entry or OK_INDEX[]) depends on the current entry parser result. Flexible receive parser flow chart shows the detailed flow.

Start

Entry address = 0 Number of parsed entries = 0

```text
                                                                      Yes   Packet routed to Rx
                                           Entry address >=
                                            (NVE[7:0]+1)   DMA CH0 and generate
                                                                                      parser interrupt
Entry address = (NIC==0) ?
     Entry address + 1:
        OK_INDEX
                                           Number of parsed   Yes
 Number of parsed entries =   entries >= (NPE[7:0]+1)
Number of parsed entries + 1
```

Read the memory and get the corresponding packet field

Actual frame offset > EOF_OFFSET

No

```text
                                                              No   Pattern match (IM=0) or
                                                                        Invert match (IM=1)

                                                                                   Yes
                                                                                                            Route the frame into
                                                                                                     Yes   DMA channel as
                                                                               AF==1
                                                                                                                indicated in
                                                                                                             DMA_CH_NO[2:0]
```

No

```text
No   Yes   Reject frame and
                 RF==1
                                              generate an interrupt
```

No

Entry address = if(NIC==0) ? OK_INDEX[7:0] : Entry address + 1 Num of parsed entries = Num of parsed entries + 1 MAC drop

End

**Figure 457. Flexible receive parser flow chart**

The EOF_OFFSET shown in the figure is the least among the following:
- Actual packet size
- 128 Byte when frame pre-emption feature is not enabled or configured
- 128 Byte when frame pre-emption feature is enabled and packet is pre-emptible
- 64 Byte when frame pre-emption feature is enabled and packet is express packet

#### 76.7.6.2 Number of valid entries (NVE)  <sub>(PDF p.3911)</sub>

NVE indicates the number of valid entries in the instruction table. The default value is 64. You can change this value by writing into MTL_RXP_Control_Status[NVE]. When parsing, an error is flagged in MTL_RXP_Interrupt_Control_Status[NVEOVIS], if the entry address is greater than MTL_RXP_Control_Status[NVE] + 1. IP generates an interrupt status (MTL_Interrupt_Status[MTLPIS]).

#### 76.7.6.3 Number of parsable entries (NPE)  <sub>(PDF p.3912)</sub>

NPE indicates the number of entries that you can parse on an incoming packet. The default value is 64. Write into MTL_RXP_Control_Status[NPE] to change this value. When parsing, an error is flagged in MTL_RXP_Interrupt_Control_Status[NPEOVIS], if the number of parsed of parsed entries is more than MTL_RXP_Control_Status[NPE] + 1. IP generates an interrupt status (MTL_Interrupt_Status[MTLPIS]). NVE[] indicates the number of valid entries in the receive parser memory which you have built and NPE[] indicates the worstcase parsable entries considering the various possible paths that the parser can take. (NVE[] >= NPE[]).

#### 76.7.6.4 Frame offset  <sub>(PDF p.3912)</sub>

It indicates the frame offset, in terms of 4 bytes which you use when comparing against the current table entry. In an entry, an error is flagged in MTL_RXP_Interrupt_Control_Status[FOOVIS] in any of the following cases: When frame offset is more than:
- Packet size
- 128B if pre-emption is disabled
- 128B if pre-emption is enabled and packet is pre-empitble
- 64B if pre-emption is enabled and packet is an express packet IP generates an interrupt status (MTL_Interrupt_Status[MTLPIS]).

NOTE If the frame ends after the (frame_offset *4) bytes but before ((frame_offset *4)+4) bytes, the receive parser declares a frame offset error if you enable comparison (via MASK bits) for the non-received bytes; from (frame_offset *4) to ((frame_offset *4)+4).

#### 76.7.6.5 Frame reject  <sub>(PDF p.3912)</sub>

You can drop the frame in cases, where an entry matches (considering the inverse match, IM bit in the instruction table) and frame accept bit is not 1, and frame reject bit (RF) = 1. When a frame drops because RF = 1, IP generates an interrupt status (MTL_Interrupt_Status[MTLPIS]).

#### 76.7.6.6 Out of order processing  <sub>(PDF p.3912)</sub>

The Rx parser flow can be out of order. The decision tree is not based on the order in which packet arrives. This implies that the next entry and next frame offset (OK_INDEX[] and FRAME_OFFSET[]) can be less than the current entry address and current frame offset.

#### 76.7.6.7 DMA channel selection  <sub>(PDF p.3912)</sub>

When you enables the receive parser (MTL_Operation_Mode[FRPE] = 1) it overrides the MAC DMA selection criteria. When you disables the receive parser (MTL_Operation_Mode[FRPE] = 0) the MAC/MTL determines the DMA channel number.

#### 76.7.6.8 Receive queue selection  <sub>(PDF p.3912)</sub>

The existing MAC functionality determines the receive queue, irrespective of whether the receive parser is enabled or disabled. This is because the receive parser is mainly designed to select the DMA channel and the MAC decides the receive queuing to enable the proper functioning of the pause or PFC feature.

NOTE When there are multiple queues and multiple DMA Channels are enabled, a particular DMA channel might receive out of order packets because queue selection is based on MAC criteria (VLAN Priority and other criteria) and Rx DMA channel selection is based on receive parser.

#### 76.7.6.9 MAC packet filtering/drop/error handling  <sub>(PDF p.3913)</sub>

Packet filtering is done on the basis of the received packet fields. You must disable the packet filtering features inside the MAC when the receive parser is enabled. Follow these steps to disable the packet filtering features inside the MAC :
1. Write 1 to the Promiscuous mode (MAC_Packet_Filter[PR]).
2. Write 1 to all other fields in MAC_Packet_Filter to its default values. When MAC decides to drop the packet due to the receive MAC dependent error such as:
- GMII error
- Receive watchdog error
- CRC error
- Giant frame error the packet drops irrespective of the receive parser decision.

#### 76.7.6.10 Pad strip or CRC strip handling  <sub>(PDF p.3913)</sub>

Software controls the pad strip and CRC strip and it is applicable to all the received packets. Also,software must build the receive parser instructions accordingly, when you enable these features.

NOTE Enable pad and CRC stripping in real use case.

#### 76.7.6.11 VLAN strip handling  <sub>(PDF p.3913)</sub>

MAC supports stripping the outer VLAN as well as inner VLAN. When you program MAC to strip the VLAN, the receive parser considers those VLAN tags to be part of the incoming packet.

#### 76.7.6.12 Multicast and broadcast support  <sub>(PDF p.3913)</sub>

IP supports multicast and broadcast packet and the packet route to the highest queue number. When you enables the receive parser, the DMA channel numbers (DMA CH NO, Bits [95:88]) in the instruction table, decide the packet routing. When you disables the receive parser, DCS (DMA Channel Select) field of the MAC_AddressX_High register determines the packet routing. See the Broadcast/multicast packet duplication.

NOTE You can select multiple DMA channels for the packet routing because the DCS/DMA CH NO field is per the DMA channel control.

#### 76.7.6.13 Pre-emption support  <sub>(PDF p.3913)</sub>

IP supports the frame pre-emption feature when the flexible receive parser feature is enabled. It has the following limitations:
- Number of bytes would be 64, so that the receive parser can operate on an express traffic
- Number of bytes would be 128, so that receive parser can operate on a pre-emptible traffic.

#### 76.7.6.14 Software access to the flexible receive parser memory  <sub>(PDF p.3914)</sub>

Software can read and write into the receive parser memory. It uses the following registers via indirect addressing.
- MTL_RXP_Indirect_Acc_Control_Status
- MTL_RXP_Indirect_Acc_Data For more details, see GMAC register descriptions.

#### 76.7.6.15 Statistical counters  <sub>(PDF p.3914)</sub>

IP supports these statistics counters for flexible receive parser.
1. MTL_RXP_Drop_Cnt
2. DMA_RXP_Error_Cnt DMA_CH(#i)_Rxp_Accept_cnt (i=0; i<2) For more details, see GMAC register descriptions.

#### 76.7.6.16 Changing the instruction table by software  <sub>(PDF p.3914)</sub>

Software can update the instruction table in the memory in the following ways:
- Disables the MAC receiver and receive parser by writing 0 to MAC_Configuration[RE] and MTL_Operation_Mode[FRPE]. It waits for receive parser to become inactive (RXPIA, MTL_RXP_Control_Status register bit[31]).
- (Optional) Programs in the entry address 0 to unconditionally (all MATCH_EN bit 0) skip to OK_INDEX[] (to certain location in the memory), where you can program it to reject or accept all the packets.

#### 76.7.6.17 Receive cut-through functionality  <sub>(PDF p.3914)</sub>

In the Cut-Through mode, the receive controller transfer the received packets to DMA just after it receives the cut-through threshold amount of packet data (RTC field in the MTL_RxQx_Operation_Mode register ). However due to Rx parser's result worst case arrival time can be more than the programmed cut-through threshold. So, the receive controller delays the packet transfer to DMA accordingly, and the cut-through functionality is re-defined as follows: The receive controller transfers packet to DMA after at least RTC number of bytes have been received and receive parser results are available.

#### 76.7.6.18 Receive packet drop indication  <sub>(PDF p.3914)</sub>

In most cases, the packet drops internally in the receive queue. However, back-to-back packets can arrive for the same queue and the first packet's receive parser result is not available when the second packet arrives. In such cases, the packet cannot be flushed internally and forwarded to DMA or the application interface and indicates the status accordingly. See RDES2, bit 16(RXPD) in Receive normal descriptor (write-back format) for more information.

#### 76.7.6.19 Runt packet handling  <sub>(PDF p.3914)</sub>

The receive parser can performs the operation with 64B minimum size packet. If the runt packet is received (MAC must indicate it), the receive parser assumes that it is dropped in the MAC, this is because, the back-to-back runt packets (< 64B) cannot be handled in the receive parser.

#### 76.7.6.20 Uncorrectable ECC error handling  <sub>(PDF p.3914)</sub>

The packet does not drops when the parser detects an uncorrectable ECC error while parsing the parser memory. The packet is sent to the application with an error indication. The RXPI (RX parser incomplete) sets in the packet status along with error summary (ES) bit. See the Receive normal descriptor (write-back format) for more information.

## 76.8 IEEE 1588 timestamp support  <sub>(PDF p.3915)</sub>

This section and all its sub-sections are Synopsys proprietary. Used with permission. IP supports the IEEE 1588 precision time protocol (PTP). It is also able to do precise time stamping and captures incoming and outgoing frame because of the PTP protocol implementation in the IP. It supports all the clock types defined in IEEE 1588-2008. The typical frequency of PTP timestamp clock is 125 MHz. IP supports these features:
- Provides an option to take snapshot of all packets or only PTP type packets
- Provides an option to take snapshot of only event messages
- Identifies the PTP message type, version, and PTP payload in packets sent directly over Ethernet and sends the status
- Provides an option to measure sub-second time in digital or binary format

### 76.8.1 Delay request-response mechanism  <sub>(PDF p.3915)</sub>

```text
The system or network is classified into the master and slave nodes for distributing the timing and clock information. Figure 458
shows the process that PTP uses for synchronizing a slave node to a master node by exchanging PTP messages.
                                 Master clock time   Slave clock time

                                      t1   Sync message   Data at
                                                                                                  slave clock

                                    t2m   t2   t2
                                                         Follow_Up message
                                                         containing value of t1
```

t1, t2

```text
t3m   t3   t1, t2, t3
           Delay_Req message
```

t4 Delay_Resp message containing value of t4

t1, t2, t3, t4 time

**Figure 458. Networked time synchronization**

As shown in the figure, PTP uses this process:
1. The master broadcast the PTP sync messages to all its nodes. The sync message contains the reference time information of the master. This message leaves the system of the master at t1. You must capture this time for Ethernet ports at GMII or MII.
2. The slave receives the sync message and it also captures the exact time, t2, using its timing reference.
3. The master sends a Follow_Up message to the slave, which contains t1 information for later use.
4. The slave sends a Delay_Req message to the master and note the exact time, t3, at which this packet leaves the GMII or MII interface.
5. The master receives the message, capturing the exact time t4, at which the message enters its system.
6. The master sends the t4 information to the slave in the Delay_Resp message.
7. The slave use the four values of t1, t2, t3, and t4 to synchronize its local timing reference to the master's timing reference.

Most of the PTP implementation is done in the software above the Ethernet layer. However, the hardware captures the exact time when specific PTP packets enter into or leave the Ethernet port at the MII interface. This timing information must be captured and returned to the software for proper implementation of PTP with high accuracy.

### 76.8.2 Peer-to-peer PTP transparent clock (P2P TC) message support  <sub>(PDF p.3916)</sub>

```text
The IEEE 1588-2008 supports the peer-to-peer PTP (Pdelay) message in addition to the sync, delay request, follow-up, and
delay response messages. Figure 459 shows the method to calculate the propagation delay in clocks supporting the peer-to-peer
path correction.
                                             P2P TC A   P2P TC B
                                               delay   delay
                                             requester   responder
                                                time   time

                                                                                          Timestamps
                                                                                          that the delay
                                                                                          requester knows
                                              t1
                                                            Pdelay_Req   t1
```

tAB t2

t3 Pdelay_Resp tBA t4 t1, t4

```text
Pdelay_Resp_Follow_Up:   t1, t2, t3, t4
         t2, t3
```

**Figure 459. Propagation delay calculation in clocks supporting peer-to-peer path correction**

As shown in the above figure, the propagation delay is calculated in the following way:
1. Port 1 issues a Pdelay_Req message and generates a timestamp (t1) for the Pdelay_Req message.
2. Port 2 receives a Pdelay_Req message and generates a timestamp (t2) for this message.
3. Port 2 returns a Pdelay_Resp message and generates a timestamp (t3) for this message. Port 2 returns the Pdelay_Resp message as quickly as possible after the receipt of the Pdelay_Req message, to minimize the errors because of any frequency offset between the two ports. Port 2 returns any one of the following:
- Difference between the timestamps t2 and t3 in the Pdelay_Resp message
- Difference between the timestamps t2 and t3 in the Pdelay_Resp_Follow_Up message
- Timestamps t2 and t3 in the Pdelay_Resp and Pdelay_Resp_Follow_Up messages, respectively
4. Port 1 generates a timestamp (t4) after receiving the Pdelay_Resp message.
5. Port 1 uses all the four timestamps t1, t2, t3, and t4 to compute the mean link delay.

### 76.8.3 Timestamp correction  <sub>(PDF p.3916)</sub>

According to the IEEE 1588 specification, you must capture a timestamp when the PTP message timestamp point (leading edge of the first bit of the octet immediately following the start frame delimiter octet) crosses the boundary between the node and the network. As MAC takes the timestamp at an internal point far from the actual boundary of the node and network, you must correct or update the captured timestamp for the ingress or egress path latency (including the delay in the PHY layers). Further correction

is done for the inaccuracies or errors introduced because the clock (MII Tx, Rx clock) is different at the capture point as compared to the PTP clock (CLK_PTP_REF_I) that generates the time. The resultant CDC (Clock domain crossing) circuits add an error depending on the clock period of the MII and PTP clocks.

#### 76.8.3.1 Ingress correction  <sub>(PDF p.3917)</sub>

The timestamp captured at the internal snapshot point In the receive side is delayed (later in time) as compared to the time at which the packet's SFD bit is received at the port's boundary. Therefore, the ingress latency and the errors in CDC sampling reduces the captured timestamp. You must determine or calculate the correction value and write into the MAC_Timestamp_Ingress_Corr_* registers. The correction value consists of these three components:
1. External latency in the PHY layer between boundary point and the input of the core. If the PHY is compliant with the IEEE 802.3 Clause 45 MMD registers, it has a register which indicates the maximum and minimum ingress latency. You can read these registers and determines the average ingress latency in the PHY. Alternatively (if the PHY does not support these registers), you must determine the ingress latency from its datasheet or timing characteristics.
2. Internal latency from the core's input to the internal capture point. You can read the internal ingress latency from MAC_Timestamp_Ingress_Latency. This is a read-only register and provides the latency in scaled nanoseconds format as defined in IEEE 1588 Clause 5.3.2. The latency differs on the basis of the active PHY interface (MII, RMII, so on) and the operating speed. Therefore, you must read this register after any speed change in MAC, to determine the current internal latency.
3. CDC synchronization The CDC synchronization error is almost equal to twice the clock-period of the PTP clock (CLK_PTP_REF_I). You must add the values that these three components determine and must write into the TSIC and TSICSNS fields of the MAC_Timestamp_Ingress_Corr_* registers.

NOTE The value written into the register must be negative (two's complement as explained below), because it is subtracted from the captured timestamp. The MAC receiver adds the value in this register to the captured timestamp and then gives the resultant value as the timestamp of the received packet.

When MAC_Timestamp_Control[TSCTRLSSR] is 1, it indicates that the nanoseconds field of the captured timestamp is in decimal format with a granularity of 1ns. So the Bit31 of TSIC must be 1 (for negative value) and bits[30:0] must write with "10^9 - total ingress_correction_value[nanosecond part]" represented in binary. For example, if the required correction value is -5 ns, then the value is 0xBB9A_C9FB. When MAC_Timestamp_Control[TSCTRLSSR] becomes 0, it indicates that the nanoseconds field of the captured timestamp is in binary format with a granularity of ~0.466ns. Therefore, bits[30:0] must write with "2^31 - total ingress_correction_value" represented in binary with bit[31] = 1.

#### 76.8.3.2 Egress correction  <sub>(PDF p.3917)</sub>

The timestamp captured at the internal snapshot point in the transmit side is earlier (advanced in time) as compared to the time at which the packet's SFD bit is output at the port's boundary. Therefore, the egress latency and the errors in CDC sampling must compensate the captured timestamp. You must determine or calculate this correction value and write into the MAC_Timestamp_Egress_Corr_* registers. The correction value consists of these three components:
1. External latency in the PHY layer between the core output and the port and the network boundary If the PHY is compliant with the IEEE 802.3 Clause 45 MMD registers, it has a register which indicates the maximum and minimum egress latency. You can read these registers and determine the average egress latency in the PHY. Alternatively (if the PHY does not support these registers), you must determine the egress latency from its datasheet or timing characteristics.

2. Internal latency from the internal capture point and the core output of the c You can read this internal egress latency from MAC_Timestamp_Egress_Latency. This is a read-only register and gives the latency in scaled nanoseconds format as defined in IEEE 1588 Clause 5.3.2. The latency differs on the basis of the active PHY interface (MII, RMII, so on) and the operating speed. Therefore, you must read this register after any speed change in MAC to determine the current internal latency.
3. CDC synchronization error The CDC synchronization error value for one-step timestamping = (1 * period of CLK_PTP_REF_I + 4 * period of CLK_TX_I). Otherwise (Two-step timestamping mode), the value = -(2 * period of CLK_PTP_REF_I).

#### 76.8.3.3 Frequency range of reference timing clock  <sub>(PDF p.3918)</sub>

The timestamp information is transferred across asynchronous clock domains that is from the MAC clock domain to the application/system clock domain. Therefore, a minimum delay is required between the two consecutive timestamp captures. This delay is 4 clock cycles of MII and 3 clock cycles of PTP clocks. If the delay between the two captured timestamp is less than this delay, MAC does not take a timestamp snapshot for the second packet.

#### 76.8.3.4 PTP processing and control  <sub>(PDF p.3918)</sub>

Table 634 shows the common message header for the PTP messages. This format is defined in the IEEE 1588-2008.

**Table 634. Message format defined in IEEE 1588-2008**

Bits

```text
7   6   5   4   3   2   1   0   Octet   Offset

transportSpecific   messageType   1   0

Reserved   versionPTP   1   1

messageLength   2   2

domainNumber   1   4

Reserved   1   5

flagField   2   6

correctionField   8   8

Reserved   4   16

sourcePortIdentity   10   20

sequenceId   2   30

controlField (*)   1   32

logMessageInterval   1   33
```

(*) – control Field is used in version 1. In version 2 message type field is used for detecting different message types. There are some fields in the Ethernet payload that detects the PTP packet type and controls the snapshot to be taken. These fields are specified in Table 635 for PTP packets over Ethernet.

Following table provides the information about the fields that match to control the snapshots for the PTP packets sent over Ethernet for IEEE 1588 version 1 and version 2. The octet positions are offset by 4 for the tagged packets. This is based on the IEEE 1588-2008, Annex D, and the message format.

**Table 635. Ethernet PTP packet fields required for control And status**

```text
Field matched   Octet position   Matched value   Description

MAC destination   0–5   01-1B-19-00-00-00   All PTP messages can use any of the
multicast address1   following multicast addresses2:
                                                         01-80-C2-00-00-0E
                                                                                             • 01-1B-19-00-00-00
                                                                                             • 01-80-C2-00-00-0E3

MAC packet type   12, 13   0x88F7   PTP Ethernet packet

PTP control field   46   0x00, 0x01, 0x02, 0x03,   • 0x00: SYNC
                                                         or 0x04
(IEEE 1588 version 1)   • 0x01: Delay_Req
                                                                                             • 0x02: Follow_Up
                                                                                             • 0x03: Delay_Resp
                                                                                             • 0x04: Management

PTP message type field   14 (nibble)   0x0, 0x1, 0x2, 0x3, 0x8, 0x9,   • 0x0: SYNC
(IEEE 1588 version 2)   0xB, 0xC, or 0xD
                                                                                             • 0x1: Delay_Req
                                                                                             • 0x2: Pdelay_Req
                                                                                             • 0x3: Pdelay_Resp
                                                                                             • 0x8: Follow_Up
                                                                                             • 0x9: Delay_Resp
                                                                                             • 0xA: Pdelay_Resp_Follow_Up
                                                                                             • 0xB: Announce
                                                                                             • 0xC: Signaling
                                                                                             • 0xD: Management

PTP version   15 (nibble)   0x1 or 0x2   • 0x1: Supports PTP version 1
                                                                                             • 0x2: Supports PTP version 2
```

1. The unicast address match of destination addresses (DA), which is programmed in MAC address 0 to 31, is used if MAC_Timestamp_Control[TSENMACADDR] = 1.
2. IEEE 1588-2008, Annex F
3. MAC does not consider the PTP version 1 messages with peer delay multicast address (01-80-C2-00-00-0E) as valid PTP messages.

### 76.8.4 Transmit path functions  <sub>(PDF p.3919)</sub>

MAC captures a timestamp when the start packet delimiter (SFD) of a packet is sent on the MII interface. You can control the packets, for which the timestamps are captured on a per-packet basis and mark each transmit packet to indicate whether to capture a timestamp for it. MAC does not process the transmitted packets to identify the PTP packets. You can use the control bits in the transmit descriptor to specify the packets. MAC returns the timestamp to the software inside the corresponding transmit descriptor and therefore connects the timestamp automatically to the specific PTP packet. You must write the 64-bit timestamp information to TDES0 and TDES1 fields. The TDES0 field holds the 32 least significant bits of the timestamp.

### 76.8.5 Receive path functions  <sub>(PDF p.3920)</sub>

You can program MAC to capture the timestamp of all packets received on the MII interface or to process the packets to identify the valid PTP messages. You can use these options of MAC_Timestamp_Control to control the snapshot of the time sent to the application:
- Enable snapshot for all packets
- Enable snapshot for IEEE 1588 version 1 or version 2 timestamp
- Enable snapshot for PTP packets transmitted directly over Ethernet
- Enable timestamp snapshot for the received packet for IPv4 or IPv6
- Enable timestamp snapshot only for EVENT messages (SYNC, DELAY_REQ, PDELAY_REQ, or PDELAY_RESP)
- Enable the node to be a master or slave and select the snapshot type

**Table 636. Timestamp snapshot dependency on register bits**

```text
SNAPTYPSEL   TSMSTRENA   TSEVNTENA   PTP messages

00   x   0   SYNC, Follow_Up, Delay_Req, Delay_Resp

00   0   1   SYNC

00   1   1   Delay_Req

01   x   0   SYNC, Follow_Up, Delay_Req,
                                                                                 Delay_Resp, Pdelay_Req,
                                                                                 Pdelay_Resp, Pdelay_Resp_Follow_Up

01   0   1   SYNC, Pdelay_Req, Pdelay_Resp

01   1   1   Delay_Req, Pdelay_Req, Pdelay_Resp

10   x   x   SYNC, Delay_Req

11   x   x   Pdelay_Req, Pdelay_Resp
```

DMA returns the timestamp to the software inside the corresponding receive descriptor. The extended status, contains the timestamp message status and the IPC status. You must write the extended status in the normal descriptor RDES1 and the snapshot of the timestamp in RDES0 and RDES1 fields of context descriptor. The RDES0 field holds the 32 least significant bits of the timestamp. See the System time correction for programming guidelines for IEEE 1588 timestamping (System time correction).

### 76.8.6 IEEE 1588 system time source  <sub>(PDF p.3920)</sub>

IP supports both the external and internal time source for reference timestamping.
- External time source uses the 64-bit external time reference and clock as an input in IP. The clock input synchronizes the external timing reference into the MAC clock domain. Upper 32-bit indicates the time in seconds and the lower 32-bit indicates the time in nanoseconds.
- Internal time source uses the only clock input to generate timing reference internally for snapshot and capture timestamps. Internal time reference has two fields. — UInteger48 seconds field: The seconds field is the integer portion of the timestamp in seconds units. It is 48-bit wide. For example, 2.000000001 seconds are represented as seconds field = 0x0000_0000_0002.

— UInteger32 nanoseconds field The nanoseconds field is the fractional portion of the timestamp in nanoseconds units. For example, 2.000000001 seconds are represented as nanoseconds field = 0x0000_0001. The nanoseconds field supports the following two modes: ◦ Digital rollover mode: In this mode, the maximum value in the nanoseconds field is 0x3B9A_C9FF, that is, (10e9-1) nanoseconds. ◦ Binary rollover mode: In this mode, the nanoseconds field rolls over and increments the seconds field after 0x7FFF_FFFF value . Accuracy is ~0.466 ns per bit. There is a system time register module, it is used when you use an internal time reference. The 80-bit time is maintained in this module and updated using the input reference clock (CLK_PTP_REF_I). This time is the source for taking snapshots (timestamps) of Ethernet packets which is transmitted or received at the MII interface. Initialize or correct the system time counter using the coarse correction method. In this method, write the initial value or the offset value to the timestamp update register. For initialization, write the system time counter with the value in the timestamp update register. For system time correction, the offset value is added to or subtracted from the system time. In the fine correction method, correct the frequency offset and/or frequency drift of a slave clock (CLK_PTP_REF_I) with respect to the master clock (as defined in IEEE 1588-2002) over a period of time instead of in one clock, as in coarse correction. This maintains linear time and does not introduce drastic changes (or a large jitter) in the reference time between the PTP sync message intervals. See Initialization guidelines for system time generation for programming guidelines for IEEE 1588 timestamping (For internal timestamp source configuration).

### 76.8.7 IEEE 1588 higher word register  <sub>(PDF p.3921)</sub>

You can invoke the higher word register if system time source is internal. MAC timestamp is 64-bit wide. The values of the upper 16-bits of the seconds field are read from the CSR register.

### 76.8.8 Flexible pulse-per-second output  <sub>(PDF p.3921)</sub>

IP supports the flexibility of programming the start or stop time, generates pulse width and interval on pulse-per-second output. It also support four such output signals. By default, IP is in fixed pulse-per-second output mode with interval of 1 second. Initially you must program the start time in target time registers "MAC_PPSx_Target_Time_Seconds and MAC_PPSx_Target_Time_Nanoseconds" for all desired or enabled pps output. If you re-programs start or stop time then you must do it after the synchronization of earlier programmed value. Bit 31 of MAC_PPS#_Target_Time_Nanoseconds register indicates that the synchronization is complete. If the application programs a start or stop time that has already elapsed, MAC sets an error status bit which indicates the programming error. If enabled, MAC also sets the target time reached interrupt event. The application can cancel the start or stop request only if the corresponding start or stop time has not elapsed. If the time has elapsed, the cancel command has no effect. Program the PPS width and interval in terms of granularity of system time, that is, the number of units of sub-second increment value. See Programming guidelines for flexible pulse-per-second output for more information.

### 76.8.9 Media clock generation and recovery  <sub>(PDF p.3921)</sub>

Media clock recovery and generation requires a dedicated hardware and software to complete the operation. IP generates a reference clock with the help of a dedicated hardware which multiplies to get the desired media clock. Software extracts the presentation time from the incoming PTP 1722 frames and program these values into CSR registers so that IP can read them for media clock recovery.

Figure 460 shows that the timestamp array and the DMA module are external to IP. IP supports a 32-bit presentation time counter in nanoseconds that completes at the full 32-bit value to match with 1722 presentation time format and an handshake mechanism with an external application (such as DMA) to program the presentation time into CSR register.

**Figure 460. Media clock generation and recovery block diagram**

```text
Timestamp
array
(in system RAM
external to Ethernet IP)
                           Read from or
                           write to RAM   DMA external
      Timestamp   to Ethernet IP
```

Presentation Request or acknowledge one pair per timestamp capture and compare unit

```text
                                  PTP counter   Recovered
                          (32 bit nanosecond value)   Compare value   clock

                                                                                                       Generation
                          MAC   Comparator modules
                                                                                                       trigger
                                                          (4 in current implementation)
```

Part of IP

#### 76.8.9.1 Presentation time counter  <sub>(PDF p.3922)</sub>

Presentation time counter provides an another perspective of the PTP system time (1588 timer). For a given PTP system time (PTP[63:32] represents time in seconds Comparator modules and PTP[31:0] represents time in nanoseconds), there exists a corresponding presentation time (32-bit value in nanosecond). The presentation time computed is referred to as current presentation time (CPT). CPT derives from 64-bit PTP system time. PTPNS[63:0] = (PTP[63:32] * 32'd1,000,000,000) + PTP[31:0] where, PTPNS is the PTP system time converted into a 64-bit nanosecond value. Current presentation time[31:0] = PTPNS[31:0] Media clock recovery is possible when the system time is internally generated in IP and compute the CPT in the same way as the internal PTP system time generation. The increment cycle of CPT and system time are same because the values of both the timers are in nanoseconds and they are synchronous. The timer updates at the same instance, but the updated value could be different. You must compute a separate 32-bit update value in nanoseconds for the CPT update. CPT sampled at different edges of a triggering input generates media clock timestamps that are inserted in 1722 based AVBTP packets, to recover the clock at the destination.

#### 76.8.9.2 Comparator modules  <sub>(PDF p.3922)</sub>

Figure 460 shows that the module supports four comparator modules to handle multiple media clocks that it may require. When MAC_Timestamp_Control[PTGE] is 1, it indicates that the comparator modules handshake with the application to program the timestamps into the MAC_PPS(#i)_Target_Time_Seconds register. Write 1 to presentation time control fields of the particular instance for recovery mode. The timestamps received from the application are referred as target presentation time (TPT).

When MCGREN#i field of MAC_PPS_Control is 1, it indicates that the IP operates in MCGR mode. The comparator module sends upto two requests to the application for TPT write, when MAC_Timestamp_Control[PTGE] and the presentation time control bits of the particular instance are 1 for MCGR mode. Subsequent requests are generated each time a presentation time match occurs. CPT transitions from a value less than TPT, to a value greater than or equal to CPT. The first request asserts when a specific comparator instance sets to MCGR mode with a non-zero presentation time control and an additional request is made when the comparator receives the first data. This allows the application to write the next TPT value when IP processes the previous TPT value for a match. TPT read from the MAC_PPS(#i)_Target_Time_Second is considered as a future time. A toggle or pulse is generated in the next cycle when a match is detected. Also,the mcgr_dma_req_o#i request for that comparator asserts (to obtain next TPT) until the corresponding application acknowledgment is set, when a match is detected. The presentation control fields (PPSCMD#i field of MAC_PPS_Control) determine the shape of the generated waveform. You can program these fields to either toggle or generate a high/low pulse for one PTP clock cycle, when matched. Media clock recovery: A match occurs, when the free-running CPT value matches the received TPT value. An output signal, EMAC_TMR signal as shown in the IO mux sheet asserts (toggle, low pulse, or high pulse) on the basis of the programmed presentation control value. Media clock generation: On the basis of the presentation control value programmed in MAC_PPS_Control, the particular comparator captures the presentation time and programs it into MAC_PPS(#i)_Target_Time_Second register. The captured timestamp is read when a request is raised to the application. No new timestamps are captured, until the read operation is complete acknowledgment is received from the application.

#### 76.8.9.3 Media clock generation and recovery flow  <sub>(PDF p.3923)</sub>

Figure 461 shows the media clock generation and recovery flow. Write 1 to MAC_Timestamp_Control[PTGE] for CPT generation and write 1 to MAC_PPS_Control MCGREN#i field to enable the corresponding instance in the MCGR mode, for both media clock generation and recovery.

Read data - CPT at trigger

```text
                                   Compare and capture unit
mcgr_dma_req_o[3:0]   TSTRH0
```

Write data - TPT value CSR

TSTRH1

TSTRH2 PTP TSTRH3

mcgr_dma_ack_i[3:0]

Sync block

Sync block

Sync block

Sync block

Presentation time

Comparator3

EMAC_TMR[3:0] Comparator2 MCG_PST_TRIG_I[3:0] Comparator1

Comparator0

Write path Read path

**Figure 461. Media clock generation and recovery flow**

NOTE
1. The consecutive triggers to sample the presentation time must assert after a few PTP clock cycles so as to allow synchronization delays. (There is no such issue when the input trigger maximum frequency is 8 KHz and the PTP clock runs at least at 1MHz)

2. In the Media Clock Recovery mode, the DMA acknowledgment is both posted as well as non-posted.

See Programming guidelines for media clock generation and recovery for more information.

### 76.8.10 One step timestamp  <sub>(PDF p.3924)</sub>

IP supports the one step timestamp feature. Writing 1 to bit 20 (OSTC) in the control word, enables the one step timestamp feature for a packet. See the Programming guidelines for IEEE 1588 timestamping for more information.

### 76.8.11 IEEE 1588 sub nanoseconds timestamp  <sub>(PDF p.3924)</sub>

IP supports the ingress and egress correction accuracy in sub nanoseconds. It is programmed in MAC_Timestamp_Ingress_Corr_Subnanosec[TSICSNS] and MAC_Timestamp_Egress_Corr_Subnanosec[TSECSNS],

respectively. In this case, the correction has an unit of nanosecond, multiplied by 2^8. You must program the least significant 8 bits of the value in the sub-nanoseconds register. For example, if the required egress correction is 3.6 nS and MAC_Timestamp_Control[TSCTRLSSR] is 1, then MAC_Timestamp_Egress_Corr_Nanosecond[TSEC] must be 0x3 and MAC_Timestamp_Egress_Corr_Subnanosec[TSECSNS] must be 0x99 (0.6 * 256). Similarly, if the required ingress correction is -3.6 nS and MAC_Timestamp_Control[TSCTRLSSR] is 1, then MAC_Timestamp_Ingress_Corr_Nanosecond[TSIC] must be 0xBB9A_C9FC and MAC_Timestamp_Ingress_Corr_Subnanosec[TSICSNS] must be 0x66 (fractional part of (10^9 - 3.6) * 256).

### 76.9.8 Audio video bridging  <sub>(PDF p.3930)</sub>

IP supports the audio video bridging in 100 Mbps and 1000 Mbps modes, which allows the transmission of time sensitive traffic over network. IP implements these protocol for supporting the AVB feature:
- IEEE 802.1Qbv-2015 (Enhancements to scheduling traffic)
- IEEE 802.3br (Interspersing traffic)
- IEEE 802.1Qbu (Frame preemption) The queue 0 transmit path supports the strict priority algorithm, and it is used for best-effort traffic when transmit paths of additional queues use the credit-based shaper algorithm to support traffic management. For a queue, the credit-based shaper algorithm determines that a queue is available for transmission if these conditions are true:
- The queue contains one or more packets.
- The credit for the queue is positive per the algorithm
- AV traffic is received on all queues. IP can also receive untagged PTP packets in addition to AV traffic on any queue.

### 76.9.9 Data Centre Bridging  <sub>(PDF p.3930)</sub>

The Data Center Bridging feature supports three types of algorithms:
- Weighted Round Robin: In Weighted Round Robin (WRR) algorithm, each queue is assigned a weight based on the percentage of configured bandwidth. All queues are serviced in the round-robin order according to the weight settings. This algorithm is less complex and requires less hardware as compared to other algorithms. Large packets get more bandwidth in this algorithm.

- Deficit Weighted Round Robin: In Deficit Weighted Round Robin (DWRR) algorithm, each queue is assigned a weight based on the percentage of configured bandwidth. A deficit counter holds the credit for transmission. The quantum value, proportional to the bandwidth, is added to the deficit counter every time a queue is scanned. The packet in the queue is selected for transmission only if the credit in the deficit counter is less than or equal to the size of the packet available at the head of the queue. A selected queue is serviced until the outstanding credit is lesser than the packet size at the head of the queue during a particular queue scan cycle. After this, the next lower priority queue is serviced. When the packets in a queue are over, the credit becomes zero for that queue scan cycle. This algorithm is less complex, and it provides more fairness in scheduling as compared to other algorithms.
- Weighted Fair Queuing: In Weighted Fair Queuing (WFQ) algorithm, each queue is assigned a weight based on the percentage of configured bandwidth. The algorithm computes the finish time of packets at the head of the queues based on the packet size and weights for the queue. The packets with earliest finish time is scheduled for transmission first. The algorithm is more complex and less scalable as compared to other algorithms.

### 76.9.12 Enhancements to scheduled traffic (EST)  <sub>(PDF p.3931)</sub>

The IEEE 802.1Qbv-2015 defines the schedule for each queues on every egress port which makes the implementation aware of traffic arrival schedule. This information blocks the lower priority traffic from transmission in this time window or slot. This ensures that the sender forward the scheduled traffic to receiver through all the network nodes with a deterministic delay.

Periodic priority data

Scheduled traffic windows

**Figure 463. Time aware shaper implementation for traffic scheduling**

An important requirement to achieve a low latency is to ensure that there are no interfering frames during the scheduled windows that are reserved for high priority traffic. The use of scheduled traffic imposes limitations when a transmission starts.

As shown in Figure 464 , if an interfering frame begins transmission just before the reserved time period starts, it can extend transmission into the reserved window, and potentially interfere with higher priority traffic. Therefore, a guard band whose size is equal to the largest possible interfering frame is required before the window starts.

Late Interfering frame

Guard band Interfering frame

**Figure 464. Implementing a guard band to avoid delays due to interfering frames**

A larger guard band equates to a less efficient use of network bandwidth. However, this issue is addressed with the implementation of IEEE802.1Qbu (frame preemption). Frame preemption breaks the interfering frame into smaller fragments. Therefore, the guard band must be as large as the largest possible interfering fragment instead of the largest possible interfering frame. During the guard band, only the frames that can complete the transmission of the entire frame before the next gate close event are permitted. This ensures that the high priority traffic can always start at the beginning of the window reserved for it.

#### 76.9.12.1 Frequently used terms in EST  <sub>(PDF p.3932)</sub>

These are some of the frequently used terms in the EST support and their definitions.
- Gate control list: The list in the hardware memory that hold the gate controls and the associated time intervals.
- Gate controls: For a given schedule (row in gate control list) there is a gate open (O) and gate close (C) state associated with each TC. The set of O or C values, whose width is same as configured TCs is called the gate controls. Example: CCOCOOCO means TC7=C, TC6=C, TC5=O and so on.
- Time interval: Time interval (in nanoseconds) is a 16, 20, or 24-bit configurable field in the gate control list that indicates the time for which the associated gate controls are valid.
- Base time register: Each gate control list is associated with a 64-bit base time register that holds the start time (in PTP format) for the list.

#### 76.9.12.2 Updates to the transmit scheduling to support EST  <sub>(PDF p.3932)</sub>

To support EST, these updates are required to transmit scheduling:
- Implementation of gate control list (GCL)
- Enforcing gate controls in the scheduler
- Utilizing gate open (O) duty cycle in the computation of idleSlope (CBS)

##### 76.9.12.2.1 Implementation of gate control list (GCL)  <sub>(PDF p.3932)</sub>

Figure 465 shows how the gate control list governs the gate close(C) and open(O) events on the basis of the schedule provided for each event. GCL has two parts:
- Time interval: Defines the time in nanoseconds for which the gate controls are valid and must apply before reading the next gate controls from the list. The configurable width of 16, 20 or 24-bit represents a maximum of 64us, 1ms, or 16ms schedule interval respectively. It supports left shift of the time interval upto 7 bits to be able to apply a multiplication factor from 1 to 128ns (in steps of 2(power)n). The maximum value (post shifting) of this field must be 999,999,999 ns.
- Gate control: Defines the open (O) represented by logic 1 or close (C) represented by logic 0 state for the gate of each TC.

```text
          Queue for   Queue for   Queue for   Queue for   Queue for
       traffic class #7   traffic class #6   traffic class #5   traffic class #4   traffic class #0

                                                                                                                         T00: oCooCooo
       Transmission   Transmission   Transmission   Transmission   Transmission   T01: CoCooCCo
         selection   selection   selection   selection   selection
                                                                                                                         T02: oCooCooo
         algorithm   algorithm   algorithm   algorithm   algorithm
                                                                                                                         T03: ooCooCCo
                                                                                                                         T04: oCooCooo
                                                                                                                         T05: CoCCoCCC
       Transmission   Transmission   Transmission   Transmission   Transmission   T06: oCooCooo
         Gate = C   Gate = o   Gate = C   Gate = C   Gate = C   T07: CoCooCCC
                                                                                                                         T08: oCooCooo
                                                                                                                         T09: CoCCoCCC
                                                                                                                                ...
                                                                                                                         T78: oCooCooo
                                                  Transmission selection   T79: CoCooCCC
```

Note: Only two queues are supported

**Figure 465. Block diagram from IEEE 802.1 Qbv specification - GCL governing gate close and open events**

The implementation of GCL consists of these two gate control lists:
- HWOL - Hardware owned list which is a list for hardware access.
- SWOL - Software owned list which is a list for software access. The access to these lists is mutually exclusive. Hardware sets the ownership to the list in MTL_EST_Status[SWOL]. Table 639 provides the implementation details of GCL.

**Table 639. External memory used for holding the two gate-control lists**

```text
Gate control (up to 8 bits)   Time interval (ns) 16, 20, or 24 bits

OOCCCCCC   T0   HWOL or SWOL

OOOOCCCC   T1

CCCCOOCC   T2

CCCCCCOO   T3

I   I

I   I
```

OCOCOCOO

```text
OOOOCCCC   T last

OOOOCCCC   T0   SWOL or HWOL

OOOOCCCC   T1
```

**Table 639. External memory used for holding the two gate-control lists (continued)**

```text
Gate control (up to 8 bits)   Time interval (ns) 16, 20, or 24 bits

OOCCCCCC   T2

OOOOCCCC   T3

I   I

I   I
```

OCOCCCCC

```text
OOCCCCCC   T last
```

##### 76.9.12.2.2 Registers related to gate control list  <sub>(PDF p.3934)</sub>

The following are the set of four registers (one for each GCL) related to GCL. These registers are implemented through Indirect addressing using MTL_EST_GCL_Control and MTL_EST_GCL_Data registers.
1. 64-bit Base time register (BTR)
2. 40-bit Cycle time register (CTR)
3. m-bit Time extension register (TER)
4. n-bit [Gate control] List length register (LLR) (n depends of the configured GCL depth)

###### 76.9.12.2.2.1 Base time register (BTR)  <sub>(PDF p.3934)</sub>

This is a 64-bit register that specifies the start time to execute the GCL. The format of the BTR is same as the PTP format (upper 32-bits holds time in seconds and lower 32 bits hold time in nanoseconds). After the execution of a given list starts, the implementation can update the value in BTR to indicate the next list execution start time.

###### 76.9.12.2.2.2 Cycle time register (CTR)  <sub>(PDF p.3934)</sub>

This is a 40-bit register that specifies the time at which the execution of the GCL must repeat. This register consists of an 8-bit value in seconds, and a 32-bit value in nanoseconds (similar to the PTP time format with truncated seconds register). For a given GCL, the start time is "Base Time" + N * "Cycle Time" where N is an integer value that represents the iteration number starting with 0 for first iteration. If the GCL execution takes longer than the cycle time, then the list is truncated at the cycle time and the subsequent loop begins at cycle time.

###### 76.9.12.2.2.3 Time extension register (TER)  <sub>(PDF p.3934)</sub>

This is a m-bit (where m = Configured time interval width + 7) register that specifies the amount of time (in nano seconds) the current GCL can extend before switching to the new GCL. This helps to avoid the execution of the small fragments of the current list before switching to a new list.

###### 76.9.12.2.2.4 List length register (LLR)  <sub>(PDF p.3934)</sub>

This is an n-bit register (when n is 7, 8, 9, 10, or 11 for a GCL configured depth of 64, 128, 256, 512, or 1024 respectively) that specifies the integer value of the length of the GCL (that is the number of valid rows in each GCL). The processing of the GCL stops after the number of rows read equals to the LLR value.

##### 76.9.12.2.3 Transmission gating implementation  <sub>(PDF p.3935)</sub>

A bridge or an end station can enhance to allow transmission from each TC that is yet to be scheduled relative to a known timescale. To achieve this, a transmission gate is associated with each TC; the state of the transmission gate determines if you can select the queued frames for transmission. For a TC, the transmission gate can be in one of these two states:
1. Open: Select queued frames for transmission, in accordance with the definition of the transmission selection algorithm associated with the TC.
2. Closed: Does not select queued frames for transmission. A frame on a traffic class queue is not available for transmission if the transmission gate is in the closed state or if there is insufficient time available to transmit the entirety of that frame before the next gate-close event associated with that queue. The implementation has visibility to the current schedule of gate controls and the immediate next schedule of the gate controls. So the maximum Gate Open period does not exceed the sum of the two Time Intervals. This is because, a frame is selected for transmission only if the gate is currently Open and the duration of gate open interval is greater than the time taken to transfer the entire frame. The implementation must know the frame size before the transmission, so that you can avoid the transmission overruns and only the frames that can complete are scheduled at all times. The implementation adequately compensates for the implementation delays in the data transfer from the buffer to the line by offsetting the current time with all the relevant delays (provided by MTL_EST_Control[CTOV]). This ensures that the schedule provided is always accurately implemented at the line. You must ensure that the GCL slot interval is always greater than the expected packet size and overhead (scheduler delay, inter frame gap (IFG), and preamble, all combined).

#### 76.9.12.3 Idle slope computation updates  <sub>(PDF p.3935)</sub>

When EST is enabled, credit accumulates only when the gate is open therefore, the effective data rate of the idleSlope must increase to reflect the duty cycle for the transmission gate associated with the queue. The idleSlope is computed on the basis of the gate open time and oper cycle time values. Program the idleSlope registers (implemented one per CBS enabled TC) based on the following equation. The existing MTL register has sufficient field width to accommodate the new values for idleSlope. idleSlope = (operIdleSlope(N) * OperCycle/GateOpenTime)

##### 76.9.12.3.1 Operational details of GCL  <sub>(PDF p.3935)</sub>

Write 1 to MTL_EST_Control[SSWL], so that the hardware can access the programmed gate control list. The first set of gate controls are applied when the current time is equal to the value in the base time register (BTR) and is held until the programmed "time interval" value. One additional gate control event is always read ahead from the list, to avoid the transmission overruns. This enables the GCL to determine the next gate close events (if any) for the open TCs. The scheduling is done on the basis of the gate open state and time interval of only the current and subsequent schedule. An internal accumulator adds the time intervals when gate controls are applied. BTR + Accumulator specifies the time at which the next set of gate controls are applied.

CTR = 6000 ns

BTR = 14200 ns

```text
                                                    Gate control   Time interval

                                                    OOCCCCCC   1000

                                                    OOOOCCCC   500

                                                    CCCCOOCC   2200

                                                    CCCCCCOO   300
```

**Figure 466. GCL and associated registers - basetime and cycletime**

GCL is read progressively from the first row adhering to the schedule. The read operations continue until the list length (from LLR register) is reached and the execution of the list restarts at BTR + CTR time. At this point the value in CTR increments BTR to mark the beginning of a new cycle. In the absence of any gate controls, all the gates are in open state, during the execution of the list. In cases where the execution time of the list is greater than the cycletime, the list is truncated and the next iteration starts when the current time equals BTR + CTR.

**Table 640. GCL and associated registers - BTR and CTR**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

14200   OOCCCCCC   1000   14200

15200   OOOOCCCC   1500   14200

15700   CCCCOOCC   3700   14200

17900   CCCCCCOO   4000   14200

18200   OOOOOOOO   0   20200

20200   OOCCCCCC   1000   20200

21200   OOOOCCCC   1500   20200
```

Table 640 describes an example in which the execution starts at 14200 and the first set of gate controls "OOCCCCCC" are applied immediately. The time interval is 1000 ns, so the next set of gate controls are applied at 14200 (BTR) + 1000 (Accumulator) = 15200 ns . The above table shows that there are no gate controls available after the execution of the last gate control and before the next iteration of the loop. The gates are deemed in open state during that time period as depicted at 18200 current time.

CTR = 3000 ns

BTR = 14200 ns

```text
                                                     Gate control   Time interval

                                                     OOCCCCCC   1000

                                                     OOOOCCCC   500

                                                     CCCCOOCC   2200 1500

                                                     CCCCCCOO   300
```

**Figure 467. GCL and associated registers - BaseTime and CycleTime list execution time > CycleTime**

Table 641 indicates that the list execution takes longer than the allocated CycleTime, so the list is truncated and the list starts from the BTR+CTR.

**Table 641. GCL and associated registers - BTR and CTR, execution time > Cycle Time**

```text
Current Time   Gate Control Applied   Accumulator Value   BTR (with updates)

14200   OOCCCCCC   1000   14200

15200   OOOOCCCC   1500   14200

15700   CCCCOOCC   3700   14200

17200   OOCCCCCC   1000   17200

18200   OOOOCCCC   1500   17200

18700   CCCCOOCC   3700   17200
```

When you apply the third set of gate controls, BTR + CycleTime (17200) < BTR + Accumulator (17900), so the list is truncated and execution switches to a new iteration at 17200.

##### 76.9.12.3.2 Installing a new GCL  <sub>(PDF p.3937)</sub>

The switch to the new GCL can happen in one of the following ways when a new software programmed GCL is available and executed at the new BTR value:
- New base time aligned with current schedule
- New base time unaligned with current schedule

###### 76.9.12.3.2.1 New base time aligned with current schedule  <sub>(PDF p.3937)</sub>

If the choice of cycle time for the new gating cycle is unchanged from the cycle time for the current gating cycle, and if the BTR chosen for the new gating cycle (new BTR) is an integer multiple of the current cycle time (+ current BTR), then the new gating cycle exactly lines up with the old gating cycle, that is, the cycle start times for the new gating cycle is same as they would have been for the old configuration. This could be considered to be the ideal case and allows the new gating cycle to be installed and

executed with no timing issues. The implementation completes the execution of an iteration of the current list and switches to the new list at the beginning of the BaseTime listed in the new list. If (New base time > = Current time) ConfigChangeTime = New BaseTime Else If (New base time < Current time)
1. Set the BTRError
2. ConfigChangeTime = (New BaseTime + N* New CycleTime) where N is the smallest integer for which the relation ConfigChangeTime >= CurrentTime and (N =< 8) is true. When N > 8 the hardware cannot auto recover and the loop count value in BTRError reporting is set to 1111 requires the software to reprogram the new base time. Figure 468 illustrates the installation of the new GCL along with the timelines.

```text
                                      CTR = 6000 ns   CTR = 6000 ns

                                      BTR = 14200 ns   BTR = 50200 ns

                              Gate control   Time interval   Gate control   Incr schedule

                              OOCCCCCC   1000   CCCOCCCC   1000

                              OOOOCCCC   500   CCCCOCCC   2000

                              CCCCOOCC   2200

                              CCCCCCOO   300
```

**Figure 468. Switching to a new configuration that is aligned with the existing configuration**

In the above example, after the sixth iteration of the first GCL, the BTR values of the old and new GCL are equal. At that point the new GCL is processed as a natural extension to the existing GCL.

**Table 642. GCL and associated registers - BTR and CTR**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

44200   OOCCCCCC   1000   44200

45200   OOOOCCCC   1500   44200

45700   CCCCOOCC   3700   44200

47900   CCCCCCOO   4000   44200

48200   OOOOOOOO   0   50200

50200   CCCOCCCC   1000   50200
```

**Table 642. GCL and associated registers - BTR and CTR (continued)**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

51200   CCCCOCCC   3000   50200

53200   OOOOOOOO   0   56200
```

###### 76.9.12.3.2.2 New base time unaligned with current schedule  <sub>(PDF p.3939)</sub>

If the new cycletime differs from the current cycletime or new basetime in the future and is not an integer multiple of current cycletime, then the old and new cycles do not line up. When new basetime is reached ( when the new configuration is installed and starts to execute), the last old cycle is normally truncated to start the first new cycle. This could be undesirable if it results in a very short last old cycle; arguably it would be better to simply extend the penultimate old cycle by that small amount, rather than starting a very short cycle. The Cycle Time Extension Register (related to the current config list) allows this extension of the last old cycle to be done in a defined way; if the last complete old cycle ends normally in less than current Cycle Time Extension (TER) ns before the new base time, then the last complete cycle before new BaseTime is reached is extended so that it ends at new BaseTime.

TER = 1000 ns

```text
                                       CTR = 6000 ns   CTR = 6000 ns

                                      BTR = 14200 ns   BTR = 47500 ns

                               Gate control   Time interval   Gate control   Incr schedule

                               OOCCCCCC   1000   CCCOCCCC   1000

                              OOOOCCCC   500   CCCCOCCC   2000

                               CCCCOOCC   2200

                               CCCCCCOO   300   Sixth
                                                                   iteration
                                                                 truncated at
                                                                   1800 ns
```

**Figure 469. Switching to new list truncating the current list**

At the end of the fifth iteration the Current time + Cycle time extension (TER) < New BTR so the sixth iteration of current configuration is started. During the sixth iteration of the current list when the new BTR value is smaller than the next schedule in the current list, it switches to the new list.

**Table 643. Extending to new list by truncating the current list**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

44200   OOCCCCCC   1000   44200

45200   OOOOCCCC   1500   44200

45700   CCCCOOCC   3700   44200

47500   CCCOCCCC   4000   44200
```

**Table 643. Extending to new list by truncating the current list (continued)**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

48500   CCCCOCCC   0   50200

50500   OOOOOOOO   1000   50200
```

Below is an example where the current config list is extended instead of starting a new iteration as the extension time of 800 ns is less than the allowed cycle extension time (TER) of 1000 ns.

TER = 1000 ns

```text
                                    CTR = 6000 ns   CTR = 6000 ns

                                    BTR = 14200 ns   BTR = 45000 ns

                            Gate control   Time interval   Gate control   Incr schedule

                            OOCCCCCC   1000   CCCOCCCC   1000

                            OOOOCCCC   500   CCCCOCCC   2000

                            CCCCOOCC   2200

                            CCCCCCOO   300   Fifth
                                                                iteration
                                                              truncated at
                                                                1800 ns
```

**Figure 470. Switching to new list by extending the current list**

**Table 644. Switching to new list by extending the current list**

```text
Current time   Gate control applied   Accumulator value   BTR (with updates)

38200   OOCCCCCC   1000   38200

39200   OOOOCCCC   1500   38200

39700   CCCCOOCC   3700   38200

41900   CCCCCCOO   4000   38200

42200   OOOOOOOO   0   44200

45000   CCCOCCCC   1000   45000

46000   CCCCOCCC   3000   45000

48000   OOOOOOOO   0   51000
```

#### 76.9.12.4 Impact of Transmit Scheduling Algorithms on EST  <sub>(PDF p.3941)</sub>

When EST is used in isolation, the Gate Control List manages the final open/close state of the Queues along with the checks carried out by the Transmission Selection Algorithm in MTL. As the Gate Controls operate on a predefined repetitive schedule, it is recommended to use Strict Priority or Credit Based Shaper (CBS) scheduling algorithms. Other algorithms such as the Weighted Round Robin (WRR), Deficit Weighted Round Robin (DWRR) and Weighted Fair Queuing (WFQ) implement masking of the queues based on the current winning queue. The algorithm is applied only among the group of queues that open simultaneously. To ensure Queues whose gates are "Open" get priority, these algorithms are modified to treat "gate open" queues and "gate closed" queues as separate groups giving priority to gate open queues. For example, consider 4 queues (Q3, Q2, Q1, Q0) with weights 4:3:2:1; Q3 and Q2 are in Open state in slot one slot, while Q1 and Q0 are in Open state in another slot. In this case, the scheduler works as follows:
1. In the first slot, the Q3 and Q2 are serviced in the ratio of 4:3 for the duration the slot is open.
2. In the second slot, the queues Q1 and Q0 are serviced in the ratio of 2:1.
3. Fresh arbitration is started every time a slot is opened. In other words, the traffic does not get distributed in the intended ratio of 4:3:2:1; but as two groups with different ratios and only for the duration of the slot when the gates are open continuously

NOTE See Programming guidelines for EST

### 76.9.13 Frame preemption (FPE)  <sub>(PDF p.3941)</sub>

Frame preemption breaks the interfering frame into smaller fragments. Therefore, the guard band needs to be only as large as the largest possible interfering fragment instead of the largest possible interfering frame. During the guard band, only the frames that can complete the transmission of the entire frame before the next gate close event are permitted. This ensures that the high priority traffic can always start at the beginning of the window reserved for it. Preemption allows one or more higher priority (express) frames to interrupt the transmission of a lower priority (preemptable) frame; the preemptable frame transmission is resumed and completed after the express frame transmission is complete. To support frame preemption, the following two abstractions of the MAC are used:
- A preemptable MAC, called pMAC, which carries the preemptable traffic.
- An express MAC, called eMAC, which carries the express traffic. In the implementation, only parts of the MAC that holds the state during preemption is replicated and represented as pMAC and eMAC. The MAC uses the following two ways to puts on hold, the transmission of the preemtable traffic, in the presence of express traffic:
- The MTL scheduler interrupts the preemptable traffic that is currently being transmitted. When the preemption capability is active, the MAC interrupts the transmission and reception of preemptable frames. A preempted fragment can be followed by zero or more express frames, before the continuation fragments. The preemptable frame can be fragmented any number of times, however, the minimum final and non-final fragment length criterion must be is met. However, interleaving of more than 1 preemptable packet is not permitted. This implies that if a preemptable packet is fragmented by an express packet, another preemptable packet cannot be transferred until all the remaining fragments of the first preempted packet are transferred.
- The MTL scheduler prevents starting the transmission of preemptable traffic. When the preemption capability is inactive, the pMAC entity is disabled and only express traffic is transmitted or received. Frame preemption feature can be enabled by setting EFPE field of the MAC_FPE_CTRL_STS register. If you are unable to schedule fragmented packets after a certain number of attempts because of some reason, there is a possibility that the remaining fragmented packets are dropped. For this, software can program MTL_EST_Control[LCSE] to increase number of iterations or MTL_EST_Control[DFBS] to disable dropping of packet.

#### 76.9.13.1 GCL Modification to Support FPE  <sub>(PDF p.3942)</sub>

In the EST-only configuration, the GCL entry has up to 24 bits of Time Interval and up to 8 high order bits representing the Gate Open/Close state requirements as shown in the following figure.

```text
                                                      Gate control   Time interval (ns)
                                                      (up to 8 bits)   16, 20 or 24 bits

                                                      OOCCCCCC   T0

                                                      OOOOCCCC   T1

                                                      CCCCOOCC   T2

                                                      CCCCCCOO   T3

                                                             |   |

                                                             |   |

                                                      OCOCOCOO   T126

                                                      OOOOCCCC   T127
```

**Figure 471. Gate Control List When FPE is Disabled**

EST only supports SetGate operation, which implies that the gates are set to either open or close at a given time interval. However, when both Frame Preemption (FPE) and EST are enabled, the GCL also supports Set-and-Hold-MAC and Set-and-Release-MAC operations, in addition to the SetGate operation. To enable the support of hold and release operations, the format of the GCL is slightly changed while configuring and enabling the FPE. The first Queue (Q0) is always programmed to carry preemption traffic and therefore it is always Open. The bit corresponding to Q0 is renamed as Release/Hold MAC control. The TX Queues whose packets are preemptable are indicated by setting the PEC field of the MTL_FPE_CTRL_STS register. The GCL bit of the corresponding Queue are ignored and considered as always "Open". So, even if the software writes a "0" ("C"), it is ignored for such queues.

```text
                                           Gate control   Release or hold   Time interval (ns)
                                           (up to 7 bits)   indication   16, 20 or 24 bits

                                            CCCOOOO   0   T0

                                            CCCCOOO   0   T1

                                            OCCCOOO   1   T2

                                            COCCOOO   1   T3

                                            CCOCOOO   1   T4

                                            CCCOOOO   0   T5

                                            CCCCOOO   0   T6
```

**Figure 472. Gate Control List When FPE is Enabled**

When the Release/Hold bit transitions from a '0' to '1', a Set-and-Hold-MAC operation is performed. This marks the cease of the preemptable traffic. This is achieved by sending a Hold request to MTL "ha" ns in advance (where ha is the time interval mentioned in the Hold Advance (HADV) field of the MTL_FPE_Advance register). When the Release/Hold bit transitions from a '1' to '0' a Set-and-Release-MAC operation is performed. This marks the resuming of the preemptable traffic. This is achieved by sending a Release request to MTL "ra" ns in advance (where ra is the time interval mentioned in the Release Advance (RADV) field of the MTL_FPE_Advance register). The preemptable traffic is blocked for the time duration the Release/Hold bit is set to a '1' in the Gate Control List.

#### 76.9.13.2 Impact of Preemption on CBS  <sub>(PDF p.3942)</sub>

In Credit Base Shaper(CBS), the definition of "Transmit" is as follows:

- TRUE for the duration of frame transmission from the queue.
- FALSE when frame transmission from the queue is complete.
- When CBS algorithm is used along with frame preemption, the value of "Transmit" is TRUE only while the frame is being transmitted by the MAC. If the frame transmission is delayed or interrupted (for instance, a preemptable frame transmission is interrupted to allow the transmission of an express frame from a different queue, or the start of express frame is delayed because a preemptable frame is being transmitted) the value of "Transmit" is FALSE until transmission of the frame commences or is resumed. Also, the value of "Transmit" is FALSE during the transmission of any overhead that is a consequence of frame preemption. For example, additional frame overhead (mCRC, Fragment Count) that is added to the preemptable frame. At any given time, if there are no frames in the queue, and the value of Transmit is FALSE, and credit is positive value, the credit value is set to zero if here is no preemptable frame from the queue for which transmission is in progress but has been interrupted.

#### 76.9.13.3 mPacket Format  <sub>(PDF p.3943)</sub>

When the preemption capability is active, MAC sends mPackets to the PHY. An mPacket can be one of the following:
1. A express packet
2. A preemptable packet
3. An initial fragment of a preemptable packet
4. A continuation fragment of a preemptable packet Start mPacket Delimiter (SMD) The value of the SMD indicates whether the mPacket contains an express packet, the start of a preemptable packet (initial fragment or complete packet), or any of continuation fragments of a preemptable packet. Following table shows the valid SMD values.

**Table 645. Possible SMD Values of mPacket**

```text
mPacket Type   Notation   Frame Count   Value

verify packet   SMD-V   -   0x07

respond packet   SMD-R   -   0x19

express packet   SMD-E   -   0xD5

preemptable packet start   SMD-S0   0   0xE6

                                                     SMD-S1   1   0x4C

                                                     SMD-S2   2   0x7F

                                                     SMD-S3   3   0xB3

continuation fragment   SMD-C0   0   0x61

                                                     SMD-C1   1   0x52

                                                     SMD-C2   2   0x9E

                                                     SMD-C3   3   0x2A
```

frag_count

A frag_count is a modulo-4 counter that increments for each continuation fragment of the preemptable packet. The frag_count protects against mPacket reassembly errors by enabling detection of the loss of up to 3 packet fragments. The frag_count field is present only in mPackets with SMD-C notation (continuation fragment). The frag_count is zero in the first continuation fragment of each preemptable packet.

**Table 646. Possible frag_count Values**

```text
frag_count   Value

0   0xE6

1   0x4C

2   0x7F

3   0xB3
```

mData The contents of the packet from the MAC, starting with the first byte after the SFD to the last byte before the FCS are sent in the mData fields of one or more mPackets for that frame. The minimum size of the mData field is 60 bytes. CRC The CRC field contains a cyclic redundancy check (CRC) and has an indication of the final mPacket of a frame. In the final mPacket of a frame, the CRC field contains the last 4 octets of the MAC frame (the FCS field). For other mPackets, the CRC field contains an mCRC value. The mCRC is calculated on the octets of the packet from the first octet of the frame (the octet following the SFD of preemption frames) to the last octet of the packet transmitted in that mPacket by performing an XOR of the calculated 32 bit CRC value of the fragment and a value of 0x0000FFFF. Summary of Packet Formats
- Express Packet: 7bytes of PREAMBLE, SMD-E, Data, and CRC
- Complete Preemptable Packet: 7 bytes of PREAMBLE, <Current Preemptable packet SMD>, Data, CRC
- Initial Fragment (non-final) of Preemptable Packet: 7 bytes of PREAMBLE, <Current Preemptable packet SMD>, Data, mCRC
- Continuation fragments (non-final) of Preemptable packet: 6 bytes of PREAMBLE, <Current Preemptable continuation fragment SMD>, <Current Preemptable continuation fragment FC>, Data, mCRC
- Final fragment of Preemptable packet: 6 bytes of PREAMBLE, <Current Preemptable continuation fragment SMD>, <Current Preemptable continuation fragment FC>, Data, CRC

**Table 647. Current and Previous SMD Values**

```text
Previous Preemptable packet SMD   Current Preemptable packet SMD

SMD-S0   SMD-S1

SMD-S1   SMD-S2

SMD-S2   SMD-S3

SMD-S3   SMD-S0
```

**Table 648. Current and Previous SMD Values**

```text
                     Previous
Previous Preemptable Preemptable   Current Preemptable continuation   Current Preemptable continuation
fragment SMD   fragment FC   fragment SMD   fragment FC

SMD-S0   NA   SMD-C0   FC0

SMD-S1   NA   SMD-C1   FC0

SMD-S2   NA   SMD-C2   FC0

SMD-S3   NA   SMD-C3   FC0

SMD-C0   FC0   SMD-C0   FC1

SMD-C0   FC1   SMD-C0   FC2

SMD-C0   FC2   SMD-C0   FC3

SMD-C0   FC3   SMD-C0   FC0

SMD-C1   FC0   SMD-C1   FC1

SMD-C1   FC1   SMD-C1   FC2

SMD-C1   FC2   SMD-C1   FC3

SMD-C1   FC3   SMD-C1   FC0

SMD-C2   FC0   SMD-C2   FC1

SMD-C2   FC1   SMD-C2   FC2

SMD-C2   FC2   SMD-C2   FC3

SMD-C2   FC3   SMD-C2   FC0

SMD-C3   FC0   SMD-C3   FC1

SMD-C3   FC1   SMD-C3   FC2

SMD-C3   FC2   SMD-C3   FC3

SMD-C3   FC3   SMD-C3   FC0
```

#### 76.9.13.4 Transmit Preemption  <sub>(PDF p.3945)</sub>

When FPE is enabled (setting EFPE=1 in MAC_FPE_CTRL_STS register), the MTL preempts a preemptable frame, when a "hold" request is asserted (EST/Qbv configured and enabled) express frames are available for transmission, that is, frame is present in MTL FIFO and is qualified for arbitration, after ensuring that the minimum mPacket mData field size is met. Therefore, preemption occurs only if at least 60 bytes of the preemptable frame have been transmitted and at least 64 bytes (including the frame CRC) remain to be transmitted. The earliest starting position of preemption is controlled by the AFSZ field of the MTL_ FPE_CTRL_STS Register. Preemption does not occur until at least 64 * (1+ AFSZ) - 4 bytes of the preemptable frame have been sent.

When preemption occurs, all the preemptable queues are blocked and only the express queues are allowed to arbitrate (if more than one express queue has traffic) and transmit. Continuation fragment of the preempted frame is the first frame to be transmitted after "release" request is asserted (EST/Qbv configured and enabled) and all the express traffic transmission completes.

NOTE All the PTP packets should be transmitted as express packets

MTL communicates the following frame-type information to the MAC using a 2-bit preemption control signal on the MTI interface qualified by SoF and EoF.
- Express Frame
- Preemption Frame (Full or Fragment)
- Continuation Fragment (non-Final or Final)

**Table 649. Preemption Control Values on MTI Interface for Various Frame Types**

```text
Qualifier   Preemption Control Value   Frame Type

SoF   00   Start Express

SoF   01   Start Preemption

SoF   10   Continuation Fragment

SoF   11   Reserved

EoF   00   End of Frame

EoF   01   End of Fragment
```

MTL should wait for the previous fragment status to be received before resuming the continuation fragments of a preempted frame. Fragment status is described in detail in the Tx Fragment Status section.

##### 76.9.13.4.1 MAC Tx Preemption  <sub>(PDF p.3946)</sub>

MAC supports preemption by implementing the functionality needed to generate the mPackets as described in “mPacket Format”. Based on the Preemption Control value received on the MTI interface (qualified with SoF and EoF), MAC determines the frame type (shown in the above table 'Preemption Control Values on MTI Interface for Various Frame Types') and generates mPackets accordingly. When the preemption capability is active, MAC replaces the SFD of a preemption packet with an SMD-S value. A 2-bit rolling frame count is encoded in the SMD-S value. The SMD-E value is the same as the SFD value so the SFD of an express packet does not need to be replaced.

###### 76.9.13.4.1.1 Tx Fragment Status  <sub>(PDF p.3946)</sub>

MAC sends Tx fragment status to indicate successful transmission of fragmented mPackets. In case of a transmission error (underflow, jabber, and so on) the frame status is sent (and not a fragment status) with an error indication along with all other relevant status fields. In case of receiving an error status for a transmitted fragment, the MTL drops the remaining fragments and does not send any more continuation fragments.

#### 76.9.13.5 Receive Preemption  <sub>(PDF p.3946)</sub>

##### 76.9.13.5.1 MAC Receive Preemption  <sub>(PDF p.3947)</sub>

When FPE is enabled, the MAC Receiver passes the incoming packets and differentiates between Express packets and preemptable packets. An SMD containing an SMD-E indicates express packet, and SMD containing an SMD-S indicates the first mPacket of a preemptable packet. If an mPacket containing an SMD-S is received when MAC has not completed receiving the previous preempted packet, MAC sets a CRC Error status for the previously received partial packet. When an SMD-S is detected, MAC records the frame count indicated by the SMD and then begins sending data on the MRI interface. The MAC checks the last four bytes of the mPacket . If the last four bytes of the mPacket do not match CRC, that indicates the end of the packet with or without a CRC error as per the CRC check result. If the last four octets of the mPacket match, that indicates that the packet was preempted. An SMD containing an SMD-C indicates an mPacket that continues the data for a preempted packet. Upon receiving an SMD value of SMD-C, MAC checks the following:
1. A preempted packet is in progress
2. The frame count indicated by the SMD matches the frame count of the packet in progress
3. The frag_count value indicates the next fragment count. If any of the above check fails, the mPacket is discarded and MAC sets a CRC Error status for the partially received packet. If all the checks pass, the next fragment count is incremented modulo 4. When a packet is preempted, the MAC saves the state of the partially received packet (filter check status, timestamp, length fields etc.) and will be able to process any received Express packets before the continuation fragment is received. The MAC Receiver sends a "dummy status" for all the mPacket fragments successfully received and sends the Rx status with the final fragment. If an error is detected during any of the fragments the Rx status is sent and the fragment is marked as final fragment. All subsequent continuation fragments received for this packet are dropped in the MAC. The MAC communicates the following frame type information to the MTL using a 2-bit preemption control signal.
1. Express Frame
2. Preemption Frame (Full or Fragment)
3. Continuation Fragment (non-Final or Final)

**Table 650. Preemption Control Values on MRI Interface for Various Frame Types**

```text
Qualifier   Preemption Control Value   Frame Type

SoF   00   Start Express

SoF   01   Start Preemption

SoF   10   Continuation Fragment

SoF   11   Reserved

EoF   00   End of Frame

EoF   01   End of Fragment
```

###### 76.9.13.5.1.1 Data Alignment  <sub>(PDF p.3947)</sub>

When a received frame cannot be fragmented on any byte boundary, MAC retains the unaligned bytes of data in the previous fragment and resends them with the next fragment as shown in the following figure.

MRI data width - 32-, 64-, or 128-bit wide

```text
-------   X6   X5   X4   X3   X2   X1   Packet fragmented at X3
```

Unaligned fragment

```text
                                                                                            End of fragment
                                                                  X3   X2   X1
                                                                                              Byte En = 2

                              -------   X6   X5   X4   X3   X2   X1   Start of continuation fragment
```

**Figure 473. Data Alignment Feature of MAC**

###### 76.9.13.5.1.2 MTL Receive Preemption  <sub>(PDF p.3948)</sub>

The MTL Rx must have at least 2 Rx queues to support FPE function as the preemptable packets and the express packets must be routed to separate Rx queues. The destination Rx queue of a received packet is controlled by MAC_RxQ_Ctrl[n] registers. Program these registers such that Preemptable traffic and express traffic are not routed to the same Rx queue. As the queue mapping for tagged packets is based on VLAN user-priority field, this implies that priority of preemptable and express packets are mutually exclusive. In other words, packets of a certain priority (traffic class) are either express or preemptable but cannot be both. For the preemptable frames, in addition to the PSRQ (Priority Selected in Rx queue) based queue routing, a programmable "Frame Preemption Residue Queue" (FPRQ) is supported to route all other Preemption Packets received (Untagged, SA/ DA or VLAN Filter Fails forwarded due to RA being set or VTFE being reset).

**Table 651. Preemption Control Values on MRI Interface for Various Frame Types**

```text
Preemption Packet Type   Queue Routing

AV Tagged Packets passing the SA/DA and VLAN filters   PSRQ*

DCB/Generic Tagged Packets passing the SA/DA and VLAN filters   PSRQ**
```

Tagged Packets failing the SA/DA and VLAN filters without setting the Receive All (RA = 0) or setting Dropped VTFE = 1

```text
All other packets OR when RA = 1   FPRQ
```

###### 76.9.13.5.1.3 MTL Receive Arbitration  <sub>(PDF p.3948)</sub>

On the ARI Interface, data is fetched from the MTL Rx FIFO based on the arbitration selected in the MTL_Operation_Mode register. Frame based arbitration can be used only when all the MTL Preemption Queues are operating in Store and Forward mode, else there will be loss of bandwidth on the ARI interface because all the fragments of a preemptable packet is not available. Therefore, any express packets received between the fragments are blocked until all the fragments are received and transferred; this defeats the purpose of express traffic. When operating in either Threshold (cut through) or Store and forward modes of operation, PBL based arbitration is recommended over Frame based arbitration. In case of PBL based arbitration, the watermark check is always performed and the arbitration/ transfer of data in terms of chunks of "PBL" size of data which is almost similar to the concepts of "fragments". Therefore the express queue packets get blocked for less time as well as the ARI interface transfers the data without loss of efficiency.

#### 76.9.13.6 Verify and Respond mPackets  <sub>(PDF p.3949)</sub>

When FPE function is present, the MAC can receive and detect the Verify and Respond mPackets, even when FPE is not enabled by software. When MAC detects valid Verify/Respond mPackets, it notifies the software by setting the RVER and RRSP fields of MAC_FPE_CTRL_STS register respectively. Optionally an interrupt can be generated. As such packets have empty (all-zero) data payload, they are dropped inside the MAC and not forwarded to the MRI. Software can set the SVER and SRSP fields of MAC_FPE_CTRL_STS register to request MAC to transmit Verify and Respond mPackets respectively. Upon successful transmission of these frames, MAC clears the SVER/SRSP bits and sets the TVER & TRSP fields of MAC_FPE_CTRL_STS register. Optionally an interrupt can be generated when these events occur. Software must ensure that frame preemption verify and response packet are not triggered at the same time. Trigger either of the packets and then wait for its completion before triggering another packet.

#### 76.9.13.7 Frame Preemption and MMC Counter and Interrupt Registers  <sub>(PDF p.3949)</sub>

The following MMC counters and associated Interrupt registers are instantiated/present in the MAC when Frame Preemption feature is enabled.

**Table 652. MMC Counters and Associated Interrupt Registers**

```text
Frame Assembly
Error Counter   Description   Associated MMC Counter

Frame Assembly   A 32-bit counter that provides the number of MAC frames MMC_Rx_Packet_Assembly_Err_Cntr
Error Counter   with reassembly errors on the Receiver, due to mismatch
                           in the Fragment Count value.

Frame SMD   A 32-bit counter that provides the number of received  MMC_Rx_Packet_SMD_Err_Cntr
Error Counter   MAC frames rejected due to arriving with an SMD-C when
                           there was no preceding preempted frame.

Frame Assembly   A 32-bit counter that provides the number of MAC frames MMC_Rx_Packet_Assembly_Ok_Cntr
OK Counter   that were successfully reassembled.

MAC Rx   A 32-bit counter that provides the number of additional   MMC_Rx_FPE_Fragment_Cntr
Fragment Counter   mPackets received due to preemption.

MAC Tx   A 32-bit counter that provides the number of additional   MMC_Tx_FPE_Fragment_Cntr
Fragment Counter   mPackets transmitted due to preemption.

Hold Request Counter   A 32-bit counter that maintains the count of number of   MMC_Tx_Hold_Req_Cntr
                           times a hold request is given to MAC.
```

##### 76.9.13.7.1 Additional Registers Associated With MMC Interrupts  <sub>(PDF p.3949)</sub>

Following are the additional registers associated with MMC interrupts for the MMC error counters:
- MMC_FPE_Tx_Interrupt
- MMC_FPE_Tx_Interrupt_Mask
- MMC_Rx_Interrupt
- MMC_FPE_Rx_Interrupt_Mask

### 76.9.14 Time-Based Scheduling  <sub>(PDF p.3949)</sub>

Time-based scheduling feature is suitable for traffic whose periodicity and rate are predictable. To improve the quality-of-service of such traffic,

- The transmit DMA fetches the packet from the host memory for transmission at designated time. This helps the software to setup the Transmit descriptors in advance even before packet is ready/available. It reduces the overhead on the software and avoids constant monitoring of the time and preparing descriptors just in time when the packet is targeted to be transmitted.
- The MAC transmits the packet only at the designated/pre-determined time even if the packets are fetched in advance. This helps in maintaining a constant transmission rate that can be consumed by the receiver station; therefore avoiding congestion and excessive buffering in the network. The time-based scheduling feature supports fetching and launching an Ethernet packet at (or after) a pre-determined time. The time-based scheduling is supported only in the following modes/configurations:
- Full duplex mode
- Link speed is 100Mbps or higher The following figure shows the time-based scheduling flow.

Fetch the first enhanced normal descriptor

If LTV = 1, compute fetch time based on launch time

If LTV = 1, wait for system time ≥ fetch time

Read packet data from system memory and push the data into the MTL FIFO

Close the descriptor

```text
                   No
LD = 1 ?   Fetch the next transmit descriptor
```

Yes

End of descriptor ring

Wait for transmit poll demand

**Figure 474. Time-Based Scheduling Flow**

Following are the definitions specific to the time-based scheduling feature:

#### 76.9.14.1 Launch time  <sub>(PDF p.3950)</sub>

The time beyond which MTL can schedule the packet for transmission. The launch time resets after the transmission of one frame. These are the two formats of the launch time.

Normal or absolute format: In this format, the launch time is interpreted in the normal or absolute format if the ESTM bit of the MTL_TBS_CTRL register is set to 0. The launch time is a 32-bit value, where most-significant 8-bits represent the time in seconds and the rest 24-bits represent the time in 256 ns. The launch time is compared against the IEEE 1588 based system or PTP time (bits[39:8]) and rolls over after 256 seconds. The maximum value of the lower 32-bits of system time is 999,999,999 decimal (0x3B9AC9FF) and it wraps to 0 when reaching this value (representing a full second). Therefore, the maximum value of the lower 24-bits of the launch time (after multiplying by 256) must be 0x3B9AC9. As the maximum value of launch time is 256 seconds,
- Launch time is greater than current system time when its value is between system time[39:8] and System time[39:8] + 128 sec.
- Launch time is less than current system time when its value is between System Time[39:8] + 128sec and System Time[39:8] + 256 sec, because this is a modulo 256 computation. EST or offset format In this format, the launch time is a offset value relative to the time which the BTR of the GCL list provided in the GCL slot number (GSN) indicates. The value in the BTR is always updated to the start time of the current loop of the GCL. For each packet, the GSN value and the launch time value are specified in the enhanced transmit descriptor in the DMA configurations, or as control word in the MTL configurations. The launch time offset is a 32-bit value; the upper 8-bits represent the time in seconds and the rest 24 bits represent the time in 256 ns, which is added to the BTR value corresponding to GCL slot number. The value of the launch time offset must be smaller than the value of the cycle time (specified in the CTR register that is implemented when EST is enabled). If the CTR is greater than or equal to 1s, the maximum value of the lower-24 bits of launch time offset must be 999,999,999 decimal (0x3B9AC9FF). In this format, the launch time is a 64-bit value, which is interpreted as, Launch time = Launch GSN BTR[63:0] + (Launch time offset[31:0] << 8), which is compared with the system time [63:0]. GSN BTR is the Base Time value at which the Launch GSN loop started execution. GCL slot number (GSN) A modulo 16 count of the GCL loop count is implemented and it is known as GSN. The count is incremented for every new GCL loop. Installation of new GCL list does not impact the count. Read MTL_EST_Status[CGSN] to obtain the current GCL slot number. The maximum value of GSN is 15. Therefore the GSN values between MTL_EST_Status[CGSN] and MTL_EST_Status[CGSN]+8 represent current or future slots and all other GSN values are interpreted as elapsed slots or past slots. So, for the correct interpretation of time, GSN value must be between MTL_EST_Status[CGSN] and MTL_EST_Status[CGSN]+8.

#### 76.9.14.2 Launch expiry time  <sub>(PDF p.3951)</sub>

Normal or Absolute Mode In this mode, when MTL_TBS_CTRL[LEOV] = 1, MTL_TBS_CTRL[LEOS] determines the maximum amount of time a frame is eligible for launch, starting from the time the frame becomes eligible for launch. The launch expiry offset is a 24-bit value defined in 256 ns units, with a maximum possible value of 999,999,999 ns (0x3B9AC9FF). Launch expiry time = (Launch time[39:8] + LEOS[32:8]) * 256 ns The packet with a specific launch time is considered as eligible for transmission when the launch time is less than the system time and (if MTL_TBS_CTRL[LEOV] = 1) the system time is less than the launch expiry time. When the system time is greater than the launch expiry time, the frame is categorized as expired and it drops from the MTL FIFO.

NOTE
- For correct interpretation and meaningful operation, the fetch, launch, and launch expiry time must never set to a value larger than the Current system time + 128 sec; such a value is interpreted as time that has already elapsed.

- In Full Duplex mode, the frames dropped from the MTL FIFO have error summary (Bit 15) and excessive deferral (bit 3) of TxStatus set.

EST/Offset Mode In EST mode, when MTL_TBS_CTRL[LEOV] = 1, MTL_TBS_CTRL[LEGOS] and MTL_TBS_CTRL[LEOS] determines the maximum amount of time a frame remains eligible for launch, starting from the time the frame becomes eligible for launch. Launch Expiry Offset = (LEGOS: LEOS) LEGOS holds the GSN offset (multiples of CTR time) and LEOS holds maximum value of CTR (sub CTR values) in ns. Launch expiry offset is a 24-bit value defined in the units of 256 ns, with a maximum possible value of the smaller of 999,999,999 ns or CTR-1 ns. The Launch expiry GSN is computed as follows: Launch expiry GSN = (Launch GSN + LEGOS + CCMA) where, CCMA is the CTR carry due to modulo addition. This value is 1 if ((Launch time offset + LEOS) << 8) is equal to or greater than CTR. When CCMA = 1, Launch expiry offset = (Launch time offset+ LEOS) - CTR When CCMA = 0, Launch expiry offset = (Launch time offset + LEOS). Launch expiry time = Launch expiry GSN BTR [63:0] + Launch expiry time offset. When MTL_TBS_CTRL[LEOV] is not 1, the launch expiry time is not checked. When MTL_TBS_CTRL[LEOV] = 1, and
- the system time is greater than the launch expiry time, the frame drops from MTL FIFO. Then the frame is considered as expired.
- the launch time is smaller than the system time and the launch expiry time is greater than the system time, then the frame is considered eligible for launch.

NOTE
- Max value of MTL_TBS_CTRL[LEGOS] is 7. This indicates that when MTL_TBS_CTRL[LEOV] = 1, the frame has a maximum life time of <8 GCL loop iterations after it becomes eligible for launch.

- The slot number of the first GCL list that executes each time after EST is enabled, is zero.

#### 76.9.14.3 Fetch time  <sub>(PDF p.3952)</sub>

This accounts for all possible delays in the DMA fetch operation and ensures that the frame is present in the MTL FIFO before the launch time. If DMA_TBS_CTRL[FTOV] is 1, it indicates the fetch time for each packet. If DMA_TBS_CTRL[FTOV] is not 1, it indicates that the fetch time offset is not valid and DMA fetches packets without any time constraints.

Normal/Absolute mode In this mode fetch time is derived or calculated by reducing the time specified in DMA_TBS_CTRL[FTOS] from the given launch time. In Normal mode, the fetch launch time is computed as: Fetch Time[39:8] = (Launch Time[39:8] - FTOS[31:8])

The fetch time is 32-bits and is compared against the system time[39:8] to determine whether it is eligible for fetching the frame:
- The fetch time is defined as greater than system time if the fetch time is in the range of system time[39:8]" and system time[39:8] + 128 sec. The frame is considered as not-eligible for fetch.
- The fetch time is defined as smaller than the system time if the fetch time is in the range of system time[39:8] + 128 sec and system time[39:8] + 256 sec. The frame is considered as eligible for fetch. This is a modulo 256 computation.

EST/Offset mode In this mode, the fetch GSN offset (DMA_TBS_CTRL[FGOS]) provides the slot number offset to deduct from the launch GSN. In this case the FTOS value must be smaller than 999,999,999 ns or CTR-1 ns. If (Launch time offset >= FTOS): Fetch time offset = ((Launch time offset - FTOS) * 256ns) CBFS(CTR borrow for fetch subtraction) = 0 If (Launch time offset < FTOS) Fetch time offset = CTR + ((Launch time offset - FTOS) * 256ns) CBFS (CTR borrow for fetch subtraction) = 1 The fetch GSN is computed as follows: Fetch GSN = Launch GSN - FGOS - CBFS Fetch time = Fetch GSN BTR[63:0] + Fetch time offset The frame is eligible for DMA fetch when the fetch time is smaller than the system time.

DMA operations sequence This is the sequence of operation when FTOV = 1:
1. Fetch the first enhanced normal descriptor (FD = 1).
2. Compute the fetch time on the basis of the launch time and wait for the system time to be greater than fetch time, if LTV = 1 and fetch is enabled.
3. Read the frame (data) from the host memory and transfer to MTL FIFO.
4. Close the normal descriptor.
5. Fetch the next normal descriptor (if the previous descriptor was not the last).
6. Repeat steps 4 to 6, until the last descriptor of the frame (LD = 1). After the last descriptor of a frame, program the next enhanced normal descriptor with a new launch time and with LTV = 1. Otherwise, process the subsequent frames without any time restrictions. See Programming the launch time in time-based scheduling for more information.

## 76.14 Automotive Safety Features  <sub>(PDF p.3961)</sub>

This section and all its sub-sections are Synopsys Proprietary. Used with permission. IP supports the automotive safety feature.

### 76.14.1 Error Correction Code (ECC) Protection for Memories  <sub>(PDF p.3961)</sub>

The Error Correction Code (ECC) block can correct single-bit error and detect double-bit error. At the write interface, ECC checkbits are generated by computing ECC on the contents of the data bus and respective address is appended with the data that is written to the memory. At the read interface, ECC checkbits are recomputed on the content of the read data and the respective address is compared with the received checkbits in the memory. Following figure shows the block diagram of ECC protection for memories

Module single-port SRAMs

```text
                                      Write   Read
                                  interface   interface

                                    ECC check bits   ECC error
                                      generation   detection/correction
```

GMAC

**Figure 475. Block Diagram of ECC Protection for Memories**

#### 76.14.1.1 Handling the Address Mismatch  <sub>(PDF p.3961)</sub>

The ECC is calculated over the sum of memory data and memory location address. However only data is written in the memory along with the ECC(address is excluded). On the read interface, the ECC is checked over the sum of memory DATA, memory ECC, and Internally generated address. When an ECC correctable error is detected over the range of the address bit position, it is treated as an uncorrectable error. This is because data might have been read from a different location.

#### 76.14.1.2 Diagnostic Support for the Error Management  <sub>(PDF p.3961)</sub>

Following statistics are provided for monitoring the error behavior on each of the memory blocks.

- Error status provided to management — A separate status for correctable, uncorrectable, and address mismatch is specified in the MTL_EC- C_Interrupt_Status register. — Memory locations at which correctable and uncorrectable errors are detected is specified in the MTL_ECC_Err_Addr_Status register. In addition, a control bit (MEEAO field of MTL_ECC_Control register) decides, whether the first errored memory address is reported or the latest errored memory address is reported. — MTL_ECC_Err_Cntr_Status register has separate counters to count the number of correctable and uncorrectable errors
- Interrupts provided to management — Separate interrupts are generated for correctable and uncorrectable errors. — sbd_sfty_ue_intr_o interrupt is generated when uncorrectable errors are detected and these errors cannot be masked. — sbd_sfty_ce_intr_o interrupt is generated when correctable errors are detected. The module sets the respective interrupt enable bits (in the DMA/MTL_ECC_Interrupt_enable register). — To find the root cause of the error, read the DMA/MTL_Safety_Interrupt_Status and DMA/MTL_ECC_Interrupt_Status registers. — To clear the interrupt, write 1 in the respective interrupt status bit in DMA/MTL_ECC_Inter-rupt_Status registers.

NOTE
- The status/counters/interrupts are generated per memory.

- MTL Tx and Rx memory is logically divided into multiple queues. But, ECC diagnostics (status/counter/ interrupts) are common to all queues.

#### 76.14.1.3 ECC Error Injection Capabilities  <sub>(PDF p.3962)</sub>

IP supports error injection capabilities for each memory. The position where the errors are injected in the data word or address is based on EIM/BLEI field of MTL_DPP_ECC_EIC register and 3 control bits of the MTL_DBG_CTRL/MTL_EST_GCL_Control register. For each memory, 4 control bits and 8 error locations bits are provided to inject errors:
- 1 bit to enable error injection (EIEE/ESTEIEE field of MTL_DBG_CTRL/MTL_EST_GCL_Control register)
- 1 bit to enable address error injection (EIAEE/ESTEIAEE field of MTL_DBG_CTRL/MTL_EST_GCL_Control register)
- 1 bit to enable data or ECC-bit error injection (EIM field of MTL_DPP_ECC_EIC register)
- 8 bits to indicate the bit location of error injection (BLEI field of MTL_DPP_ECC_EIC register)
- 1 bit to indicate the type of error to be injected (EIEC/ESTEIEC field of the MTL_DBG_CTRL/MTL_EST_GCL_Control register) — 0: insert 1-bit error — 1: insert 2-bit error For the 2-bit error injection, both BLEI and EIEC/ESTEIEC fields are used for the various error injection types; ECC bits, Data bits, and Address bits. The control bit descriptions for
- MTL Tx/Rx and DMA TSO memory are specified in the MTL_DBG_CTL register.
- MTL EST memory is specified in the MTL_EST_GCL_Control register.
- Rx parser memory is specified in the MTL_RXP_Indirect_Acc_Control_Status register.
- Descriptor fetch memory control is specified in the MTL_DBG_CTL register.

NOTE While using debug mode for ECC error injection,

- There should be no traffic in the IP

- When multiple CSR writes are required for writing single data word into the memory, the application should ensure that all the CSR writes corresponding to one memory write maintains the same value for the error injection control word.

### 76.14.2 Finite State Machine(FSM) Parity and Timeout Protection  <sub>(PDF p.3963)</sub>

The FSM protection feature supports FSM parity and time out protection.

#### 76.14.2.1 FSM State Parity Protection  <sub>(PDF p.3963)</sub>

Odd parity is implemented on all the FSM state register bits. Parity is monitored for every clock, after the reset is de-asserted. When a bit flips due to transient errors or permanent faults, the erroneous FSM is set to its default state and an uncorrectable error is indicated. When the FSM state parity protection is enabled, by setting PRTYEN field of MAC_FSM_Control Register, the FSM state error is indicated by setting the FSMPES field of the MAC_DPP_FSM_Interrupt_Status register. Also, the Safety Interrupt (sbd_sfty_ue_intr_o) is asserted when an FSM Error is detected. Error Injection mode is also supported for FSM parity error check. Program the Error Injection enable for the respective clock domain denoted by [23:16] bits of MAC_FSM_Control Register.

#### 76.14.2.2 FSM Timeout Protection  <sub>(PDF p.3963)</sub>

The FSM Timeout feature provides a mechanism to ensure that all FSMs in the module can complete a transaction and return to a known completion state (IDLE or any other state that indicates completion of a transaction/transfer) within the programmed timeout value. Program the TMR field of MAC_FSM_ACT_Timer register with a value that indicates the number of CSR cycles required to generate a 1 microsecond tic. This microsecond tic is internally used to generate the programmed timeout duration. Two timeout tics (normal mode timeout and large mode timeouts) are generated to provide flexibility to choose one per clock domain, by using the bits [31:24] of MAC_FSM_Control Register. Supported values for Timeout duration are 1us, 1.024ms, 16.384ms, 65.5536ms, 262.144ms, 1048.576ms (~1sec), 4194.304ms (~4s), 8.388s, 16.777s, and 33.554s which is based on the programmable bits NTMRMD, LTMRMD fields of MAC_FSM_ACT_Timer register. Interface timeouts are based on the normal mode tic generation; only the FSM timeouts depend on either normal or large tick selection.

**Figure 476. FSM Timeout Timing Diagram**

In the above figure, the timer ticks are generated based on the programmable timeout value. The timer ticks are synchronized and made available in all the clock domains that have the FSMs. At every timer tick, all the FSMs are monitored for being in active state (non-IDLE state, which indicates the FSM is actively processing transactions or hand-shakes) and an FSM active flag bit is set. The active flag bit is implemented for every FSM that is monitored for timeout. When the FSM reaches an IDLE or transaction completion state, the active flag bit of that FSM is reset. At the subsequent timer tick, all the FSMs’ active flag bits are monitored and any flag that is set indicates a timeout for that FSM. This process of setting the flag and checking at subsequent timer tick is repeated at every tick. Timeout Error Injection per clock domain is enabled by programming [15:8] fields of MAC_FSM_Control register. When Timeout error injection enable is set for a clock domain, the FSMs in that clock domain automatically timeout and generate an interrupt even without traffic. As error injection is a debug mode, TMR value need not indicate 1us, but can be programmed to a smaller value at which debug mode ticks are needed. FSM Timeout and Parity Error Injection modes can be used for testing at key-on/key-off. The FSM timeout status is specified in the [15:8] field of MAC_DPP_FSM_Interrupt_Status register as per the respective clock domains. One FSM timeout status bit is made available per clock domain. The safety interrupt (sbd_sfty_ue_intr_o) is asserted when the timeout error is set for any of the clock domains. IP does not attempt to recover from a FSM timeout condition and relies on the application to take the corrective action (resetting IP).

#### 76.14.2.3 Enabling FSM Parity and Timeout Protection  <sub>(PDF p.3964)</sub>

FSM timeout feature is enabled by setting the TMOUTEN field of MAC_FSM_Control register.

NOTE See Programming guidelines for FSM parity and timeout

### 76.14.3 Application/CSR Interface Timeout Protection  <sub>(PDF p.3964)</sub>

This feature provides timeout protection to the application/CSR Interface. All the interfaces which has the handshake mechanism monitored for potential hangs due to the external agent (Master/Slave/Interconnect/Application client) not responding to the requests/transfers initiated by the QoS. After the request is initiated the response arrival interval is monitored. If the response does not arrive within a programmed time (TMR field of MAC_FSM_ACT_Timer) the timeout is triggered, using similar trigger generation as explained in the Section FSM protection. The timeout is triggered when IP initiates SEQ, NON-SEQ and BUSY transfers on HTRANS[1:0]; and HREADY is not asserted by Slave within the programmed time. The Timeout status for the AHB master interface is set in the MSTTES field of the MAC_DPP_FSM_Interrupt_Status register. The Safety interrupt (sbd_sfty_ue_intr_o) is asserted when application timeout status is set. The hardware does not attempt to recover from Application/CSR Interface hangs and relies on software to take appropriate corrective action.

NOTE
- Protection is not needed for APB3 Slave interfaces because potential hangs can be only when IP does not respond to the requests. In such cases the IP internal protection logic (FSM timeout) detects such defects.

- Based on the time at which the transfer is initiated relative to the timer ticks, the timeout period could be any value between the programmed timeout and 2x times the programmed timeout.

- When an uncorrectable safety interrupt is issued and the read of the Interrupt status register returns all zeros, it implies that the CSR read is not functional. As soft reset of IP is not possible without the CSR access, and therefore, a hard reset of IP is recommended.

- See Programming guidelines for FSM parity and timeout .

### 76.15.5 Enhanced descriptor for time-based scheduling  <sub>(PDF p.3992)</sub>

This feature needs 32 bytes enhanced descriptors to enable on all the DMA channels that uses this feature (write 1 to EDSE bit of DMA_CH(#i)_TX_Control register). The structure of 32-byte descriptor for the context and the normal descriptor in read and write formats are described in the upcoming sections.

#### 76.15.5.1 Enhanced normal descriptor - Read (32-bit mode)  <sub>(PDF p.3992)</sub>

These fields are present in the first 16 bytes of the enhanced descriptor format of normal descriptor:
- LTV- Indicates that the launch time (LT) and GSN fields present in the descriptor are valid. The LTV must be = 1 only if the FD bit of the descriptor is not.
- GSN- Indicates the GCL slot number associated with the packet.
- LT- Indicates the launch time associated with the packet.

```text
31   11   8   0
```

GSN

```text
                                         LTV
                              ETDESC4   Reserved   LT [31:24]
                                                                                         [3:0]

                              ETDESC5   Launch time [23:0]

                              ETDESC6   Reserved

                              ETDESC7   Reserved

                               TDESC0   Header or buffer 1 address [31:0]

                               TDESC1   Buffer 2 address [31:0] or buffer 1 address [63:32]
                                         TTSE
```

Header or buffer 1

VTIR IOC

```text
                               TDESC2   Buffer 2 length [29:16]
                                                                                      length [13:0]
                                         OWN

                                                     Control [30:16]   Frame length [14:0]
                               TDESC3   Control [30:18]   Payload length [17:0]
```

**Figure 485. Enhanced normal descriptor - Read (32-bit mode)**

#### 76.15.5.2 Enhanced normal descriptor (Write, 32-bit mode)  <sub>(PDF p.3993)</sub>

```text
31   11   8   0
```

GSN LTV

```text
                              ETDESC4   Reserved   LT [31:24]
                                                                                         [3:0]

                              ETDESC5   Launch time [23:0]

                              ETDESC6   Reserved

                              ETDESC7   Reserved

                               TDESC0   Timestamp low

                               TDESC1   Timestamp high

                               TDESC2   Reserved
                                         OWN

                               TDESC3   Status [30:0]
```

**Figure 486. Enhanced normal descriptor write (32-bit mode)**

NOTE
- All the enhanced descriptors, example, assumes a 32-bit data width configurations. However, the same definitions are valid in 64-bit and 128-bit configurations.

- In both the write back formats, you cannot modify the extended 16 bytes. The remaining 16 bytes (TDESC0 to TDESC3) are written back per the previous 16 bytes descriptor format.

- When you enable the fetch time it overrides the AV slot function

- When an unaligned new GCL list (with a different CTR) is installed it is recommended not to have traffic during the installation of the new list. Any traffic during the switching of the lists might have unpredictable behavior regarding fetch, launch, and launch expiry because the CTR and BTR values get updated when the frame is processed

#### 76.15.5.3 Enhanced context descriptor (Read, 32-bit mode)  <sub>(PDF p.3994)</sub>

The first 16 bytes of the enhanced context descriptor (ETDESC4 to ETDESC7) are reserved and must be = 0. The fields present in the last bytes of the descriptor (TDESC0 to TDESC3) are same as the context descriptor (TDESC0 to TDESC3) in 16 byte format.

```text
                                            31   0

                                  ETDESC4   Reserved

                                  ETDESC5   Reserved

                                  ETDESC6   Reserved

                                  ETDESC7   Reserved

                                   TDESC0   Timestamp low [31:0]

                                   TDESC1   Timestamp high [31:0]

                                                                                       Maximum segment
                                   TDESC2   Inner VLAN tag [31:16]   Reserved
                                                                                          size [13:0]

                                   TDESC3   OWN   Control [30:16]   VLAN tag [15:0]
```

**Figure 487. Enhanced context descriptor - Read**

#### 76.15.5.4 Enhanced context descriptor (Write, 32-bit mode)  <sub>(PDF p.3995)</sub>

```text
                                           31   0

                                ETDESC4   Reserved

                                ETDESC5   Reserved

                                ETDESC6   Reserved

                                ETDESC7   Reserved

                                  TDESC0   Reserved

                                  TDESC1   Reserved

                                  TDESC2   Reserved
                                                      CTXT
                                                OWN
```

CDE

```text
TDESC3   Reserved   Reserved
```

**Figure 488. Enhanced context descriptor - Write**

### 76.16.9 Programming guidelines for IEEE 1588 timestamping  <sub>(PDF p.4000)</sub>

#### 76.16.9.1 Initialization guidelines for system time generation  <sub>(PDF p.4000)</sub>

Write 1 MAC_Timestamp_Control[TSENA] to enable the timestamp feature. However, it is essential to initialize the timestamp counter after MAC_Timestamp_Control[TSENA] = 1. Perform these steps during the module initialization:
1. Write 0 to the bit 16 of MAC_Interrupt_Enable to mask the timestamp trigger interrupt.
2. Write 1 to MAC_Timestamp_Control[TSENA] to enable timestamping.
3. Program MAC_Sub_Second_Increment based on the PTP clock frequency.
4. Program MAC_Timestamp_Addend and write 1 to MAC_Timestamp_Control[TSADDREG], if you are using the fine correction approach.
5. Poll MAC_Timestamp_Control until MAC_Timestamp_Control[TSADDREG] = 0.
6. Program MAC_Timestamp_Control[TSCFUPDT] to select the fine update method (if required).

7. Program MAC_System_Time_Seconds_Update and MAC_System_Time_Nanoseconds_Update with the appropriate time value.
8. Write 1 to MAC_Timestamp_Control[TSINIT].
9. Initialize the timestamp counter with the value written in the timestamp update registers so that the timestamp counter can start operation. If one-step timestamping is enabled
   - a. Program Bit 27 of the TDES3 context descriptor, to enable one-step timestamping.
   - b. Program MAC_Timestamp_Ingress_Asym_Corr and MAC_Timestamp_Egress_Asym_Corr to update the correction field in PDelay_Req PTP messages.
10. Enable the MAC receiver and transmitter for proper timestamping.

NOTE If the timestamp operation is disabled by writing 0 to MAC_Timestamp_Control[TSENA], repeat all these steps to restart the timestamp operation.

#### 76.16.9.2 System time correction  <sub>(PDF p.4001)</sub>

##### 76.16.9.2.1 Coarse correction method  <sub>(PDF p.4001)</sub>

Perform these steps to synchronize or update the system time in one process (coarse correction method):
1. Set the offset (positive or negative) in the timestamp registers that is MAC_System_Time_Seconds_Update and MAC_System_Time_Nanoseconds_Update.
2. Write 1 to MAC_Timestamp_Control[TSUPDT]. The value in the timestamp update registers is added to or subtracted from the system time when MAC_Timestamp_Control[TSUPDT] = 0.

##### 76.16.9.2.2 Fine correction method  <sub>(PDF p.4001)</sub>

Perform these steps to synchronize or update the system time to reduce system-time jitter (fine correction method):
1. Calculate the rate by which you want to increment the system time slower or faster, with the help of the algorithm.
2. Update MAC_Timestamp_Addend with the new value and write 1 to MAC_Timestamp_Control[TSADDREG].
3. Wait for the time for which you want the new value of the addend register to be active. You can do this by enabling the timestamp trigger interrupt after the system time reaches the target value.
4. Program the required target time in MAC_PPS[n]_Target_Time_Seconds register and MAC_PPS[n]_Target_Time_Nanoseconds register.
5. Enable the timestamp interrupt in MAC_Interrupt_Enable[TSIE].
6. Write 1 to bit 4 in MAC_Timestamp_Control.
7. Read MAC_Interrupt_Status when this trigger causes an interrupt.
8. Reprogram MAC_Timestamp_Addend with the old value and write 1 to MAC_Timestamp_Control[TSADDREG] again.

### 76.16.10 Programming guidelines for AV feature  <sub>(PDF p.4001)</sub>

After you enable the AV feature in the module controller, follow these programming tasks:
- Initializing the DMA for QOS-AHB configurations only
- Enabling slot number checking
- Enabling average bits per slot reporting
- Disabling flow control for AV-enabled queues (transmit and receive flow control)

#### 76.16.10.1 Initializing the DMA in audio video feature  <sub>(PDF p.4002)</sub>

The first step to program the AV feature in a QOS-AHB configuration is to initialize the DMA. Use this initialization sequence for QOS-AHB/QOS-AXI/QOS-AXI4 configurations with AV feature.
1. Provide a software reset to reset all the QOS internal registers and logic (DMA_Mode[SWR]).
2. Wait for the reset process to complete. Poll DMA_Mode[SWR], which clears only after the reset operation completes.
3. Set the values in DMA_Mode to program the fields to initialize the DMA register.
4. Create a descriptor list for transmit and receive. In addition, ensure that the DMA owns the transmit and receive descriptors. When you use OSF mode, at least two transmit descriptors are required. See Descriptors for more information about descriptors.
5. Ensure that you create three or more different transmit or receive descriptors in the list before reusing any descriptors.
6. Program the transmit and receive ring length registers (DMA_CH(#i)_TxDesc_Ring_Length (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) and DMA_CH(#i)_RxDesc_Ring_Length (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1)). The ring length programmed must be at least 4.
7. Initialize receive and transmit descriptor list address with the base address of the transmit and receive descriptor (DMA_CH(#i)_TxDesc_List_Address (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1), DMA_CH(#i)_TxDesc_List_Address (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1)). In addition, you must program the transmit and receive tail pointer registers to indicate the DMA about the available descriptors (DMA_CH(#i)_TxDesc_Tail_Pointer (for i = 0; i <= DWC_EQOS_NUM_D- MA_TX_CH-1) and DMA_CH(#i)_RxDesc_Tail_Pointer (for i = 0; i <= DWC_EQOS_NUM_D-MA_RX_CH-1)).
8. Program these fields to initialize the mode of operation in MTL_TxQ0_Operation_Mode:
   - a. MTL_TxQ0_Operation_Mode[TSF]
   - b. MTL_TxQ0_Operation_Mode[TTC]
   - c. MTL_TxQ0_Operation_Mode[TXQEN] to value 2‘b10 to enable transmit queue0
   - d. MTL_TxQ0_Operation_Mode[TQS]
9. Enable the interrupts by programming DMA_CH(#i)_Interrupt_Enable (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register.
10. Repeat steps 4 through 9 for all the additional channels of AV feature.
11. Program the AV queues CBS control register, idleSlope, sendSlope, hiCredit, and loCredit registers.
12. Write 1 to bit 0 of DMA_CH(#i)_TX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) and DMA_CH(#i)_RX_Control (for i = 0; i <= DWC_EQOS_NUM_DMA_RX_CH-1) register to start the receive and transmit DMA.

#### 76.16.10.2 Enabling slot number checking  <sub>(PDF p.4002)</sub>

You can enable slot number checking feature if you specifies the intervals at which the DMA channels map to AV queues fetch the frames from the AHB/AXI system bus. You must complete these steps after step 11 and before step 12 of Initializing the DMA in audio video feature . You can use the slot number check feature to specify the intervals at which the DMA channels map to AV queues fetch the frames from the AHB/AXI system bus. This feature is useful for an uniform and periodic transfer of the AV traffic from the host memory and it is available only when you enable timestamping and programs MAC_Sub_Second_Increment. Perform these steps to enable the slot number checking:
1. Follow the steps described in Initialization guidelines for system time generation to enable timestamping.
2. Ensure that the SLOTNUM field (bits 22:19) of TDES3 normal descriptor (Read format) contains a valid slot number. You can read the current reference slot number from the DMA_CH(#i)_Slot_Func-tion_Control_Status (for i = 0; i <= DWC_EQOS_NUM_DMA_TX_CH-1) register.
3. Write 1 to bit 0 (ESC) of the slot function control and status register of a channel to enable the slot number checking.

#### 76.16.10.3 Enabling average bits per slot reporting  <sub>(PDF p.4003)</sub>

You can enable the reporting of average bits transmitted in a slot. The CBS status register of the additional AV channels provide information about the average bits that are transmitted in a slot. You can asynchronously read this register to retrieve information about the average bits transmitted per slot. Perform these steps to enable average bits per slot reporting:
1. Follow the steps as described in the Initialization guidelines for system time generation to enable timestamping.
2. Program SLC bits [6:4], of the MTL_TxQ[n]_ETS_Control register of a channel with the number of slots over which the average transmitted bits per slot are computed.
3. Enable bit 9(ABPSSIE) of the MTL_Q[n]_Interrupt_Control_Status register of a channel to generate the average bits per slot interrupt.

NOTE
- The frequency of this interrupt depends on the value programmed in step 2. For example, when you program value 0 in the SLC field, the interrupt generates at every 125 microsecond.

- You can disable this interrupt to stop the interrupt flooding, when it is not required.

4. Read ABS bits [16:0], of the MTL_TxQ[n]_ETS_Status register of a channel on each interrupt.

NOTE You can read the ABS fields in the polling mode even if ABPSIE bit is not enabled. When bit 1 (ABPSIS) of the MTL_TxQ[n]_ETS_Status register is 1, it indicates that a new value is updated in the ABS field.

#### 76.16.10.4 Disabling flow control for AV enabled queues  <sub>(PDF p.4003)</sub>

##### 76.16.10.4.1 Transmit flow  <sub>(PDF p.4003)</sub>

Program the EHFC (Enable Hardware Flow Control) field of the corresponding receive queue's MTL_RxQ[n]_Operation_Mode register to 0.

##### 76.16.10.4.2 Receive flow control  <sub>(PDF p.4003)</sub>

Program PSTQ[n] field, corresponding to AV enabled transit queue in MAC_TxQ_Prty_Map0/1 register to 0.

#### 76.16.10.5 Programming guidelines for flexible pulse-per-second output  <sub>(PDF p.4003)</sub>

After you enable the flexible pulse-per-second output feature in the module controller, you can perform these tasks:
- Generating single pulse on PPS
- Generating next pulse on PPS
- Generating a pulse train on PPS
- Generating an interrupt without affecting the PPS

##### 76.16.10.5.1 Generating single pulse on PPS  <sub>(PDF p.4003)</sub>

Perform these steps to generate single pulse on PPS:
1. Program 11 or 10 (for interrupt) in TRGTMODSEL bits [6:5], of MAC_PPS_Control. This instructs MAC to use the target time registers (MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds) for a start time of the PPS signal output.
2. Program the start time value in the target time registers (MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds).
3. Program the PPS signal output width in MAC_PPS(#i)_Width (for i = 0; i <= 3) register.

4. Program PPSCMD bits [3:0], of MAC_PPS_Control to 0001. This instructs MAC to generate single pulse on the PPS signal output at the time programmed in the target time registers.

##### 76.16.10.5.2 Generating next pulse on PPS  <sub>(PDF p.4004)</sub>

When the PPSCMD is executed (PPSCMD bits = 0), you can give the cancel start command (PPSCMD=0011) before the programmed start time elapses to cancel the pulse generation. You can also program the behavior of the next pulse in advance. Follow these steps to program the next pulse:
1. Program the start time for the next pulse in the target time registers. This time must be more than the time at which the falling edge occurs for the previous pulse.
2. Program the next PPS signal output width in MAC_PPS(#i)_Width (for i = 0; i <= DWC_EQOS_PPS_OUT_NUM-1) register.
3. Program PPSCMD bits [3:0], of MAC_PPS_Control to generate a single pulse after the time at which the previous pulse is de-asserted. This instructs MAC to generate single pulse on the PPS signal output, at the time programmed in target time registers. If you give this command before the previous pulse becomes low, then the new command overwrites the previous command and the QOS may generate only 1 extended pulse.

##### 76.16.10.5.3 Generating a pulse train on PPS  <sub>(PDF p.4004)</sub>

Perform these steps to generate a pulse train on PPS:
1. Program 11 or 10 (for interrupt) in TRGTMODSEL bits [6:5] , of MAC_PPS_Control. This instructs MAC to use the target time registers for the start time of the PPS signal output.
2. Program the start time value in the target time registers.
3. Program the interval value between the train of pulses on the PPS signal output in MAC_PPS(#i)_Interval (for i = 0; i <= DWC_EQOS_PPS_OUT_NUM-1) register.
4. Program the PPS signal output width in MAC_PPS(#i)_Width (for i = 0; i <= DWC_EQOS_PPS_OUT_NUM-1) register.
5. Program PPSCMD bits [3:0], of MAC_PPS_Control to 0010. This instructs MAC to generate train of pulses on the PPS signal output with start time programmed in target time registers. By default, the PPS pulse train is free-running unless the STOP pulse train at time or STOP pulse train immediately commands stop it.
6. Program the stop value in the target time registers. Ensure that bit 31 (TSTRBUSY) of MAC_PPS(#i)_Target_Time_Nanoseconds (for i = 0; i <= DWC_EQOS_PPS_OUT_NUM-1) register becomes 0 before programming the target time registers again.
7. Program PPSCMD field [bit 3:0] of MAC_PPS_Control to 0100. This stops the train of pulses on the PPS signal output after the programmed stop time specified in step 6 elapses. You can program 0101 in PPSCMD field [bit 3:0] of MAC_PPS_Control to stop the pulse train at any time. Similarly, you can program 0110 in PPSCMD field [bit 3:0] of MAC_PPS_Control before the time (programmed in step 6) elapses to cancel the stop pulse train command (given in Step 7). Also, program 0011 in PPSCMD field [bit 3:0] of MAC_PPS_Control before the programmed start time (in Step 2) elapses to cancel the pulse train generation.

##### 76.16.10.5.4 Generating an interrupt without affecting the PPS  <sub>(PDF p.4004)</sub>

MAC_PPS_Control TRGTMODSEL bits [6:5] enables you to program the target time registers to perform any one of these actions:
- Generate only interrupts.
- Generate interrupts and the PPS start and stop time.
- Generate only PPS start and stop time. Perform these steps to program the target time registers to generate only interrupt event:

1. Program 00 (for interrupt) in MAC_PPS_Control TRGTMODSEL bits [6:5]. This instructs the MAC to use the target time registers for target time interrupt.
2. Program a target time value in the target time registers. This instructs the MAC to generate an interrupt when the target time elapses. If TRGTMODSEL bits [6:5], are changed (for example, to control the PPS) then over-write the interrupt generation with the new mode and new programmed target time register value.

#### 76.16.10.6 Programming guidelines for VLAN filtering on receive  <sub>(PDF p.4005)</sub>

Perform these steps to program VLAN filtering on receive:
1. Program MAC_VLAN_Tag register for the following fields to select the filtering method:
   - a. ETV: Enables 12-Bit VLAN tag comparison or 16-bit VLAN tag comparison.
   - b. VTHM: VLAN tag hash table match enable.
   - c. ERIVLT: Enables inner VLAN tag or outer VLAN Tag (to enable the inner or outer VLAN tag filtering, writing 1 to MAC_VLAN_Tag_Ctrl[EDVLP] enables the double VLAN processing).
   - d. ERSVLM: Enables receive S-VLAN match or C-VLAN match (write 1 to MAC_VLAN_Tag_Ctrl[ESVL] to enable S- VLAN processing).
   - e. DOVLTC: Ignores VLAN type for tag match
   - f. VTIM: Enables VLAN tag inverse match instead of the normal VLAN tag matching
2. Program VL of MAC_VLAN_Tag register for the 12-bit or 16-bit VLAN tag.
3. Program MAC_VLAN_Hash_Table, if hash filtering of VLAN tag is enabled. When MAC_VLAN_Tag_Ctrl[ETV] becomes 0, it indicates that the upper 4 bits of the calculated CRC-32 of VLAN tag are inverted and index the content of MAC_VLAN_Hash_Table. When MAC_VLAN_Tag_Ctrl[ETV] is 1, it indicates that the upper 4 bits of calculated CRC-32 of VLAN Tag index the content of MAC_VLAN_Hash_Table. For example, when MAC_VLAN_Tag_Ctrl[ETV] is 1, a hash value of 4b'1000 selects bit 8 of MAC_VLAN_Hash_Table. When MAC_VLAN_Tag_Ctrl[ETV] becomes 0 a hash value of 4'b1000 selects bit 7 of MAC_VLAN_Hash_Table.

#### 76.16.10.7 Programming guidelines for extended VLAN filtering and routing on receive  <sub>(PDF p.4005)</sub>

Perform these steps, for the indirect access of the per VLAN tag registers:
- Write — Write the required data into MAC_VLAN_Tag_Data. — Program MAC_VLAN_Tag_Ctrl[OFS] with the required filter register's offset and command type to MAC_VLAN_Tag_Ctrl[CT]. For a write command, set this field to 0. — Write 1 to MAC_VLAN_Tag_Ctrl[OB] and wait till it becomes 0 to do the next write. This will guarantee that you have programmed the appropriate VLAN Tag Filter register.
- Read — Program MAC_VLAN_Tag_Ctrl[OFS] with the required register's offset and command type to MAC_VLAN_Tag_Ctrl[CT]. For a read command, set this field to 1. — Write 1 to MAC_VLAN_Tag_Ctrl[OB] and wait till it becomes 0. The appropriate value of the VLAN Tag Filter register is available in MAC_VLAN_Tag_Data.

#### 76.16.10.8 Programming sequence for queue/channel based VLAN inclusion register  <sub>(PDF p.4005)</sub>

Perform these steps to program the queue/channel-based VLAN inclusion register:

NOTE When MAC_VLAN_Incl[CBTI] = 1 you cannot access the indirect VLAN include registers.

1. Write 1 to MAC_VLAN_Incl[CBTI], to enable queue or channel based VLAN tag insertion on all the transmitted packets. This field must be 1 before any indirect access to the queue or channel specific MAC_VLAN_Incl(#i) register.
2. Program the VLAN tag and VLAN type to insert in packets from a particular queue or channel in MAC_VLAN_Incl[VLT] and MAC_VLAN_Incl[CSVL], corresponding offset address in ADDR field (0 for queue/channel 0, 1 for queue/channel 1, and so on) must be set. Write 0 to MAC_VLAN_Incl[RDWR] to indicate write access. The write to byte 0 (byte 3 in Big Endian mode) of MAC_VLAN_Incl initiates access to indirect access MAC_VLAN_Incl(#i) register.
3. Write 1 to MAC_VLAN_Incl[BUSY] via the module to indicate the progress of access to indirect access MAC_VLAN_Incl(#i) register. After the access completes, MAC_VLAN_Incl[BUSY] = 0. The application must not attempt subsequent access to MAC_VLAN_Incl(#i) register when the MAC_VLAN_Incl[BUSY] is 1.
4. Repeat step 2 and step 3 to program VLAN tag and VLAN type to insert in packets from the remaining queues or channels. The application must ensure that the required VLAN tag and VLAN type for all the queues or channels are programmed, otherwise an unintended VLAN tag and VLAN type might be inserted.

### 76.16.11 Programming guidelines for EST  <sub>(PDF p.4006)</sub>

Program the gate control values and time intervals in MTL_EST_Status[SWOL] along with the other EST related registers that are described in GMAC register descriptions to appropriate values. The upcoming sub-sections provide step by step details for programming the GCL and the other EST related registers.

#### 76.16.11.1 Programming the GCL and GCL linked registers  <sub>(PDF p.4006)</sub>

Perform these steps to program the GCL and the four other registers implemented per GCL:
1. Access the GCL and the four other GCL-linked registers via indirect addressing using MTL_EST_GCL_Control and MTL_EST_GCL_Data. MTL_EST_Status[SWOL] indicates whether the software owns GCL0 or GCL1.
2. Write the 32-bit write data to MTL_EST_GCL_Data, to program the GCL. Then program MTL_EST_GCL_Control to write the write address and other control information.
3. In MTL_EST_GCL_Data, write data consists of up to 8 bits (configurable) of gate controls and up to 24 bits (configurable) of time interval. Programming a 0 indicates gate close and programming a 1 indicates gate open. For a 4-TC and 20-bit time interval configuration, the data width is 24-bits and the remaining 8-bits are reserved/read-only. You must write the data in the following format. {8'h0, TC3, TC2, TC1, TC0, 20-bit Time Interval} where TCx = 0 or 1.
4. Program MTL_EST_GCL_Control[SRWO] to 1 (to start a Write Op) and program the address and R/W fields appropriately.
5. Poll and check that the hardware clears MTL_EST_GCL_Control[SRWO] to indicate that the previous operation completes before initiating a new read-write operation via the same indirect addressing mode.
6. Repeat steps 3, 4, 5 until the programming of the GCL completes.
7. Program the BTR, CTR, TER and LLR registers, using the same indirect addressing method as described above. Write 1 to MTL_EST_GCL_Control[GCRR] appropriately. MTL_EST_GCL_Control[GCRR] interprets the address field as belonging to these registers (instead of the GCL). After the GCL and the related registers are programmed, program MTL_EST_GCL_Control to allow hardware to own and process the GCL. When the list length (as indicated in LLR) is 1, the associated time interval must be smaller than the cycle time register value. Otherwise, an error is reported (as described in the Error handling section) as a single set of gate controls add no value in the TSN context.

NOTE The time unit in all the GCL related registers is seconds and nanoseconds. In cases where internally generated PTP system time is used, you must program the nanoseconds field to use the Digital Rollover mode. (The value of MAC_Timestamp_Control[TSCTRLSSR]must be 1)

#### 76.16.11.2 Programming the EST registers  <sub>(PDF p.4007)</sub>

After the steps mentioned in "Programming the GCL and GCL Linked Registers" completes, program MTL_EST_Control
1. Write 1 to MTL_EST_Control[CTOV] and MTL_EST_Control[TILS]. Also, write 1 to MTL_EST_Control[EEST] and MTL_EST_Control[SWOL].

NOTE The CTOV recommendations for GMII for SPRAM configurations are:

- 96 * Tx clock period, for 32 and 64 bit data width configurations.

- 128 * Tx clock period for 128 bit data width configurations.

The CTOV recommendations for GMII for non-SPRAM configurations are:

- 30 * Tx clock period, when SA/VLAN insertion is enabled.

- 22 * Tx clock period, when SA/VLAN insertion is not enabled.

2. Enables the hardware to own and process the new GCL and make a switch to the new GCL at the BTR value. The hardware provides an interrupt (if enabled) when the switch to the new list happens.
3. Performs an appropriate action to address any other interrupts (explained in the Interrupts section) received during the hardware execution of the GCL. Write 1 to MTL_EST_Control[SSWL] to handoff to hardware. Software is not allowed to write to the GCL and GCL linked registers when MTL_EST_Control[SSWL] = 1, because the hardware might be using the new GCL. The hardware resets or clears MTL_EST_Control[SSWL] when it successfully switches to the new list. The hardware also flips MTL_EST_Status[SWOL] to indicate the new GCL that the software owns. Program the GCL that software owns (MTL_EST_Status[SWOL] indicates) as described in "Programming the GCL and GCL Linked Registers" and then program MTL_EST_Control as described above, to install a new GCL. Ensure that the new BTR is set to an appropriate value to avoid BTR Error that may require software intervention in some cases. The packet length (frame size) information must be available at all times, to avoid transmission overruns. Therefore, in the DMA configurations, program the packet length in the first descriptor of every transmit frame. Similarly, in the MTL configuration, provide the packet length in the control word.

NOTE The packet length provided in the transmit descriptor must account for the SA and VLAN insertion, to avoid transmission overruns, if applicable, that is, packet length must represent the actual packet length on the Ethernet line.

### 76.16.12 Programming the launch time in time-based scheduling  <sub>(PDF p.4007)</sub>

Configure the launch time in the enhanced normal transmit descriptors in DMA configurations and is driven as a control word in MTL configurations as follows: The OSTC and launch time features are mutually exclusive and must not be used together. In case of a conflict (if OSTC = LTV = 1 in MTL configuration), give priority to OSTC and ignore the launch time. In DMA configuration, if a context descriptor is received with a valid OSTC values immediately before receiving a first normal descriptor with LTV = 1, then the LTV is ignored.

### 76.16.13 Programming guidelines for media clock generation and recovery  <sub>(PDF p.4008)</sub>

#### 76.16.13.1 Programming guidelines for media clock generation  <sub>(PDF p.4008)</sub>

These are the guidelines for the media clock generation:
1. Program the appropriate presentation time control (supported generation modes "1001-1011" ) to PPSCTRL_PPSCMD ( for 0th instance)/PPSCMD#i (for 1,2,3 instances) of MAC_PPS_Control, to define the PPS instance in Media clock generation mode.
2. Based on the selected PPS instance, application must drive the appropriate trigger signal to the corresponding MCG_PST_TRIG_I[#i].
3. Based on the programmed mode, DUT captures the timestamp and programs it in the MAC_PPS(#i)_Target_Time_Seconds register. Then, mcgr_dma_req_o[#i] is set.
4. For every request which DUT generates, the module reads the corresponding MAC_PPS(#i)_Target_Time_Seconds register and asserts the corresponding mcgr_d-ma_ack_i[#i] to acknowledge the read request.

#### 76.16.13.2 Programming guidelines for media clock recovery  <sub>(PDF p.4008)</sub>

These are the guidelines for the media clock recovery:
- Writing 1 to MAC_Timestamp_Control[PTGE] enables the CPT counter. In addition to configuring the initialization values for the system time, update MAC_Presn_Time_Updt with the equivalent presentation time initialization value, then MAC_Timestamp_Control[TSINIT] = 1.
- Use the increment values for the system time and also for the CPT because the increment value is in sub-seconds and sub-nanoseconds.
- Update MAC_Presn_Time_Updt with the equivalent presentation time update value (32 bit ns), when an update is required, and also configure the updated values for the system time. Finally, MAC_Timestamp_Control[TSUPDT] must be 1 for the update.
- Program the MCGREN#i field of MAC_PPS_Control to enable the PPS instance to operate in MCGR mode.
- Program the appropriate presentation time control (supported recovery modes "0001 - 0011") to PPSCTRL_PPSCMD (for 0th instance) or PPSCMD#i (for 1,2,3 instances) of MAC_PPS_Control register, to set the PPS instance in Media clock recovery mode.
- After the PPS instance is set in Recovery mode, DUT sets the corresponding mcgr_dma_req_o[#i]. For every request which DUT generates, program the target presentation time into the MAC_PPS(#i)_Target_Time_Seconds register and assert the corresponding mcgr_dma_ack_i[#i] to acknowledge the request. Acknowledgment can be given before/after programming the Target presentation time.
- Observe the recovered media clock on the corresponding PTP_PPS_O[#i].

### 76.16.14 Programming guidelines for ECC protection for memories  <sub>(PDF p.4008)</sub>

These are the guidelines for the ECC protection for memories:
- Write 1 to the appropriate field of MTL_ECC_Control to enable the ECC features for the respective memory.
- Generate a correctable interrupt (sbd_sfty_ce_intr_o) or an uncorrectable interrupt (sbd_sfty_ue_intr_o) to indicate the application, if any correctable, uncorrectable, or address errors are detected. DMA_Interrupt_Status or MTL_ECC_Interrupt_Status indicates an appropriate status.
- Provide debug mode for each memory to specify errors.

NOTE Enable the ECC feature before the traffic is online (or after the reset), otherwise the false interrupts may trigger.

#### 76.16.14.1 Programming guidelines for ECC hardware error injection (Debug mode)  <sub>(PDF p.4008)</sub>

Follow these steps for ECC hardware error injection:

- Write 1 to the appropriate field in MTL_DBG_CTL to enable the ECC error injection feature for MTL TX/RX and DMA TSO.
- Write 1 to the appropriate field in MTL_EST_GCL_Control to enable the ECC error injection feature for the EST memory.
- Write 1 to the appropriate field in MTL_RXP_Indirect_Acc_Control_Status to enable the ECC error injection for the receive parser memory. To access the receive parser memory in Debug mode, write 0 to MTL_RXP_Indirect_Acc_Control_Status[FRPE] to disable the receive parser feature.
- Ensure that all the CSR writes corresponding to one memory write must have the same value for the error injection control word, where multiple CSR writes are required for writing single data word into the memory.

### 76.16.15 Programming guidelines for on-chip datapath parity protection  <sub>(PDF p.4009)</sub>

Follow these steps for on-chip datapath parity protection:
- Writing 1 to MTL_DPP_Control[EDPP] enables the parity generation and parity detection mismatch on datapath.
- Generates an uncorrectable interrupt (sbd_sfty_ue_intr_o) to indicate the application if any parity mismatch is detected. DMA_Safety_Interrupt_Status or MTL_Safety_Interrupt_Status and MAC_DPP_FSM_Interrupt_Status indicates the appropriate status.
- Supports Debug mode for each parity generator to insert an error.

NOTE Enable the datapath parity protection before the receive or transit traffic starts, to avoid the false safety interrupts.

### 76.16.16 Programming guidelines for FSM parity and timeout  <sub>(PDF p.4009)</sub>

Follow these steps to configure the FSM parity and timeout:
- Write 1 to MAC_FSM_Control[PRTYEN] and MAC_FSM_Control[TMOUTEN] to enable the FSM parity and timeout feature respectively.
- Force the FSMs to enter into a state with even number of 1s and wait for the safety uncorrectable interrupt to define with MAC_DPP_FSM_Interrupt_Status[FSMPES] for a parity error detection.
- Write 1 to the parity error injection using the [23:16] bits of MAC_FSM_Control to select the appropriate clock domain, for Error injection mode in FSM parity. Wait for the safety uncorrectable interrupt to be defined with MAC_DPP_FSM_Interrupt_Status[FSMPES].
- Configure the large and normal mode values which MAC_FSM_ACT_Timer[LTMRMD] and MAC_FSM_ACT_Timer[NTMRMD] indicates , for FSM timeouts.
- Use the [31:24] bits of MAC_FSM_Control to select the large or normal mode tic generation per clock domain.
- Write 1 to MAC_FSM_ACT_Timer[TMR] with the appropriate number of CSR clock cycles to generate 1us tic.
- Force the FSM in a particular clock domain to remain in an active state for timeout duration (for example, T-2T). You can check the safety interrupt and the status field for the corresponding clock domain that sets in the [15:8] bits of the MAC_DPP_FSM_Interrupt_Status .
- Select the appropriate clock domain for which timeout error injection must be set using the [15:8] bits of MAC_FSM_Control, for Error injection mode in FSM timeout. Wait for the safety uncorrectable interrupt to define with the corresponding error status in the MAC_DPP_FSM_Interrupt_Status .
- Use only normal mode tic generation, for application or CSR interface timeout. On the basis of the time-outs of configured interface, appropriate fields (MSTTES, SLVTES) of MAC_DPP_FSM_Interrupt_Status is defined with the safety interrupt.

#### MAC_VLAN_Tag_Ctrl - MAC VLAN Tag Control  <sub>(§76.17.14, PDF p.4048)</sub>
- Offset: `50h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is the redefined format of the MAC VLAN Tag Register. It is used for indirect addressing. It contains the address offset, command type and Busy Bit for CSR access of the Per VLAN Tag registers.

- **[31] EIVLRXS** - Enable Inner VLAN Tag in Rx Status. When this bit is set, the MAC provides the inner VLAN Tag in the Rx status. When this bit is reset, the MAC does not provide the inner VLAN Tag in Rx status.
  - `0b` Inner VLAN Tag in Rx status is disabled
  - `1b` Inner VLAN Tag in Rx status is enabled
- **[29:28] EIVLS** - Enable Inner VLAN Tag Stripping on Receive. This field indicates the stripping operation on inner VLAN Tag in received packet.
  - `00b` Do not strip
  - `01b` Strip if VLAN filter passes
  - `10b` Strip if VLAN filter fails
  - `11b` Always strip
- **[27] ERIVLT** - Enable Inner VLAN Tag Comparison. When this bit, VTHM bit and the EDVLP field are set, the MAC receiver enables VLAN Hash filtering operation on the inner VLAN Tag (if present). When this bit is reset and VTHM bit is set, the MAC receiver enables VLAN Hash filtering operation on the outer VLAN Tag (if present). The ERSVLM bit and DOVLTC bit determines which VLAN type is enabled for filtering.
  - `0b` Inner VLAN tag is disabled
  - `1b` Inner VLAN tag is enabled
- **[26] EDVLP** - Enable Double VLAN Processing. When this bit is set, the MAC enables processing of up to two VLAN Tags on Tx and Rx (if present). When this bit is reset, the MAC enables processing of up to one VLAN Tag on Tx and Rx (if present).
  - `0b` Double VLAN Processing is disabled
  - `1b` Double VLAN Processing is enabled
- **[25] VTHM** - VLAN Tag Hash Table Match Enable. When this bit is set, the most significant four bits of CRC of VLAN Tag are used to index the content of the MAC_VLAN_Hash_Table register. A value of 1 in the VLAN Hash Table register, corresponding to the index, indicates that the packet matched the VLAN hash table. When the ETV bit is set, the CRC of the 12-bit VLAN Identifier (VID) is used for comparison. When the ETV bit is reset, the CRC of the 16-bit VLAN tag is used for comparison. When this bit is reset, the VLAN Hash Match operation is not performed.
  - `0b` VLAN Tag Hash Table Match is disabled
  - `1b` VLAN Tag Hash Table Match is enabled
- **[24] EVLRXS** - Enable VLAN Tag in Rx status. When this bit is set, MAC provides the outer VLAN Tag in the Rx status. When this bit is reset, the MAC does not provide the outer VLAN Tag in Rx status.
  - `0b` VLAN Tag in Rx status is disabled
  - `1b` VLAN Tag in Rx status is enabled
- **[22:21] EVLS** - Enable VLAN Tag Stripping on Receive. This field indicates the stripping operation on the outer VLAN Tag in received packet.
  - `00b` Do not strip
  - `01b` Strip if VLAN filter passes
  - `10b` Strip if VLAN filter fails
  - `11b` Always strip
- **[20] DOVLTC** - Disable VLAN Type Check for VLAN Hash Filtering. When this bit is set, the MAC VLAN Hash Filter does not check whether the VLAN Tag specified by the ERIVLT bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC VLAN Hash Filter filters or matches the VLAN Tag specified by the ERIVLT bit only when VLAN Tag type is similar to the one specified by the ERSVLM bit.
  - `0b` VLAN Type Check is enabled
  - `1b` VLAN Type Check is disabled
- **[19] ERSVLM** - Enable Receive S-VLAN Match for VLAN Hash Filtering. When this bit is set, the MAC receiver enables VLAN Hash filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables VLAN Hash filtering or matching for C-VLAN (Type = 0x8100) packets. The ERIVLT bit determines the VLAN tag position considered for VLAN Hash filtering or matching.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] ESVL** - Enable S-VLAN. When this bit is set, the MAC transmitter and receiver consider the S-VLAN packets (Type = 0x88A8) as valid VLAN tagged packets.
  - `0b` S-VLAN is disabled
  - `1b` S-VLAN is enabled
- **[17] VTIM** - VLAN Tag Inverse Match Enable. When this bit is set, this bit enables the VLAN Tag inverse matching. The packets without matching VLAN Tag are marked as matched. When reset, this bit enables the VLAN Tag perfect matching. The packets with matched VLAN Tag are marked as matched.
  - `0b` VLAN Tag Inverse Match is disabled
  - `1b` VLAN Tag Inverse Match is enabled
- **[16] ETV** - Enable 12-Bit VLAN Tag Comparison for VLAN Hash Filtering. When this bit is set, a 12-bit VLAN identifier is used for VLAN Hash filtering instead of the complete 16-bit VLAN tag. Bits[11:0] of VLAN tag in the received VLAN-tagged packet are used for hash-based VLAN filtering. When this bit is reset, all 16 bits of the 15th and 16th bytes of the received VLAN packet are used for VLAN hash filtering.
  - `0b` 12-Bit VLAN Tag Comparison is disabled
  - `1b` 12-Bit VLAN Tag Comparison is enabled
- **[6:2] OFS** - Offset. This field holds the address offset of the MAC VLAN Tag Filter Register which the application is trying to access. The width of the field depends on the number of MAC VLAN Tag Registers enabled.
- **[1] CT** - Command Type. This bit indicates if the current register access is a read or a write. When set, it indicate a read operation. When reset, it indicates a write operation.
  - `0b` Write operation
  - `1b` Read operation
- **[0] OB** - Operation Busy. This bit is set along with a read or write command for initiating the indirect access to per VLAN Tag Filter register. This bit is reset when the read or write command to per VLAN Tag Filter indirect access register is complete. The next indirect register access can be initiated only after this bit is reset. During a write operation, the bit is reset only after the data has been written into the Per VLAN Tag register. During a read operation, the data should be read from the MAC_VLAN_Tag_Data register only after this bit is reset.
NOTE: This field is not testable by an automated register test.
  - `0b` Operation Busy is disabled
  - `1b` Operation Busy is enabled

#### MAC_VLAN_Tag_Data - MAC VLAN Tag Data  <sub>(§76.17.15, PDF p.4051)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register holds the read/write data for Indirect Access of the Per VLAN Tag registers. During the read access, this field contains valid read data only after the OB bit is reset. During the write access, this field should be valid prior to setting the OB bit in the MAC_VLAN_Tag_Ctrl Register.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter0 - MAC VLAN Tag Filter 0  <sub>(§76.17.16, PDF p.4053)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 0 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter1 - MAC VLAN Tag Filter 1  <sub>(§76.17.17, PDF p.4055)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 1 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter10 - MAC VLAN Tag Filter 10  <sub>(§76.17.18, PDF p.4057)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 0

This register contains VLAN Tag filter 10 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter11 - MAC VLAN Tag Filter 11  <sub>(§76.17.19, PDF p.4059)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 1

This register contains VLAN Tag filter 11 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter12 - MAC VLAN Tag Filter 12  <sub>(§76.17.20, PDF p.4061)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 2

This register contains VLAN Tag filter 12 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter13 - MAC VLAN Tag Filter 13  <sub>(§76.17.21, PDF p.4063)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 3

This register contains VLAN Tag filter 13 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter14 - MAC VLAN Tag Filter 14  <sub>(§76.17.22, PDF p.4065)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 4

This register contains VLAN Tag filter 14 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter15 - MAC VLAN Tag Filter 15  <sub>(§76.17.23, PDF p.4067)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 5

This register contains VLAN Tag filter 15 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter16 - MAC VLAN Tag Filter 16  <sub>(§76.17.24, PDF p.4069)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 6

This register contains VLAN Tag filter 16 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter17 - MAC VLAN Tag Filter 17  <sub>(§76.17.25, PDF p.4071)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 7

This register contains VLAN Tag filter 17 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter18 - MAC VLAN Tag Filter 18  <sub>(§76.17.26, PDF p.4073)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 8

This register contains VLAN Tag filter 18 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter19 - MAC VLAN Tag Filter 19  <sub>(§76.17.27, PDF p.4075)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter1 | 54h ; 9

This register contains VLAN Tag filter 19 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter2 - MAC VLAN Tag Filter 2  <sub>(§76.17.28, PDF p.4077)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 2 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter20 - MAC VLAN Tag Filter 20  <sub>(§76.17.29, PDF p.4079)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 0

This register contains VLAN Tag filter 20 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter21 - MAC VLAN Tag Filter 21  <sub>(§76.17.30, PDF p.4081)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 1

This register contains VLAN Tag filter 21 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter22 - MAC VLAN Tag Filter 22  <sub>(§76.17.31, PDF p.4083)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 2

This register contains VLAN Tag filter 22 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter23 - MAC VLAN Tag Filter 23  <sub>(§76.17.32, PDF p.4085)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 3

This register contains VLAN Tag filter 23 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter24 - MAC VLAN Tag Filter 24  <sub>(§76.17.33, PDF p.4087)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 4

This register contains VLAN Tag filter 24 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter25 - MAC VLAN Tag Filter 25  <sub>(§76.17.34, PDF p.4089)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 5

This register contains VLAN Tag filter 25 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter26 - MAC VLAN Tag Filter 26  <sub>(§76.17.35, PDF p.4091)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 6

This register contains VLAN Tag filter 26 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter27 - MAC VLAN Tag Filter 27  <sub>(§76.17.36, PDF p.4093)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 7

This register contains VLAN Tag filter 27 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter28 - MAC VLAN Tag Filter 28  <sub>(§76.17.37, PDF p.4095)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 8

This register contains VLAN Tag filter 28 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter29 - MAC VLAN Tag Filter 29  <sub>(§76.17.38, PDF p.4097)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter2 | 54h ; 9

This register contains VLAN Tag filter 29 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter3 - MAC VLAN Tag Filter 3  <sub>(§76.17.39, PDF p.4099)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 3 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter30 - MAC VLAN Tag Filter 30  <sub>(§76.17.40, PDF p.4101)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter3 | 54h ; 0

This register contains VLAN Tag filter 30 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter31 - MAC VLAN Tag Filter 31  <sub>(§76.17.41, PDF p.4103)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_VLAN_Tag_Filter3 | 54h ; 1

This register contains VLAN Tag filter 31 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter4 - MAC VLAN Tag Filter 4  <sub>(§76.17.42, PDF p.4105)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 4 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter5 - MAC VLAN Tag Filter 5  <sub>(§76.17.43, PDF p.4107)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 5 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter6 - MAC VLAN Tag Filter 6  <sub>(§76.17.44, PDF p.4109)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 6 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter7 - MAC VLAN Tag Filter 7  <sub>(§76.17.45, PDF p.4111)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 7 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter8 - MAC VLAN Tag Filter 8  <sub>(§76.17.46, PDF p.4113)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 8 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Tag_Filter9 - MAC VLAN Tag Filter 9  <sub>(§76.17.47, PDF p.4115)</sub>
- Offset: `54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register contains VLAN Tag filter 9 control information.

- **[26:25] DMACHN** - DMA Channel Number. The DMA Channel number to which the VLAN Tagged Frame is to be routed if it passes this VLAN Tag Filter is programmed in this field. If the Routing based on VLAN Tag Filter is not necessary, this field need not be programmed.
- **[24] DMACHEN** - DMA Channel Number Enable. This bit is the Enable for the DMA Channel Number value programmed in the field DMACH. When this bit is reset, the Routing does not occur based on VLAN Filter result. The frame is routed based on DA Based DMA Channel Routing.
  - `0b` DMA Channel Number is disabled
  - `1b` DMA Channel Number is enabled
- **[20] ERIVLT** - Enable Inner VLAN Tag Comparison. This bit is valid only when Double VLAN Tag Enable of the Filter is set. When this bit and the EDVLP field are set, the MAC receiver enables operation on the inner VLAN Tag (if present). When this bit is reset, the MAC receiver enables operation on the outer VLAN Tag (if present).
  - `0b` Inner VLAN tag comparison is disabled
  - `1b` Inner VLAN tag comparison is enabled
- **[19] ERSVLM** - Enable S-VLAN Match for received Frames. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC receiver enables filtering or matching for S-VLAN (Type = 0x88A8) packets. When this bit is reset, the MAC receiver enables filtering or matching for C-VLAN (Type = 0x8100) packets.
  - `0b` Receive S-VLAN Match is disabled
  - `1b` Receive S-VLAN Match is enabled
- **[18] DOVLTC** - Disable VLAN Type Comparison. This bit is valid only when VLAN Tag Enable of the Filter is set. When this bit is set, the MAC does not check whether the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit is of type S-VLAN or C-VLAN. When this bit is reset, the MAC filters or matches the VLAN Tag specified by the Enable Inner VLAN Tag Comparison bit only when VLAN Tag type is similar to the one specified by the Enable S-VLAN Match for received Frames bit.
  - `0b` VLAN type comparison is enabled
  - `1b` VLAN type comparison is disabled
- **[17] ETV** - 12bits or 16bits VLAN comparison. This bit is valid only when VEN of the Filter is set. When this bit is set, a 12-bit VLAN identifier is used for comparing and filtering instead of the complete 16-bit VLAN tag. Bits [11:0] of VLAN tag are compared with the corresponding field in the received VLAN-tagged packet.
  - `0b` 16 bit VLAN comparison
  - `1b` 12 bit VLAN comparison
- **[16] VEN** - VLAN Tag Enable. This bit is used to enable or disable the VLAN Tag. When this bit is set, the MAC compares the VLAN Tag of received packet with the VLAN Tag ID. When this bit is reset, no comparison is performed irrespective of the programming of the other fields.
  - `0b` VLAN Tag is disabled
  - `1b` VLAN Tag is enabled
- **[15:0] VID** - VLAN Tag ID. This field holds the VLAN Tag value which is used by the MAC for perfect comparison. It is valid when VLAN Tag Enable is set.

#### MAC_VLAN_Hash_Table - MAC VLAN Hash Table  <sub>(§76.17.48, PDF p.4117)</sub>
- Offset: `58h` | Width: 32 | Access: RW | Reset: `0000_0000h`

When VTHM bit of the MAC_VLAN_Tag register is set, the 16-bit VLAN Hash Table register is used for group address filtering based on the VLAN tag. For hash filtering, the content of the 16-bit VLAN tag or 12-bit VLAN ID (based on the ETV bit of MAC_VLAN_Tag Register) in the incoming packet is passed through the CRC logic. The upper four bits of the calculated CRC value are used to index the contents of the VLAN Hash table. For example, hash value of 4b'1000 selects Bit 8 of the VLAN Hash table. The hash value of the destination address is calculated in the following way: - Calculate the 32-bit CRC for the

VLAN tag or ID (For steps to calculate CRC32, see Section 3.2.8 of IEEE 802.3). - Perform bitwise reversal for the value obtained in step 1. - Take the upper four bits from the value obtained in step 2. If the VLAN hash Table register is configured to be double-synchronized to the (G)MII clock domain, the synchronization is triggered only when Bits[15:8] (in little-endian mode) or Bits[7:0] (in big-endian mode) of this register are written. - If double-synchronization is enabled, consecutive writes to this register should be performed after at least four clock cycles in the destination clock domain.

- **[15:0] VLHT** - VLAN Hash Table. This field contains the 16-bit VLAN Hash Table.

#### MAC_VLAN_Incl - MAC VLAN Inclusion Or Replacement  <sub>(§76.17.49, PDF p.4118)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The VLAN Tag Inclusion or Replacement register contains the VLAN tag for insertion or replacement in the Transmit packets. It also contains the VLAN tag insertion controls.

- **[31] BUSY** - Busy. This bit indicates the status of the read/write operation of indirect access to the queue/channel specific VLAN inclusion register. For write operation write to a register is complete when this bit is reset. For read operation the read data is valid when the bit is reset. The application must make sure that this bit is reset before attempting subsequent access to this register.
NOTE: This field is not testable by an automated register test.
  - `0b` Busy status not detected
  - `1b` Busy status detected
- **[30] RDWR** - Read write control. This bit controls the read or write operation for indirectly accessing the queue/channel specific VLAN Inclusion register. When set indicates write operation and when reset indicates read operation. This does not have any effect when CBTI is reset.
  - `0b` Read operation of indirect access
  - `1b` Write operation of indirect access
- **[25:24] ADDR** - Address. This field selects one of the queue/channel specific VLAN Inclusion register for read/write access. This does not have any effect when CBTI is reset.
- **[21] CBTI** - Channel based tag insertion. When this bit is set, outer VLAN tag is inserted for every packets transmitted by the MAC. The tag value is taken from the queue/channel specific VLAN tag register. The VLTI, VLP, VLC, and VLT fields of this register are ignored when this bit is set. When this bit is set, a write operation to byte 3 of this register initiates the read/write access to the indirect register. When reset, outer VLAN operation is based on the setting of VLTI, VLP, VLC and VLT fields of this register.
  - `0b` Channel based tag insertion is disabled
  - `1b` Channel based tag insertion is enabled
- **[20] VLTI** - VLAN Tag Input. When this bit is set, it indicates that the VLAN tag to be inserted or replaced in Tx packet should be taken from: - The Tx descriptor
  - `0b` VLAN Tag Input is disabled
  - `1b` VLAN Tag Input is enabled
- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted or replaced in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted or replaced in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted or replaced
  - `1b` S-VLAN type (0x88A8) is inserted or replaced
- **[18] VLP** - VLAN Priority Control. When this bit is set, the control bits[17:16] are used for VLAN deletion, insertion, or replacement. When this bit is reset, the mti_vlan_ctrl_i control input is used and bits[17:16] are ignored.
  - `0b` VLAN Priority Control is disabled
  - `1b` VLAN Priority Control is enabled
- **[17:16] VLC** - VLAN Tag Control in Transmit Packets. - 2'b00: No VLAN tag deletion, insertion, or replacement - 2'b01: VLAN tag deletion The MAC removes the VLAN type (bytes 13 and 14) and VLAN tag (bytes 15 and 16) of all transmitted packets with VLAN tags. - 2'b10: VLAN tag insertion The MAC inserts VLT in bytes 15 and 16 of the packet after inserting the Type value (0x8100 or 0x88a8) in bytes 13 and 14. This operation is performed on all transmitted packets, irrespective of whether they already have a VLAN tag. - 2'b11: VLAN tag replacement The MAC replaces VLT in bytes 15 and 16 of all VLAN-type transmitted packets (Bytes 13 and 14 are 0x8100 or 0x88a8). Note: Changes to this field take effect only on the start of a packet. If you write this register field when a packet is being transmitted, only the subsequent packet can use the updated value, that is, the current packet does not use the updated value.
  - `00b` No VLAN tag deletion, insertion, or replacement
  - `01b` VLAN tag deletion
  - `10b` VLAN tag insertion
  - `11b` VLAN tag replacement
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted or replaced. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl0 - MAC VLAN Inclusion 0  <sub>(§76.17.50, PDF p.4121)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 0. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl1 - MAC VLAN Inclusion 1  <sub>(§76.17.51, PDF p.4122)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 1. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl2 - MAC VLAN Inclusion 2  <sub>(§76.17.52, PDF p.4123)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 2. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl3 - MAC VLAN Inclusion 3  <sub>(§76.17.53, PDF p.4124)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 3. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl4 - MAC VLAN Inclusion 4  <sub>(§76.17.54, PDF p.4125)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 4. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl5 - MAC VLAN Inclusion 5  <sub>(§76.17.55, PDF p.4126)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 5. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl6 - MAC VLAN Inclusion 6  <sub>(§76.17.56, PDF p.4127)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 6. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_VLAN_Incl7 - MAC VLAN Inclusion 7  <sub>(§76.17.57, PDF p.4128)</sub>
- Offset: `60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

Contains the VLAN tag for insertion in the Transmit packets from Tx Queue 7. It also contains the VLAN tag insertion controls.

- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted in the 13th and 14th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted in the 13th and 14th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_Inner_VLAN_Incl - Inner VLAN Tag Inclusion Or Replacement  <sub>(§76.17.58, PDF p.4129)</sub>
- Offset: `64h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Inner VLAN Tag Inclusion or Replacement register contains the inner VLAN tag to be inserted or replaced in the Transmit packet. It also contains the inner VLAN tag insertion controls.

- **[20] VLTI** - VLAN Tag Input. When this bit is set, it indicates that the VLAN tag to be inserted or replaced in Tx packet should be taken from: - The Tx descriptor
  - `0b` VLAN Tag Input is disabled
  - `1b` VLAN Tag Input is enabled
- **[19] CSVL** - C-VLAN or S-VLAN. When this bit is set, S-VLAN type (0x88A8) is inserted or replaced in the 17th and 18th bytes of transmitted packets. When this bit is reset, C-VLAN type (0x8100) is inserted or replaced in the 17th and 18th bytes of transmitted packets.
  - `0b` C-VLAN type (0x8100) is inserted
  - `1b` S-VLAN type (0x88A8) is inserted
- **[18] VLP** - VLAN Priority Control. When this bit is set, the VLC field is used for VLAN deletion, insertion, or replacement. When this bit is reset, the mti_vlan_ctrl_i control input is used and the VLC field is ignored.
  - `0b` VLAN Priority Control is disabled
  - `1b` VLAN Priority Control is enabled
- **[17:16] VLC** - VLAN Tag Control in Transmit Packets. - 2'b00: No VLAN tag deletion, insertion, or replacement - 2'b01: VLAN tag deletion The MAC removes the VLAN type (bytes 17 and 18) and VLAN tag (bytes 19 and 20) of all transmitted packets with VLAN tags. - 2'b10: VLAN tag insertion The MAC inserts VLT in bytes 19 and 20 of the packet after inserting the Type value (0x8100 or 0x88a8) in bytes 17 and 18. This operation is performed on all transmitted packets, irrespective of whether they already have a VLAN tag. - 2'b11: VLAN tag replacement The MAC replaces VLT in bytes 19 and 20 of all VLAN-type transmitted packets (Bytes 17 and 18 are 0x8100 or 0x88a8). Note: Changes to this field take effect only on the start of a packet. If you write this register field when a packet is being transmitted, only the subsequent packet can use the updated value, that is, the current packet does not use the updated value.
  - `00b` No VLAN tag deletion, insertion, or replacement
  - `01b` VLAN tag deletion
  - `10b` VLAN tag insertion
  - `11b` VLAN tag replacement
- **[15:0] VLT** - VLAN Tag for Transmit Packets. This field contains the value of the VLAN tag to be inserted or replaced. The value must only be changed when the transmit lines are inactive or during the initialization phase. Bits[15:13] are the User Priority field, Bit 12 is the CFI/DEI field, and Bits[11:0] are the VID field in the VLAN tag. The following list describes the bits of this field: - Bits[15:13]: User Priority - Bit 12: Canonical Format Indicator (CFI) or Drop Eligible Indicator (DEI) - Bits[11:0]: VLAN Identifier (VID) field of VLAN tag

#### MAC_DPP_FSM_Interrupt_Status - MAC DPP FSM Interrupt Status  <sub>(§76.17.78, PDF p.4175)</sub>
- Offset: `140h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_DPP_FSM_Interru | 140h ; pt_Status

This register contains the status of Automotive Safety related Data Path Parity Errors, Interface Timeout Errors, FSM State Parity Errors and FSM State Timeout Errors. All the non-Reserved bits are cleared on read.

- **[27] MRWCPES** - MTL RWC data path Parity checker Error Status. This filed when set indicates that, parity error is detected on the MTL RWC data interface (or at PC12 as shown in Recieve data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` MTL RWC data path Parity checker Error Status not detected
  - `1b` MTL RWC data path Parity checker Error Status detected
- **[26] MTFCPES** - MAC TFC data path Parity checker Error Status. This filed when set indicates that, parity error is detected on the MAC TFC data interface (or at PC11 as shown in Transmit data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` MAC TFC data path Parity checker Error Status not detected
  - `1b` MAC TFC data path Parity checker Error Status detected
- **[25] MTBUPES** - MAC TBU data path Parity checker Error Status. This filed when set indicates that, parity error is detected on the MAC TBU data interface (or at PC10 as shown in Transmit data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` MAC TBU data path Parity checker Error Status not detected
  - `1b` MAC TBU data path Parity checker Error Status detected
- **[24] FSMPES** - FSM State Parity Error Status. This field when set indicates one of the FSMs State registers has a parity error detected.
NOTE: This field is not testable by an automated register test.
  - `0b` FSM State Parity Error Status not detected
  - `1b` FSM State Parity Error Status detected
- **[16] MSTTES** - Master Read/Write Timeout Error Status. This field when set indicates that an Application/CSR Timeout has occurred on the master (AXI/AHB/ARI/ATI) interface.
NOTE: This field is not testable by an automated register test.
  - `0b` Master Read/Write Timeout Error Status not detected
  - `1b` Master Read/Write Timeout Error Status detected
- **[12] PTES** - PTP FSM Timeout Error Status. This field when set indicates that one of the PTP FSM Timeout has occurred.
NOTE: This field is not testable by an automated register test.
  - `0b` PTP FSM Timeout Error Status not detected
  - `1b` PTP FSM Timeout Error Status detected
- **[11] ATES** - APP FSM Timeout Error Status. This field when set indicates that one of the APP FSM Timeout has occurred.
NOTE: This field is not testable by an automated register test.
  - `0b` APP FSM Timeout Error Status not detected
  - `1b` APP FSM Timeout Error Status detected
- **[9] RTES** - Rx FSM Timeout Error Status. This field when set indicates that one of the Rx FSM Timeout has occurred.
NOTE: This field is not testable by an automated register test.
  - `0b` Rx FSM Timeout Error Status not detected
  - `1b` Rx FSM Timeout Error Status detected
- **[8] TTES** - Tx FSM Timeout Error Status. This field when set indicates that one of the Tx FSM Timeout has occurred.
NOTE: This field is not testable by an automated register test.
  - `0b` Tx FSM Timeout Error Status not detected
  - `1b` Tx FSM Timeout Error Status detected
- **[5] ARPES** - Application Receive interface data path Parity Error Status. This bit when set indicates that a parity error is detected at the following checkers based on the system configuration: - In MTL configuration (DWC_EQOS_SYS=1), parity checker (PC6 as shown in Receive Data path Parity protection diagram) at ARI interface. - In DMA configuration (DWC_EQOS_SYS=2), parity checker (PC6 as shown in Receive Data path Parity protection diagram) at DMA application interface. - In AHB configuration (DWC_EQOS_SYS=3), parity checker (PC6 as shown in Receive Data path Parity protection diagram) at AHB master interface. - In AXI configuration (DWC_EQOS_SYS=4), parity checker (PC6 as shown in Receive Data path Parity protection diagram) at AXI master interface.
NOTE: This field is not testable by an automated register test.
  - `0b` Application Receive interface data path Parity Error Status not detected
  - `1b` Application Receive interface data path Parity Error Status detected
- **[4] MTSPES** - MTL TX Status data path Parity checker Error Status. This filed when set indicates that, parity error is detected on the MTL TX Status data on ati interface (or at PC5 as shown in Transmit data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` MTL TX Status data path Parity checker Error Status not detected
  - `1b` MTL TX Status data path Parity checker Error Status detected
- **[3] MPES** - MTL data path Parity checker Error Status. This bit when set indicates that a parity error is detected at the MTL transmit write controller parity checker (or at PC4 as shown in Transmit data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` MTL data path Parity checker Error Status not detected
  - `1b` MTL data path Parity checker Error Status detected
- **[2] RDPES** - Read Descriptor Parity checker Error Status. This bit when set indicates that a parity error is detected at the DMA Read descriptor parity checker (or at PC3 as shown in Transmit data path parity protection diagram).
NOTE: This field is not testable by an automated register test.
  - `0b` Read Descriptor Parity checker Error Status not detected
  - `1b` Read Descriptor Parity checker Error Status detected

#### MAC_FSM_Control - MAC FSM Control  <sub>(§76.17.79, PDF p.4179)</sub>
- Offset: `148h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to control the FSM State parity and timeout error injection in Debug mode.

- **[28] PLGRNML** - PTP Large/Normal Mode Select. This field when set indicates that large mode tic generation is used for PTP domain, else normal mode tic generation is used.
  - `0b` normal mode tic generation is used for PTP domain
  - `1b` large mode tic generation is used for PTP domain
- **[27] ALGRNML** - APP Large/Normal Mode Select. This field when set indicates that large mode tic generation is used for APP domain, else normal mode tic generation is used.
  - `0b` normal mode tic generation is used for APP domain
  - `1b` large mode tic generation is used for APP domain
- **[25] RLGRNML** - Rx Large/Normal Mode Select. This field when set indicates that large mode tic generation is used for Rx domain, else normal mode tic generation is used.
  - `0b` normal mode tic generation is used for Rx domain
  - `1b` large mode tic generation is used for Rx domain
- **[24] TLGRNML** - Tx Large/Normal Mode Select. This field when set indicates that large mode tic generation is used for Tx domain, else normal mode tic generation is used.
  - `0b` normal mode tic generation is used for Tx domain
  - `1b` large mode tic generation is used for Tx domain
- **[20] PPEIN** - PTP FSM Parity Error Injection. This field when set indicates that Error Injection for PTP FSM Parity is enabled.
  - `0b` PTP FSM Parity Error Injection is disabled
  - `1b` PTP FSM Parity Error Injection is enabled
- **[19] APEIN** - APP FSM Parity Error Injection. This field when set indicates that Error Injection for APP FSM Parity is enabled.
  - `0b` APP FSM Parity Error Injection is disabled
  - `1b` APP FSM Parity Error Injection is enabled
- **[17] RPEIN** - Rx FSM Parity Error Injection. This field when set indicates that Error Injection for RX FSM Parity is enabled.
  - `0b` Rx FSM Parity Error Injection is disabled
  - `1b` Rx FSM Parity Error Injection is enabled
- **[16] TPEIN** - Tx FSM Parity Error Injection. This field when set indicates that Error Injection for TX FSM Parity is enabled.
  - `0b` Tx FSM Parity Error Injection is disabled
  - `1b` Tx FSM Parity Error Injection is enabled
- **[12] PTEIN** - PTP FSM Timeout Error Injection. This field when set indicates that Error Injection for PTP FSM timeout is enabled.
  - `0b` PTP FSM Timeout Error Injection is disabled
  - `1b` PTP FSM Timeout Error Injection is enabled
- **[11] ATEIN** - APP FSM Timeout Error Injection. This field when set indicates that Error Injection for APP FSM timeout is enabled.
  - `0b` APP FSM Timeout Error Injection is disabled
  - `1b` APP FSM Timeout Error Injection is enabled
- **[9] RTEIN** - Rx FSM Timeout Error Injection. This field when set indicates that Error Injection for RX FSM timeout is enabled.
  - `0b` Rx FSM Timeout Error Injection is disabled
  - `1b` Rx FSM Timeout Error Injection is enabled
- **[8] TTEIN** - Tx FSM Timeout Error Injection. This field when set indicates that Error Injection for TX FSM timeout is enabled.
  - `0b` Tx FSM Timeout Error Injection is disabled
  - `1b` Tx FSM Timeout Error Injection is enabled
- **[1] PRTYEN** - This bit when set indicates that the FSM parity feature is enabled.. This bit when set indicates that the FSM parity feature is enabled.
  - `0b` FSM Parity feature is disabled
  - `1b` FSM Parity feature is enabled
- **[0] TMOUTEN** - This bit when set indicates that the FSM timeout feature is enabled.. This bit when set indicates that the FSM timeout feature is enabled.
  - `0b` FSM timeout feature is disabled
  - `1b` FSM timeout feature is enabled

#### MAC_FSM_ACT_Timer - MAC FSM ACT Timer  <sub>(§76.17.80, PDF p.4182)</sub>
- Offset: `14Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to select the FSM and Interface Timeout values.

- **[23:20] LTMRMD** - Large Mode Timeout Value. This field provides the mode value to be used for large mode FSM and other interface time outs. The timeout duration is based on the mode value.
  - `0000b` Timer disabled
  - `0001b` 1us
  - `0010b` 1.024ms (~4ms)
  - `0011b` 16.384ms (~16ms)
  - `0100b` 65.536ms (~64ms)
  - `0101b` 262.144ms (~256ms)
  - `0110b` 1.048sec (~1sec)
  - `0111b` 4.194sec (~4sec)
  - `1000b` 16.777sec (~16sec)
  - `1001b` 33.554sec (~32sec)
  - `1010b` 67.108sec (~64sec)
  - `1011b` Reserved
- **[19:16] NTMRMD** - Normal Mode Timeout Value. This field provides the value to be used for normal mode FSM and other interface time outs. The timeout duration is based on the mode value.
  - `0000b` Timer disabled
  - `0001b` 1us
  - `0010b` 1.024ms (~4ms)
  - `0011b` 16.384ms (~16ms)
  - `0100b` 65.536ms (~64ms)
  - `0101b` 262.144ms (~256ms)
  - `0110b` 1.048sec (~1sec)
  - `0111b` 4.194sec (~4sec)
  - `1000b` 16.777sec (~16sec)
  - `1001b` 33.554sec (~32sec)
  - `1010b` 67.108sec (~64sec)
  - `1011b` Reserved
- **[9:0] TMR** - CSR Clocks for 1us Tic. This field indicates the number of CSR clocks required to generate 1us tic.

#### SCS_REG1 - SCS REG 1  <sub>(§76.17.81, PDF p.4184)</sub>
- Offset: `150h` | Width: 32 | Access: RW | Reset: `0000_0000h`

NXP Reserved Register

- **[31:0] MAC_SCS1** - MAC SCS 1. NXP Reserved, All the bits must be set to "0". This field is reserved for NXP Internal use, and must always be set to "0" unless instructed by NXP. Setting any bit to "1" might cause unexpected behavior in the IP.

#### MAC_FPE_CTRL_STS - MAC FPE Control STS  <sub>(§76.17.86, PDF p.4191)</sub>
- Offset: `234h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the operation of Frame Preemption.

- **[19] TRSPSet** - Transmitted Respond Frame. when a Respond mPacket is transmitted (triggered by setting SRSP field). An interrupt can be generated for this event if FPEIE bit of MAC_Interrupt_Enable is set. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Not transmitted Respond Frame
  - `1b` transmitted Respond Frame
- **[18] TVER** - Transmitted Verify Frame. Set when a Verify mPacket is transmitted (triggered by setting SVER field). An interrupt can be generated for this event if FPEIE bit of MAC_Interrupt_Enable is set. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Not transmitted Verify Frame
  - `1b` transmitted Verify Frame
- **[17] RRSP** - Received Respond Frame. Set when a Respond mPacket is received. An interrupt can be generated for this event if FPEIE bit of MAC_Interrupt_Enable is set. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Not received Respond Frame
  - `1b` Received Respond Frame
- **[16] RVER** - Received Verify Frame. Set when a Verify mPacket is received. An interrupt can be generated for this event if FPEIE bit of MAC_Interrupt_Enable is set. Access restriction applies. Clears on read (or write of 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Not received Verify Frame
  - `1b` Received Verify Frame
- **[3] S1_SET_0** - S1 SET 0. NXP Reserved, Must be set to "0". This field is reserved for NXP Internal use, and must always be set to "0" unless instructed by NXP. Setting to "1" might cause unexpected behavior in the IP.
- **[2] SRSP** - Send Respond mPacket. When set indicates hardware to send a Respond mPacket. Reset by hardware after sending the Respond mPacket. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Send Respond mPacket is disabled
  - `1b` Send Respond mPacket is enabled
- **[1] SVER** - Send Verify mPacket. When set indicates hardware to send a verify mPacket. Reset by hardware after sending the Verify mPacket. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Send Verify mPacket is disabled
  - `1b` Send Verify mPacket is enabled
- **[0] EFPE** - Enable Tx Frame Preemption. When set Frame Preemption Tx functionality is enabled.
  - `0b` Tx Frame Preemption is disabled
  - `1b` Tx Frame Preemption is enabled

#### MAC_Presn_Time_ns - MAC Presentation Time  <sub>(§76.17.88, PDF p.4194)</sub>
- Offset: `240h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register contains the 32-bit binary rollover equivalent time of the PTP System Time in ns Exists when DWC_EQOS_FLEXI_PPS_OUT_EN is configured

- **[31:0] MPTN** - MAC 1722 Presentation Time in ns. These bits indicate the value of the 32-bit binary rollover equivalent time of the PTP System Time in ns

#### MAC_Presn_Time_Updt - MAC Presentation Time Update  <sub>(§76.17.89, PDF p.4195)</sub>
- Offset: `244h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This field holds the 32-bit value of MAC 1722 Presentation Time in ns, that should be added to the Current Presentation Time Counter value. Init happens when TSINIT is set, and update happens when the TSUPDT bit is set (TSINIT and TSINIT defined in MAC_Timestamp_ Control register). Exists when DWC_EQOS_FLEXI_PPS_OUT_EN is configured

- **[31:0] MPTU** - MAC 1722 Presentation Time Update. This field holds the init value or the update value for the presentation time. When used for update, this field holds the 32-bit value in ns, that should be added to the Current Presentation Time Counter value. Init happens when TSINIT is set, and update happens when the TSUPDT bit is set (TSINIT and TSINIT defined in MAC_Timestamp_ Control register). When ADDSUB field of MAC_System_Time_Nanoseconds_Update is set, this value is directly used for subtraction

#### Tx_Broadcast_Packets_Good - Transmit Broadcast Packets Good  <sub>(§76.17.103, PDF p.4225)</sub>
- Offset: `71Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Broadcast_Packets_ | 71Ch ; Good

This register provides the number of good broadcast packets transmitted by DWC_ether_qos.

- **[31:0] TXBCASTG** - Tx Broadcast Packets Good. This field indicates the number of good broadcast packets transmitted.

#### Tx_Multicast_Packets_Good - Transmit Multicast Packets Good  <sub>(§76.17.104, PDF p.4226)</sub>
- Offset: `720h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Multicast_Packets_G | 720h ; ood

This register provides the number of good multicast packets transmitted by DWC_ether_qos.

- **[31:0] TXMCASTG** - Tx Multicast Packets Good. This field indicates the number of good multicast packets transmitted.

#### Tx_64Octets_Packets_Good_Bad - Transmit 64-Octet Packets Good Bad  <sub>(§76.17.105, PDF p.4227)</sub>
- Offset: `724h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_64Octets_Packets_G | 724h ; ood_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length 64 bytes, exclusive of preamble and retried packets.

- **[31:0] TX64OCTGB** - Tx 64Octets Packets Good_Bad. This field indicates the number of good and bad packets transmitted with length 64 bytes, exclusive of preamble and retried packets.

#### Tx_65To127Octets_Packets_Good_Bad - Transmit 65 to 127 Octet Packets Good Bad  <sub>(§76.17.106, PDF p.4228)</sub>
- Offset: `728h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_65To127Octets_Pack 728h ; ets_Good_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length between 65 and 127 (inclusive) bytes, exclusive of preamble and retried packets.

- **[31:0] TX65_127OCTGB** - Tx 65To127Octets Packets Good Bad. This field indicates the number of good and bad packets transmitted with length between 65 and 127 (inclusive) bytes, exclusive of preamble and retried packets.

#### Tx_128To255Octets_Packets_Good_Bad - Transmit 128 to 255 Octet Packets Good Bad  <sub>(§76.17.107, PDF p.4228)</sub>
- Offset: `72Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_128To255Octets_Pac 72Ch ; kets_Good_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length between 128 to 255 (inclusive) bytes, exclusive of preamble and retried packets.

- **[31:0] ?TX128_255OCTGB** - Tx 128To255Octets Packets Good Bad. This field indicates the number of good and bad packets transmitted with length between 128 and 255 (inclusive) bytes, exclusive of preamble and retried packets.

#### Tx_256To511Octets_Packets_Good_Bad - Transmit 256 to 511 Octet Packets Good Bad  <sub>(§76.17.108, PDF p.4229)</sub>
- Offset: `730h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_256To511Octets_Pac 730h ; kets_Good_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length between 256 to 511 (inclusive) bytes, exclusive of preamble and retried packets.

- **[31:0] ?TX256_511OCTGB** - Tx 256To511Octets Packets Good Bad. This field indicates the number of good and bad packets transmitted with length between 256 and 511 (inclusive) bytes, exclusive of preamble and retried packets.

#### Tx_512To1023Octets_Packets_Good_Bad - Transmit 512 to 1023 Octet Packets Good Bad  <sub>(§76.17.109, PDF p.4230)</sub>
- Offset: `734h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_512To1023Octets_P | 734h ; ackets_Good_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length 512 to 1023 (inclusive) bytes, exclusive of preamble and retried packets.

- **[31:0] ?TX512_1023OCTGB** - Tx 512To1023Octets Packets Good Bad. This field indicates the number of good and bad packets transmitted with length between 512 and 1023 (inclusive) bytes, exclusive of preamble and retried packets.

#### Tx_1024ToMaxOctets_Packets_Good_Bad - Transmit 1024 to Max Octet Packets Good Bad  <sub>(§76.17.110, PDF p.4231)</sub>
- Offset: `738h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_1024ToMaxOctets_P | 738h ; ackets_Good_Bad

This register provides the number of good and bad packets transmitted by DWC_ether_qos with length 1024 to maxsize (inclusive) bytes, exclusive of preamble and retried packets.

- **[31:0] TX1024_MAXOCTGB** - Tx 1024ToMaxOctets Packets Good Bad. This field indicates the number of good and bad packets transmitted with length between 1024 and maxsize (inclusive) bytes, exclusive of preamble and retried packets.

#### Tx_Unicast_Packets_Good_Bad - Transmit Unicast Packets Good Bad  <sub>(§76.17.111, PDF p.4231)</sub>
- Offset: `73Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Unicast_Packets_Go | 73Ch ; od_Bad

This register provides the number of good and bad unicast packets transmitted by DWC_ether_qos.

- **[31:0] TXUCASTGB** - Tx Unicast Packets Good Bad. This field indicates the number of good and bad unicast packets transmitted.

#### Tx_Multicast_Packets_Good_Bad - Transmit Multicast Packets Good Bad  <sub>(§76.17.112, PDF p.4232)</sub>
- Offset: `740h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Multicast_Packets_G | 740h ; ood_Bad

This register provides the number of good and bad multicast packets transmitted by DWC_ether_qos.

- **[31:0] TXMCASTGB** - Tx Multicast Packets Good Bad. This field indicates the number of good and bad multicast packets transmitted.

#### Tx_Broadcast_Packets_Good_Bad - Transmit Broadcast Packets Good Bad  <sub>(§76.17.113, PDF p.4233)</sub>
- Offset: `744h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Broadcast_Packets_ | 744h ; Good_Bad

This register provides the number of good and bad broadcast packets transmitted by DWC_ether_qos.

- **[31:0] TXBCASTGB** - Tx Broadcast Packets Good Bad. This field indicates the number of good and bad broadcast packets transmitted.

#### Tx_Underflow_Error_Packets - Transmit Underflow Error Packets  <sub>(§76.17.114, PDF p.4233)</sub>
- Offset: `748h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Underflow_Error_Pac 748h ; kets

This register provides the number of packets aborted by DWC_ether_qos because of packets underflow error.

- **[31:0] TXUNDRFLW** - Tx Underflow Error Packets. This field indicates the number of packets aborted because of packets underflow error.

#### Tx_Single_Collision_Good_Packets - Transmit Single Collision Good Packets  <sub>(§76.17.115, PDF p.4234)</sub>
- Offset: `74Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Single_Collision_Goo 74Ch ; d_Packets

This register provides the number of successfully transmitted packets by DWC_ether_qos after a single collision in the half-duplex mode.

- **[31:0] TXSNGLCOLG** - Tx Single Collision Good Packets. This field indicates the number of successfully transmitted packets after a single collision in the half- duplex mode.

#### Tx_Multiple_Collision_Good_Packets - Transmit Multiple Collision Good Packets  <sub>(§76.17.116, PDF p.4235)</sub>
- Offset: `750h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Multiple_Collision_Go 750h ; od_Packets

This register provides the number of successfully transmitted packets by DWC_ether_qos after multiple collisions in the half-duplex mode.

- **[31:0] TXMULTCOLG** - Tx Multiple Collision Good Packets. This field indicates the number of successfully transmitted packets after multiple collisions in the half- duplex mode.

#### Tx_Deferred_Packets - Transmit Deferred Packets  <sub>(§76.17.117, PDF p.4236)</sub>
- Offset: `754h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of successfully transmitted by DWC_ether_qos after a deferral in the half-duplex mode.

- **[31:0] TXDEFRD** - Tx Deferred Packets. This field indicates the number of successfully transmitted after a deferral in the half-duplex mode.

#### Tx_Late_Collision_Packets - Transmit Late Collision Packets  <sub>(§76.17.118, PDF p.4236)</sub>
- Offset: `758h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Late_Collision_Packe 758h ; ts

This register provides the number of packets aborted by DWC_ether_qos because of late collision error.

- **[31:0] TXLATECOL** - Tx Late Collision Packets. This field indicates the number of packets aborted because of late collision error.

#### Tx_Excessive_Collision_Packets - Transmit Excessive Collision Packets  <sub>(§76.17.119, PDF p.4237)</sub>
- Offset: `75Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Excessive_Collision_ | 75Ch ; Packets

This register provides the number of packets aborted by DWC_ether_qos because of excessive (16) collision errors.

- **[31:0] TXEXSCOL** - Tx Excessive Collision Packets. This field indicates the number of packets aborted because of excessive (16) collision errors.

#### Tx_Carrier_Error_Packets - Transmit Carrier Error Packets  <sub>(§76.17.120, PDF p.4238)</sub>
- Offset: `760h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_Carrier_Error_Packet | 760h ; s

This register provides the number of packets aborted by DWC_ether_qos because of carrier sense error (no carrier or loss of carrier).

- **[31:0] TXCARR** - Tx Carrier Error Packets. This field indicates the number of packets aborted because of carrier sense error (no carrier or loss of carrier).

#### Tx_Pause_Packets - Transmit Pause Packets  <sub>(§76.17.124, PDF p.4241)</sub>
- Offset: `770h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of good Pause packets transmitted by DWC_ether_qos.

- **[31:0] TXPAUSE** - Tx Pause Packets. This field indicates the number of good Pause packets transmitted.

#### Tx_VLAN_Packets_Good - Transmit VLAN Packets Good  <sub>(§76.17.125, PDF p.4241)</sub>
- Offset: `774h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of good VLAN packets transmitted by DWC_ether_qos.

- **[31:0] TXVLANG** - Tx VLAN Packets Good. This field provides the number of good VLAN packets transmitted.

#### Tx_OSize_Packets_Good - Transmit O Size Packets Good  <sub>(§76.17.126, PDF p.4242)</sub>
- Offset: `778h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Tx_OSize_Packets_Goo | 778h ; d

This register provides the number of packets transmitted by DWC_ether_qos without errors and with length greater than the maxsize (1,518 or 1,522 bytes for VLAN tagged packets; 2000 bytes if enabled in S2KP bit of the MAC_Configuration register).

- **[31:0] TXOSIZG** - Tx OSize Packets Good. This field indicates the number of packets transmitted without errors and with length greater than the maxsize (1,518 or 1,522 bytes for VLAN tagged packets; 2000 bytes if enabled in S2KP bit of the MAC_Configuration register).

#### Rx_Packets_Count_Good_Bad - Receive Packets Count Good Bad  <sub>(§76.17.127, PDF p.4243)</sub>
- Offset: `780h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Packets_Count_Goo | 780h ; d_Bad

This register provides the number of good and bad packets received by DWC_ether_qos.

- **[31:0] RXPKTGB** - Rx Packets Count Good Bad. This field indicates the number of good and bad packets received.

#### Rx_Broadcast_Packets_Good - Receive Broadcast Packets Good  <sub>(§76.17.130, PDF p.4245)</sub>
- Offset: `78Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Broadcast_Packets_ | 78Ch ; Good

This register provides the number of good broadcast packets received by DWC_ether_qos.

- **[31:0] RXBCASTG** - Rx Broadcast Packets Good. This field indicates the number of good broadcast packets received.

#### Rx_Multicast_Packets_Good - Receive Multicast Packets Good  <sub>(§76.17.131, PDF p.4246)</sub>
- Offset: `790h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Multicast_Packets_G 790h ; ood

This register provides the number of good multicast packets received by DWC_ether_qos.

- **[31:0] RXMCASTG** - Rx Multicast Packets Good. This field indicates the number of good multicast packets received.

#### Rx_CRC_Error_Packets - Receive CRC Error Packets  <sub>(§76.17.132, PDF p.4246)</sub>
- Offset: `794h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of packets received by DWC_ether_qos with CRC error.

- **[31:0] RXCRCERR** - Rx CRC Error Packets. This field indicates the number of packets received with CRC error.

#### Rx_Alignment_Error_Packets - Receive Alignment Error Packets  <sub>(§76.17.133, PDF p.4247)</sub>
- Offset: `798h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Alignment_Error_Pac 798h ; kets

This register provides the number of packets received by DWC_ether_qos with alignment (dribble) error. It is valid only in 10/100 mode.

- **[31:0] RXALGNERR** - Rx Alignment Error Packets. This field indicates the number of packets received with alignment (dribble) error. It is valid only in 10/100 mode.

#### Rx_Runt_Error_Packets - Receive Runt Error Packets  <sub>(§76.17.134, PDF p.4248)</sub>
- Offset: `79Ch` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of packets received by DWC_ether_qos with runt (length less than 64 bytes and CRC error) error.

- **[31:0] RXRUNTERR** - Rx Runt Error Packets. This field indicates the number of packets received with runt (length less than 64 bytes and CRC error) error.

#### Rx_Jabber_Error_Packets - Receive Jabber Error Packets  <sub>(§76.17.135, PDF p.4249)</sub>
- Offset: `7A0h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Jabber_Error_Packet 7A0h ; s

This register provides the number of giant packets received by DWC_ether_qos with length (including CRC) greater than 1,518 bytes (1,522 bytes for VLAN tagged) and with CRC error. If Jumbo Packet mode is enabled, packets of length greater than 9,018 bytes (9,022 bytes for VLAN tagged) are considered as giant packets.

- **[31:0] RXJABERR** - Rx Jabber Error Packets. This field indicates the number of giant packets received with length (including CRC) greater than 1,518 bytes (1,522 bytes for VLAN tagged) and with CRC error. If Jumbo Packet mode is enabled, packets of length greater than 9,018 bytes (9,022 bytes for VLAN tagged) are considered as giant packets.

#### Rx_Undersize_Packets_Good - Receive Undersize Packets Good  <sub>(§76.17.136, PDF p.4249)</sub>
- Offset: `7A4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Undersize_Packets_ | 7A4h ; Good

This register provides the number of packets received by DWC_ether_qos with length less than 64 bytes, without any errors.

- **[31:0] RXUNDERSZG** - Rx Undersize Packets Good. This field indicates the number of packets received with length less than 64 bytes, without any errors.

#### Rx_Oversize_Packets_Good - Receive Oversize Packets Good  <sub>(§76.17.137, PDF p.4250)</sub>
- Offset: `7A8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Oversize_Packets_G 7A8h ; ood

This register provides the number of packets received by DWC_ether_qos without errors, with length greater than the maxsize (1,518 bytes or 1,522 bytes for VLAN tagged packets; 2000 bytes if enabled in the S2KP bit of the MAC_Configuration register).

- **[31:0] RXOVERSZG** - Rx Oversize Packets Good. This field indicates the number of packets received without errors, with length greater than the maxsize (1,518 bytes or 1,522 bytes for VLAN tagged packets; 2000 bytes if enabled in the S2KP bit of the MAC_Configuration register).

#### Rx_64Octets_Packets_Good_Bad - Receive 64 Octets Packets Good Bad  <sub>(§76.17.138, PDF p.4251)</sub>
- Offset: `7ACh` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_64Octets_Packets_G 7ACh ; ood_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length 64 bytes, exclusive of the preamble.

- **[31:0] RX64OCTGB** - Rx 64 Octets Packets Good Bad. This field indicates the number of good and bad packets received with length 64 bytes, exclusive of the preamble.

#### Rx_65To127Octets_Packets_Good_Bad - Receive 65 to 127 Octets Packets Good Bad  <sub>(§76.17.139, PDF p.4252)</sub>
- Offset: `7B0h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_65To127Octets_Pac | 7B0h ; kets_Good_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length between 65 and 127 (inclusive) bytes, exclusive of the preamble.

- **[31:0] RX65_127OCTGB** - Rx 65-127 Octets Packets Good Bad. This field indicates the number of good and bad packets received with length between 65 and 127 (inclusive) bytes, exclusive of the preamble.

#### Rx_128To255Octets_Packets_Good_Bad - Receive 128 to 255 Octets Packets Good Bad  <sub>(§76.17.140, PDF p.4252)</sub>
- Offset: `7B4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_128To255Octets_Pa | 7B4h ; ckets_Good_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length between 128 and 255 (inclusive) bytes, exclusive of the preamble.

- **[31:0] RX128_255OCTGB** - Rx 128-255 Octets Packets Good Bad. This field indicates the number of good and bad packets received with length between 128 and 255 (inclusive) bytes, exclusive of the preamble.

#### Rx_256To511Octets_Packets_Good_Bad - Receive 256 to 511 Octets Packets Good Bad  <sub>(§76.17.141, PDF p.4253)</sub>
- Offset: `7B8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_256To511Octets_Pa | 7B8h ; ckets_Good_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length between 256 and 511 (inclusive) bytes, exclusive of the preamble.

- **[31:0] RX256_511OCTGB** - Rx 256-511 Octets Packets Good Bad. This field indicates the number of good and bad packets received with length between 256 and 511 (inclusive) bytes, exclusive of the preamble.

#### Rx_512To1023Octets_Packets_Good_Bad - Receive 512 to 1023 Octets Packets Good Bad  <sub>(§76.17.142, PDF p.4254)</sub>
- Offset: `7BCh` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_512To1023Octets_P | 7BCh ; ackets_Good_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length between 512 and 1023 (inclusive) bytes, exclusive of the preamble.

- **[31:0] RX512_1023OCTGB** - RX 512-1023 Octets Packets Good Bad. This field indicates the number of good and bad packets received with length between 512 and 1023 (inclusive) bytes, exclusive of the preamble.

#### Rx_1024ToMaxOctets_Packets_Good_Bad - Receive 1024 to Max Octets Packets Good Bad  <sub>(§76.17.143, PDF p.4255)</sub>
- Offset: `7C0h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_1024ToMaxOctets_P 7C0h ; ackets_Good_Bad

This register provides the number of good and bad packets received by DWC_ether_qos with length between 1024 and maxsize (inclusive) bytes, exclusive of the preamble.

- **[31:0] RX1024_MAXOCTGB** - Rx 1024-Max Octets Good Bad. This field indicates the number of good and bad packets received with length between 1024 and maxsize (inclusive) bytes, exclusive of the preamble.

#### Rx_Unicast_Packets_Good - Receive Unicast Packets Good  <sub>(§76.17.144, PDF p.4255)</sub>
- Offset: `7C4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Unicast_Packets_Go | 7C4h ; od

This register provides the number of good unicast packets received by DWC_ether_qos.

- **[31:0] RXUCASTG** - Rx Unicast Packets Good. This field indicates the number of good unicast packets received.

#### Rx_Length_Error_Packets - Receive Length Error Packets  <sub>(§76.17.145, PDF p.4256)</sub>
- Offset: `7C8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Length_Error_Packet 7C8h ; s

This register provides the number of packets received by DWC_ether_qos with length error (Length Type field not equal to packet size), for all packets with valid length field.

- **[31:0] RXLENERR** - Rx Length Error Packets. This field indicates the number of packets received with length error (Length Type field not equal to packet size), for all packets with valid length field.

#### Rx_Out_Of_Range_Type_Packets - Receive Out of Range Type Packet  <sub>(§76.17.146, PDF p.4257)</sub>
- Offset: `7CCh` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Out_Of_Range_Type 7CCh ; _Packets

This register provides the number of packets received by DWC_ether_qos with length field not equal to the valid packet size (greater than 1,500 but less than 1,536).

- **[31:0] RXOUTOFRNG** - Rx Out of Range Type Packet. This field indicates the number of packets received with length field not equal to the valid packet size (greater than 1,500 but less than 1,536).

#### Rx_Pause_Packets - Receive Pause Packets  <sub>(§76.17.147, PDF p.4258)</sub>
- Offset: `7D0h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register provides the number of good and valid Pause packets received by DWC_ether_qos.

- **[31:0] RXPAUSEPKT** - Rx Pause Packets. This field indicates the number of good and valid Pause packets received.

#### Rx_FIFO_Overflow_Packets - Receive FIFO Overflow Packets  <sub>(§76.17.148, PDF p.4258)</sub>
- Offset: `7D4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_FIFO_Overflow_Pack 7D4h ; ets

This register provides the number of missed received packets because of FIFO overflow in DWC_ether_qos.

- **[31:0] RXFIFOOVFL** - Rx FIFO Overflow Packets. This field indicates the number of missed received packets because of FIFO overflow.

#### Rx_VLAN_Packets_Good_Bad - Receive VLAN Packets Good Bad  <sub>(§76.17.149, PDF p.4259)</sub>
- Offset: `7D8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_VLAN_Packets_Goo | 7D8h ; d_Bad

This register provides the number of good and bad VLAN packets received by DWC_ether_qos.

- **[31:0] RXVLANPKTGB** - Rx VLAN Packets Good Bad. This field indicates the number of good and bad VLAN packets received.

#### Rx_Watchdog_Error_Packets - Receive Watchdog Error Packets  <sub>(§76.17.150, PDF p.4260)</sub>
- Offset: `7DCh` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Watchdog_Error_Pac 7DCh ; kets

This register provides the number of packets received by DWC_ether_qos with error because of watchdog timeout error (packets with a data load larger than 2,048 bytes (when JE and WD bits are reset in MAC_Configuration register), 10,240 bytes (when JE bit is set and WD bit is reset in MAC_Configuration register), 16,384 bytes (when WD bit is set in MAC_Configuration register) or the value programmed in the MAC_Watchdog_Timeout register).

- **[31:0] RXWDGERR** - Rx Watchdog Error Packets. This field indicates the number of packets received with error because of watchdog timeout error (packets with a data load larger than 2,048 bytes (when JE and WD bits are reset in MAC_Configuration register), 10,240 bytes (when JE bit is set and WD bit is reset in MAC_Configuration register), 16,384 bytes (when WD bit is set in MAC_Configuration register) or the value programmed in the MAC_Watchdog_Timeout register).

#### Rx_Receive_Error_Packets - Receive Error Packets  <sub>(§76.17.151, PDF p.4261)</sub>
- Offset: `7E0h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Receive_Error_Pack | 7E0h ; ets

This register provides the number of packets received by DWC_ether_qos with Receive error or Packet Extension error on the GMII or MII interface.

- **[31:0] RXRCVERR** - Rx Receive Error Packets. This field indicates the number of packets received with Receive error or Packet Extension error on the GMII or MII interface.

#### Rx_Control_Packets_Good - Receive Control Packets Good  <sub>(§76.17.152, PDF p.4261)</sub>
- Offset: `7E4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: Rx_Control_Packets_Go | 7E4h ; od

This register provides the number of good control packets received by DWC_ether_qos.

- **[31:0] RXCTRLG** - Rx Control Packets Good. This field indicates the number of good control packets received.

#### MMC_FPE_Tx_Interrupt - MMC Transmit FPE Fragment Counter Interrupt Status  <sub>(§76.17.153, PDF p.4262)</sub>
- Offset: `8A0h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register maintains the interrupts generated from all FPE related Transmit statistics counters. The MMC FPE Transmit Interrupt register maintains the interrupts generated when transmit statistic counters reach half their maximum values (0x8000_0000 for 32 bit counter and 0x8000 for 16 bit counter), and when they cross their maximum values (0xFFFF_FFFF for 32-bit counter and 0xFFFF for 16-bit counter). When Counter Stop Rollover is set, the interrupts are set but the counter remains at all-ones. The MMC FPE Transmit Interrupt register is a 32 bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (Bits[7:0]) of the respective counter must be read to clear the interrupt bit.

- **[1] HRCIS** - MMC Tx Hold Request Counter Interrupt Status. This bit is set when the Tx_Hold_Req_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE with AV_EST Enabled configuration.
  - `0b` MMC Tx Hold Request Counter Interrupt Status not detected
  - `1b` MMC Tx Hold Request Counter Interrupt Status detected
- **[0] FCIS** - MMC Tx FPE Fragment Counter Interrupt status. This bit is set when the Tx_FPE_Fragment_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Tx FPE Fragment Counter Interrupt status not detected
  - `1b` MMC Tx FPE Fragment Counter Interrupt status detected

#### MMC_FPE_Tx_Interrupt_Mask - MMC FPE Transmit Interrupt Mask  <sub>(§76.17.154, PDF p.4263)</sub>
- Offset: `8A4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MMC_FPE_Tx_Interrupt_ 8A4h ; Mask

This register maintains the masks for interrupts generated from all FPE related Transmit statistics counters. The MMC Receive Interrupt Mask register maintains the masks for the interrupts generated when FPE related receive statistic counters reach half of their maximum value or the maximum values. This register is 32 bit wide.

- **[1] HRCIM** - MMC Transmit Hold Request Counter Interrupt Mask. Setting this bit masks the interrupt when the Tx_Hold_Req_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE with AV_EST Enabled configuration.
  - `0b` MMC Transmit Hold Request Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Hold Request Counter Interrupt Mask is enabled
- **[0] FCIM** - MMC Transmit Fragment Counter Interrupt Mask. Setting this bit masks the interrupt when the Tx_FPE_Fragment_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Transmit Fragment Counter Interrupt Mask is disabled
  - `1b` MMC Transmit Fragment Counter Interrupt Mask is enabled

#### MMC_Tx_FPE_Fragment_Cntr - Transmit FPE Fragment Counter  <sub>(§76.17.155, PDF p.4264)</sub>
- Offset: `8A8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MMC_Tx_FPE_Fragment 8A8h ; _Cntr

This register provides the number of additional mPackets transmitted due to preemption.

- **[31:0] TXFFC** - Tx FPE Fragment counter. This field indicates the number of additional mPackets that has been transmitted due to preemption Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.

#### MMC_FPE_Rx_Interrupt - MMC Receive Packet Assembly Error Counter Interrupt Status  <sub>(§76.17.157, PDF p.4266)</sub>
- Offset: `8C0h` | Width: 32 | Access: R | Reset: `0000_0000h`

This register maintains the interrupts generated from all FPE related Receive statistics counters. The MMC FPE Receive Interrupt register maintains the interrupts generated when transmit statistic counters reach half their maximum values (0x8000_0000 for 32 bit counter and 0x8000 for 16 bit counter), and when they cross their maximum values (0xFFFF_FFFF for 32-bit counter and 0xFFFF for 16-bit counter). When Counter Stop Rollover is set, the interrupts are set but the counter remains at all-ones. The MMC FPE Receive Interrupt register is a 32 bit register. An interrupt bit is cleared when the respective MMC counter that caused the interrupt is read. The least significant byte lane (Bits[7:0]) of the respective counter must be read to clear the interrupt bit.

- **[3] FCIS** - MMC Rx FPE Fragment Counter Interrupt Status. This bit is set when the Rx_FPE_Fragment_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx FPE Fragment Counter Interrupt Status not detected
  - `1b` MMC Rx FPE Fragment Counter Interrupt Status detected
- **[2] PAOCIS** - MMC Rx Packet Assembly OK Counter Interrupt Status. This bit is set when the Rx_Packet_Assemble_Ok_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet Assembly OK Counter Interrupt Status not detected
  - `1b` MMC Rx Packet Assembly OK Counter Interrupt Status detected
- **[1] PSECIS** - MMC Rx Packet SMD Error Counter Interrupt Status. This bit is set when the Rx_Packet_SMD_Err_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet SMD Error Counter Interrupt Status not detected
  - `1b` MMC Rx Packet SMD Error Counter Interrupt Status detected
- **[0] PAECIS** - MMC Rx Packet Assembly Error Counter Interrupt Status. This bit is set when the Rx_Packet_Assemble_Err_Cntr counter reaches half of the maximum value or the maximum value. Access restriction applies. Clears on read. Self-set to 1 on internal event. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet Assembly Error Counter Interrupt Status not detected
  - `1b` MMC Rx Packet Assembly Error Counter Interrupt Status detected

#### MMC_FPE_Rx_Interrupt_Mask - MMC FPE Receive Interrupt Mask  <sub>(§76.17.158, PDF p.4267)</sub>
- Offset: `8C4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MMC_FPE_Rx_Interrupt | 8C4h ; _Mask

This register maintains the masks for interrupts generated from all FPE related Receive statistics counters. The MMC Receive Interrupt Mask register maintains the masks for the interrupts generated when FPE related receive statistic counters reach half of their maximum value or the maximum values. This register is 32 bit wide.

- **[3] FCIM** - MMC Rx FPE Fragment Counter Interrupt Mask. Setting this bit masks the interrupt when the Tx_FPE_Fragment_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx FPE Fragment Counter Interrupt Mask is disabled
  - `1b` MMC Rx FPE Fragment Counter Interrupt Mask is enabled
- **[2] PAOCIM** - MMC Rx Packet Assembly OK Counter Interrupt Mask. Setting this bit masks the interrupt when the Rx_Packet_Assemble_Ok_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet Assembly OK Counter Interrupt Mask is disabled
  - `1b` MMC Rx Packet Assembly OK Counter Interrupt Mask is enabled
- **[1] PSECIM** - MMC Rx Packet SMD Error Counter Interrupt Mask. Setting this bit masks the interrupt when the R Rx_Packet_SMD_Err_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet SMD Error Counter Interrupt Mask is disabled
  - `1b` MMC Rx Packet SMD Error Counter Interrupt Mask is enabled
- **[0] PAECIM** - MMC Rx Packet Assembly Error Counter Interrupt Mask. Setting this bit masks the interrupt when the R Rx_Packet_Assemble_Err_Cntr counter reaches half of the maximum value or the maximum value. Exists when any one of the RX/TX MMC counters are enabled during FPE Enabled configuration.
  - `0b` MMC Rx Packet Assembly Error Counter Interrupt Mask is disabled
  - `1b` MMC Rx Packet Assembly Error Counter Interrupt Mask is enabled

#### MMC_Rx_FPE_Fragment_Cntr - MMC Receive FPE Fragment Counter  <sub>(§76.17.162, PDF p.4271)</sub>
- Offset: `8D4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MMC_Rx_FPE_Fragmen 8D4h ; t_Cntr

This register provides the number of additional mPackets received due to preemption.

- **[31:0] FFC** - Rx FPE Fragment Counter. This field indicates the number of additional mPackets received due to preemption Exists when at least one of the RX/TX MMC counters are enabled during FPE Enabled configuration.

#### MAC_L3_L4_Control0 - MAC Layer 3 Layer 4 Control 0  <sub>(§76.17.163, PDF p.4272)</sub>
- Offset: `900h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN0** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN0** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM0** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM0** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM0** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM0** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN0** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM0** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM0** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM0** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM0** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM0** - Layer 3 IP SA Inverse Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM0** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN0** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address0 - MAC Layer 4 Address 0  <sub>(§76.17.164, PDF p.4275)</sub>
- Offset: `904h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP0** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP0** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg0 - MAC Layer 3 Address 0 Reg 0  <sub>(§76.17.165, PDF p.4276)</sub>
- Offset: `910h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | 910h ; g0

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A00** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg0 - MAC Layer 3 Address 1 Reg 0  <sub>(§76.17.166, PDF p.4277)</sub>
- Offset: `914h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | 914h ; g0

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A10** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg0 - MAC Layer 3 Address 2 Reg 0  <sub>(§76.17.167, PDF p.4278)</sub>
- Offset: `918h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | 918h ; g0

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A20** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg0 - MAC Layer 3 Address 3 Reg 0  <sub>(§76.17.168, PDF p.4279)</sub>
- Offset: `91Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | 91Ch ; g0

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A30** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control1 - MAC Layer 3 Layer 4 Control 1  <sub>(§76.17.169, PDF p.4280)</sub>
- Offset: `930h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN1** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN1** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM1** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM1** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM1** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM1** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN1** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM1** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM1** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM1** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM1** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM1When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM1** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN1** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address1 - MAC Layer 4 Address 1  <sub>(§76.17.170, PDF p.4283)</sub>
- Offset: `934h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP1** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP1** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg1 - MAC Layer 3 Address 0 Reg 1  <sub>(§76.17.171, PDF p.4284)</sub>
- Offset: `940h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | 940h ; g1

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A01** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg1 - MAC Layer 3 Address 1 Reg 1  <sub>(§76.17.172, PDF p.4285)</sub>
- Offset: `944h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | 944h ; g1

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A11** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg1 - MAC Layer 3 Address 2 Reg 1  <sub>(§76.17.173, PDF p.4286)</sub>
- Offset: `948h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | 948h ; g1

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A21** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg1 - MAC Layer 3 Address 3 Reg 1  <sub>(§76.17.174, PDF p.4287)</sub>
- Offset: `94Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | 94Ch ; g1

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A31** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control2 - MAC Layer 3 Layer 4 Control 2  <sub>(§76.17.175, PDF p.4288)</sub>
- Offset: `960h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN2** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN2** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM2** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM2** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM2** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM2** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN2** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM2** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM2** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM2** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM2** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM2When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM2** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN2** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address2 - MAC Layer 4 Address 2  <sub>(§76.17.176, PDF p.4291)</sub>
- Offset: `964h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP2** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP2** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg2 - MAC Layer 3 Address 0 Reg 2  <sub>(§76.17.177, PDF p.4292)</sub>
- Offset: `970h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | 970h ; g2

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A02** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg2 - MAC Layer 3 Address 1 Reg 2  <sub>(§76.17.178, PDF p.4293)</sub>
- Offset: `974h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | 974h ; g2

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A12** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg2 - MAC Layer 3 Address 2 Reg 2  <sub>(§76.17.179, PDF p.4294)</sub>
- Offset: `978h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | 978h ; g2

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A22** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg2 - MAC Layer 3 Address 3 Reg 2  <sub>(§76.17.180, PDF p.4295)</sub>
- Offset: `97Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | 97Ch ; g2

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A32** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control3 - MAC Layer 3 Layer 4 Control 3  <sub>(§76.17.181, PDF p.4296)</sub>
- Offset: `990h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN3** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN3** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM3** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM3** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM3** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM3** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN3** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM3** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM3** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM3** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM3** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM3When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM3** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN3** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address3 - MAC Layer 4 Address 3  <sub>(§76.17.182, PDF p.4299)</sub>
- Offset: `994h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP3** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP3** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg3 - MAC Layer 3 Address 0 Reg 3  <sub>(§76.17.183, PDF p.4300)</sub>
- Offset: `9A0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | 9A0h ; g3

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A03** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg3 - MAC Layer 3 Address 1 Reg 3  <sub>(§76.17.184, PDF p.4301)</sub>
- Offset: `9A4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | 9A4h ; g3

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A13** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg3 - MAC Layer 3 Address 2 Reg 3  <sub>(§76.17.185, PDF p.4302)</sub>
- Offset: `9A8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | 9A8h ; g3

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A23** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg3 - MAC Layer 3 Address 3 Reg 3  <sub>(§76.17.186, PDF p.4303)</sub>
- Offset: `9ACh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | 9ACh ; g3

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A33** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control4 - MAC Layer 3 Layer 4 Control 4  <sub>(§76.17.187, PDF p.4304)</sub>
- Offset: `9C0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN4** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN4** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM4** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM4** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM4** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM4** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN4** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM4** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM4** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM4** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM4** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM4When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM4** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN4** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address4 - MAC Layer 4 Address 4  <sub>(§76.17.188, PDF p.4307)</sub>
- Offset: `9C4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP4** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP4** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg4 - MAC Layer 3 Address 0 Reg 4  <sub>(§76.17.189, PDF p.4308)</sub>
- Offset: `9D0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | 9D0h ; g4

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A04** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg4 - MAC Layer 3 Address 1 Reg 4  <sub>(§76.17.190, PDF p.4309)</sub>
- Offset: `9D4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | 9D4h ; g4

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A14** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg4 - MAC Layer 3 Address 2 Reg 4  <sub>(§76.17.191, PDF p.4310)</sub>
- Offset: `9D8h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | 9D8h ; g4

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A24** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg4 - MAC Layer 3 Address 3 Reg 4  <sub>(§76.17.192, PDF p.4311)</sub>
- Offset: `9DCh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | 9DCh ; g4

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A34** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control5 - MAC Layer 3 Layer 4 Control 5  <sub>(§76.17.193, PDF p.4312)</sub>
- Offset: `9F0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN5** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN5** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM5** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM5** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM5** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM5** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN5** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM5** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM5** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM5** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM5** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM5When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM5** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN5** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address5 - MAC Layer 4 Address 5  <sub>(§76.17.194, PDF p.4315)</sub>
- Offset: `9F4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP5** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP5** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg5 - MAC Layer 3 Address 0 Reg 5  <sub>(§76.17.195, PDF p.4316)</sub>
- Offset: `A00h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | A00h ; g5

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A05** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg5 - MAC Layer 3 Address 1 Reg 5  <sub>(§76.17.196, PDF p.4317)</sub>
- Offset: `A04h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | A04h ; g5

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A15** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg5 - MAC Layer 3 Address 2 Reg 5  <sub>(§76.17.197, PDF p.4318)</sub>
- Offset: `A08h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | A08h ; g5

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A25** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg5 - MAC Layer 3 Address 3 Reg 5  <sub>(§76.17.198, PDF p.4319)</sub>
- Offset: `A0Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | A0Ch ; g5

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A35** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control6 - MAC Layer 3 Layer 4 Control 6  <sub>(§76.17.199, PDF p.4320)</sub>
- Offset: `A20h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN6** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN6** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM6** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM6** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM6** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM6** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN6** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM6** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM6** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM6** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM6** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM6When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM6** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN6** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address6 - MAC Layer 4 Address 6  <sub>(§76.17.200, PDF p.4323)</sub>
- Offset: `A24h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP6** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP6** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg6 - MAC Layer 3 Address 0 Reg 6  <sub>(§76.17.201, PDF p.4324)</sub>
- Offset: `A30h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | A30h ; g6

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A06** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg6 - MAC Layer 3 Address 1 Reg 6  <sub>(§76.17.202, PDF p.4325)</sub>
- Offset: `A34h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | A34h ; g6

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A16** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg6 - MAC Layer 3 Address 2 Reg 6  <sub>(§76.17.203, PDF p.4326)</sub>
- Offset: `A38h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | A38h ; g6

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A26** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg6 - MAC Layer 3 Address 3 Reg 6  <sub>(§76.17.204, PDF p.4327)</sub>
- Offset: `A3Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | A3Ch ; g6

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A36** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_L3_L4_Control7 - MAC Layer 3 Layer 4 Control 7  <sub>(§76.17.205, PDF p.4328)</sub>
- Offset: `A50h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Layer 3 and Layer 4 Control register controls the operations of filter 0 of Layer 3 and Layer 4.

- **[28] DMCHEN7** - DMA Channel Select Enable. When set, this bit enables the selection of the DMA channel number for the packet that is passed by this L3_L4 filter. The DMA channel is indicated by the DMCHN bits. When this bit is reset, the DMA channel is not decided by this filter.
  - `0b` DMA Channel Select is disabled
  - `1b` DMA Channel Select is enabled
- **[25:24] DMCHN7** - DMA Channel Number. When DMCHEN is set high, this field selects the DMA Channel number to which the packet passed by this filter is routed. The width of this field depends on the number of the DMA channels present in your configuration.
- **[21] L4DPIM7** - Layer 4 Destination Port Inverse Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Destination Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4DPM0 bit is set high.
  - `0b` Layer 4 Destination Port Inverse Match is disabled
  - `1b` Layer 4 Destination Port Inverse Match is enabled
- **[20] L4DPM7** - Layer 4 Destination Port Match Enable. When this bit is set, the Layer 4 Destination Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Destination Port number field for matching.
  - `0b` Layer 4 Destination Port Match is disabled
  - `1b` Layer 4 Destination Port Match is enabled
- **[19] L4SPIM7** - Layer 4 Source Port Inverse Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for inverse matching. When this bit is reset, the Layer 4 Source Port number field is enabled for perfect matching. This bit is valid and applicable only when the L4SPM0 bit is set high.
  - `0b` Layer 4 Source Port Inverse Match is disabled
  - `1b` Layer 4 Source Port Inverse Match is enabled
- **[18] L4SPM7** - Layer 4 Source Port Match Enable. When this bit is set, the Layer 4 Source Port number field is enabled for matching. When this bit is reset, the MAC ignores the Layer 4 Source Port number field for matching.
  - `0b` Layer 4 Source Port Match is disabled
  - `1b` Layer 4 Source Port Match is enabled
- **[16] L4PEN7** - Layer 4 Protocol Enable. When this bit is set, the Source and Destination Port number fields of UDP packets are used for matching. When this bit is reset, the Source and Destination Port number fields of TCP packets are used for matching. The Layer 4 matching is done only when the L4SPM0 or L4DPM0 bit is set.
  - `0b` Layer 4 Protocol is disabled
  - `1b` Layer 4 Protocol is enabled
- **[15:11] L3HDBM7** - Layer 3 IP DA Higher Bits Match. IPv4 Packets: This field contains the number of higher bits of IP Destination Address that are matched in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: Bits[12:11] of this field correspond to Bits[6:5] of L3HSBM0 which indicate the number of lower bits of IP Source or Destination Address that are masked in the IPv6 packets. The following list describes the concatenated values of the L3HDBM0[1:0] and L3HSBM0 bits: - 0: No bits are masked. - 1: LSb[0] is masked. - 2: Two LSbs [1:0] are masked - .. - 127: All bits except MSb are masked. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set.
- **[10:6] L3HSBM7** - Layer 3 IP SA Higher Bits Match. IPv4 Packets: This field contains the number of lower bits of IP Source Address that are masked for matching in the IPv4 packets. The following list describes the values of this field: - 0: No bits are masked. - 1: LSb[0] is masked - 2: Two LSbs [1:0] are masked - .. - 31: All bits except MSb are masked. IPv6 Packets: This field contains Bits[4:0] of L3HSBM0. These bits indicate the number of higher bits of IP Source or Destination Address matched in the IPv6 packets. This field is valid and applicable only when the L3DAM0 or L3SAM0 bit is set high.
- **[5] L3DAIM7** - Layer 3 IP DA Inverse Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for inverse matching. When this bit is reset, the Layer 3 IP Destination Address field is enabled for perfect matching. This bit is valid and applicable only when the L3DAM0 bit is set high.
  - `0b` Layer 3 IP DA Inverse Match is disabled
  - `1b` Layer 3 IP DA Inverse Match is enabled
- **[4] L3DAM7** - Layer 3 IP DA Match Enable. When this bit is set, the Layer 3 IP Destination Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Destination Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3SAM0 bit because either IPv6 DA or SA can be checked for filtering.
  - `0b` Layer 3 IP DA Match is disabled
  - `1b` Layer 3 IP DA Match is enabled
- **[3] L3SAIM7When** - Layer 3 IP SA Inverse Match Enable. this bit is set, the Layer 3 IP Source Address field is enabled for inverse matching. When this bit reset, the Layer 3 IP Source Address field is enabled for perfect matching. This bit is valid and applicable only when the L3SAM0 bit is set.
  - `0b` Layer 3 IP SA Inverse Match is disabled
  - `1b` Layer 3 IP SA Inverse Match is enabled
- **[2] L3SAM7** - Layer 3 IP SA Match Enable. When this bit is set, the Layer 3 IP Source Address field is enabled for matching. When this bit is reset, the MAC ignores the Layer 3 IP Source Address field for matching. Note: When the L3PEN0 bit is set, you should set either this bit or the L3DAM0 bit because either IPv6 SA or DA can be checked for filtering.
  - `0b` Layer 3 IP SA Match is disabled
  - `1b` Layer 3 IP SA Match is enabled
- **[0] L3PEN7** - Layer 3 Protocol Enable. When this bit is set, the Layer 3 IP Source or Destination Address matching is enabled for IPv6 packets. When this bit is reset, the Layer 3 IP Source or Destination Address matching is enabled for IPv4 packets. The Layer 3 matching is done only when the L3SAM0 or L3DAM0 bit is set.
  - `0b` Layer 3 Protocol is disabled
  - `1b` Layer 3 Protocol is enabled

#### MAC_Layer4_Address7 - MAC Layer 4 Address 7  <sub>(§76.17.206, PDF p.4331)</sub>
- Offset: `A54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MAC_Layer4_Address(#i), MAC_L3_L4_Control(#i), MAC_Layer3_Addr0_Reg(#i), MAC_Layer3_Addr1_Reg(#i), MAC_Layer3_Addr2_Reg(#i) and MAC_Layer3_Addr3_Reg(#i) registers are reserved (RO with default value) if Enable Layer 3 and Layer 4 Packet Filter option is not selected while configuring the IP. You can configure the Layer 3 and Layer 4 Address Registers to be double-synchronized by selecting the Synchronize Layer 3 and Layer 4 Address Registers to Rx Clock Domain option while configuring the IP. When you select this option, the synchronization is triggered only when Bits[31:24] (in little-endian mode) or Bits[7:0] (in big-endian mode) of the Layer 3 and Layer 4 Address Registers are written. For proper synchronization updates, you should perform consecutive writes to same Layer 3 and Layer 4 Address Registers after at least four clock cycles delay of the destination clock.

- **[31:16] L4DP7** - Layer 4 Destination Port Number Field. When the L4PEN0 bit is reset and the L4DPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Destination Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4DPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Destination Port Number field in the IPv4 or IPv6 packets.
- **[15:0] L4SP7** - Layer 4 Source Port Number Field. When the L4PEN0 bit is reset and the L4SPM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the TCP Source Port Number field in the IPv4 or IPv6 packets. When the L4PEN0 and L4SPM0 bits are set in MAC_L3_L4_Control0 register, this field contains the value to be matched with the UDP Source Port Number field in the IPv4 or IPv6 packets.

#### MAC_Layer3_Addr0_Reg7 - MAC Layer 3 Address 0 Reg 7  <sub>(§76.17.207, PDF p.4332)</sub>
- Offset: `A60h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr0_Re | A60h ; g7

For IPv4 packets, the Layer 3 Address 0 Register 0 register contains the 32-bit IP Source Address field. For IPv6 packets, it contains Bits[31:0] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A07** - Layer 3 Address 0 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[31:0] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Source Address field in the IPv4 packets.

#### MAC_Layer3_Addr1_Reg7 - MAC Layer 3 Address 1 Reg 7  <sub>(§76.17.208, PDF p.4333)</sub>
- Offset: `A64h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr1_Re | A64h ; g7

For IPv4 packets, the Layer 3 Address 1 Register 0 register contains the 32-bit IP Destination Address field. For IPv6 packets, it contains Bits[63:32] of the 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A17** - Layer 3 Address 1 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[63:32] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset and the L3SAM0 bit is set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with the IP Destination Address field in the IPv4 packets.

#### MAC_Layer3_Addr2_Reg7 - MAC Layer 3 Address 2 Reg 7  <sub>(§76.17.209, PDF p.4334)</sub>
- Offset: `A68h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr2_Re | A68h ; g7

The Layer 3 Address 2 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[95:64] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A27** - Layer 3 Address 2 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[95:64] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Layer3_Addr3_Reg7 - MAC Layer 3 Address 3 Reg 7  <sub>(§76.17.210, PDF p.4335)</sub>
- Offset: `A6Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Layer3_Addr3_Re | A6Ch ; g7

The Layer 3 Address 3 Register 0 register is reserved for IPv4 packets. For IPv6 packets, it contains Bits[127:96] of 128-bit IP Source Address or Destination Address field.

- **[31:0] L3A37** - Layer 3 Address 3 Field. When the L3PEN0 and L3SAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Source Address field in the IPv6 packets. When the L3PEN0 and L3DAM0 bits are set in the MAC_L3_L4_Control0 register, this field contains the value to be matched with Bits[127:96] of the IP Destination Address field in the IPv6 packets. When the L3PEN0 bit is reset in the MAC_L3_L4_Control0 register, this field is not used.

#### MAC_Timestamp_Control - MAC Timestamp Control  <sub>(§76.17.221, PDF p.4346)</sub>
- Offset: `B00h` | Width: 32 | Access: RW | Reset: `0000_2000h`
- Offset table: MAC_Timestamp_Contro B00h ; l

This register controls the operation of the System Time generator and processing of PTP packets for timestamping in the Receiver.

- **[28] AV8021ASMEN** - AV 802.1AS Mode Enable. When this bit is set, the MAC processes only untagged PTP over Ethernet packets for providing PTP status and capturing timestamp snapshots, that is, IEEE 802.1AS mode of operation. When PTP offload feature is enabled, for the purpose of PTP offload, the transport specific field in the PTP header is generated and checked based on the value of this bit.
  - `0b` AV 802.1AS Mode is disabled
  - `1b` AV 802.1AS Mode is enabled
- **[24] TXTSSTSM** - Transmit Timestamp Status Mode. When this bit is set, the MAC overwrites the earlier transmit timestamp status even if it is not read by the software. The MAC indicates this by setting the TXTSSMIS bit of the MAC_Tx_Timestamp_Status_Nanoseconds register. When this bit is reset, the MAC ignores the timestamp status of current packet if the timestamp status of previous packet is not read by the software. The MAC indicates this by setting the TXTSSMIS bit of the MAC_Tx_Timestamp_Status_Nanoseconds register.
  - `0b` Transmit Timestamp Status Mode is disabled
  - `1b` Transmit Timestamp Status Mode is enabled
- **[20] ESTI** - External System Time Input. When this bit is set, the MAC uses the external 64-bit reference System Time input for the following: - To take the timestamp provided as status - To insert the timestamp in transmit PTP packets when One-step Timestamp or Timestamp Offload feature is enabled. When this bit is reset, the MAC uses the internal reference System Time.
  - `0b` External System Time Input is disabled
  - `1b` External System Time Input is enabled
- **[18] TSENMACADDR** - Enable MAC Address for PTP Packet Filtering. When this bit is set, the DA MAC address (that matches any MAC Address register) is used to filter the PTP packets when PTP is directly sent over Ethernet. When this bit is set, received PTP packets with DA containing a special multicast or unicast address that matches the one programmed in MAC address registers are considered for processing as indicated, when PTP is directly sent over Ethernet. For normal
time stamping operation, MAC address registers 0 to 31 is considered for unicast destination address matching. For PTP offload, only MAC address register 0 is considered for unicast destination address matching.
  - `0b` MAC Address for PTP Packet Filtering is disabled
  - `1b` MAC Address for PTP Packet Filtering is enabled
- **[17:16] SNAPTYPSEL** - Select PTP packets for Taking Snapshots. These bits, along with Bits 15 and 14, decide the set of PTP packet types for which snapshot needs to be taken. The encoding is given in Timestamp Snapshot Dependency on Register Bits Table.
- **[15] TSMSTRENA** - Enable Snapshot for Messages Relevant to Master. When this bit is set, the snapshot is taken only for the messages that are relevant to the master node. Otherwise, the snapshot is taken for the messages relevant to the slave node.
  - `0b` Snapshot for Messages Relevant to Master is disabled
  - `1b` Snapshot for Messages Relevant to Master is enabled
- **[14] TSEVNTENA** - Enable Timestamp Snapshot for Event Messages. When this bit is set, the timestamp snapshot is taken only for event messages (SYNC, Delay_Req, Pdelay_Req, or Pdelay_Resp). When this bit is reset, the snapshot is taken for all messages except Announce, Management, and Signaling. For more information about the timestamp snapshots, see Timestamp Snapshot Dependency on Register Bits Table.
  - `0b` Timestamp Snapshot for Event Messages is disabled
  - `1b` Timestamp Snapshot for Event Messages is enabled
- **[13] TSIPV4ENA** - Enable Processing of PTP Packets Sent over IPv4-UDP. When this bit is set, the MAC receiver processes the PTP packets encapsulated in IPv4-UDP packets. When this bit is reset, the MAC ignores the PTP transported over IPv4-UDP packets. This bit is set by default.
  - `0b` Processing of PTP Packets Sent over IPv4-UDP is disabled
  - `1b` Processing of PTP Packets Sent over IPv4-UDP is enabled
- **[12] TSIPV6ENA** - Enable Processing of PTP Packets Sent over IPv6-UDP. When this bit is set, the MAC receiver processes the PTP packets encapsulated in IPv6-UDP packets. When this bit is clear, the MAC ignores the PTP transported over IPv6-UDP packets.
  - `0b` Processing of PTP Packets Sent over IPv6-UDP is disabled
  - `1b` Processing of PTP Packets Sent over IPv6-UDP is enabled
- **[11] TSIPENA** - Enable Processing of PTP over Ethernet Packets. When this bit is set, the MAC receiver processes the PTP packets encapsulated directly in the Ethernet packets. When this bit is reset, the MAC ignores the PTP over Ethernet packets.
  - `0b` Processing of PTP over Ethernet Packets is disabled
  - `1b` Processing of PTP over Ethernet Packets is enabled
- **[10] TSVER2ENA** - Enable PTP Packet Processing for Version 2 Format. When this bit is set, the IEEE 1588 version 2 format is used to process the PTP packets. When this bit is reset, the IEEE 1588 version 1 format is used to process the PTP packets. The IEEE 1588 formats are described in 'PTP Processing and Control'.
  - `0b` PTP Packet Processing for Version 2 Format is disabled
  - `1b` PTP Packet Processing for Version 2 Format is enabled
- **[9] TSCTRLSSR** - Timestamp Digital or Binary Rollover Control. When this bit is set, the Timestamp Low register rolls over after 0x3B9A_C9FF value (that is, 1 nanosecond accuracy) and increments the timestamp (High) seconds. When this bit is reset, the rollover value of sub-second register is 0x7FFF_FFFF. The sub-second increment must be programmed correctly depending on the PTP reference clock frequency and the value of this bit.
  - `0b` Timestamp Digital or Binary Rollover Control is disabled
  - `1b` Timestamp Digital or Binary Rollover Control is enabled
- **[8] TSENALL** - Enable Timestamp for All Packets. When this bit is set, the timestamp snapshot is enabled for all packets received by the MAC.
  - `0b` Timestamp for All Packets disabled
  - `1b` Timestamp for All Packets enabled
- **[6] PTGE** - Presentation Time Generation Enable. When this bit is set the Presentation Time generation is enabled.
  - `0b` Presentation Time Generation is disabled
  - `1b` Presentation Time Generation is enabled
- **[5] TSADDREG** - Update Addend Register. When this bit is set, the content of the Timestamp Addend register is updated in the PTP block for fine correction. This bit is cleared when the update is complete. This bit should be zero before it is set. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Addend Register is not updated
  - `1b` Addend Register is updated
- **[3] TSUPDT** - Update Timestamp. When this bit is set, the system time is updated (added or subtracted) with the value specified in MAC_System_Time_Seconds_Update and MAC_System_Time_Nanoseconds_Update registers. This bit should be zero before updating it. This bit is reset when the update is complete in hardware. The Timestamp Higher Word register (if enabled while configuring the IP) is not updated. When Media Clock Generation and Recovery is configured (DWC_EQOS_FLEXI_PPS_OUT_EN) and enabled MAC_Presn_Time_Updt should also be updated before setting this field. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Timestamp is not updated
  - `1b` Timestamp is updated
- **[2] TSINIT** - Initialize Timestamp. When this bit is set, the system time is initialized (overwritten) with the value specified in the MAC_System_Time_Seconds_Update and MAC_System_Time_Nanoseconds_Update registers. This bit should be zero before it is updated. This bit is reset when the initialization is complete. The Timestamp Higher Word register (if enabled while configuration the IP) can only be initialized. When Media Clock Generation and Recovery is configured (DWC_EQOS_FLEXI_PPS_OUT_EN) and enabled MAC_Presn_Time_Updt should also be updated before setting this field. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Timestamp is not initialized
  - `1b` Timestamp is initialized
- **[1] TSCFUPDT** - Fine or Coarse Timestamp Update. When this bit is set, the Fine method is used to update system timestamp. When this bit is reset, Coarse method is used to update the system timestamp.
  - `0b` Coarse method is used to update system timestamp
  - `1b` Fine method is used to update system timestamp
- **[0] TSENA** - Enable Timestamp. When this bit is set, the timestamp is added for Transmit and Receive packets. When disabled, timestamp is not added for transmit and receive packets and the Timestamp Generator is also suspended. You need to initialize the Timestamp (system time) after enabling this mode. On the Receive side, the MAC processes the 1588 packets only if this bit is set.
  - `0b` Timestamp is disabled
  - `1b` Timestamp is enabled

#### MAC_Sub_Second_Increment - MAC Sub Second Increment  <sub>(§76.17.222, PDF p.4351)</sub>
- Offset: `B04h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Sub_Second_Incre B04h ; ment

This register specifies the value to be added to the internal system time register every cycle of CLK_PTP_REF_I clock.

- **[23:16] SSINC** - Sub-second Increment Value. The value programmed in this field is accumulated every clock cycle (of clk_ptp_i) with the contents of the sub-second register. For example, when the PTP clock is 50 MHz (period is 20 ns), you should program 20 (0x14) when the System Time Nanoseconds register has an accuracy of 1 ns [Bit 9 (TSCTRLSSR) is set in MAC_Timestamp_Control]. When TSCTRLSSR is clear, the Nanoseconds register has a resolution of ~0.465 ns. In this case, you should program a value of 43 (0x2B) which is derived by 20 ns/0.465.
- **[15:8] SNSINC** - Sub-nanosecond Increment Value. This field contains the sub-nanosecond increment value, represented in nanoseconds multiplied by 2^8. This value is accumulated with the sub-nanoseconds field of the subsecond register. For example, when TSCTRLSSR field in the MAC_Timestamp_Control register is set. and if the required increment is 5.3ns, then SSINC should be 0x05 and SNSINC should be 0x4C.

#### MAC_System_Time_Seconds - MAC System Time In Seconds  <sub>(§76.17.223, PDF p.4352)</sub>
- Offset: `B08h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_System_Time_Sec B08h ; onds

The System Time Seconds register, along with System Time Nanoseconds register, indicates the current value of the system time maintained by the MAC. Though it is updated on a continuous basis, there is some delay from the actual time because of clock domain transfer latencies (from CLK_PTP_REF_I to CSR clock).

- **[31:0] TSS** - Timestamp Second. The value in this field indicates the current value in seconds of the System Time maintained by the MAC.
NOTE: This field is not testable by an automated register test.

#### MAC_System_Time_Nanoseconds - MAC System Time In Nanoseconds  <sub>(§76.17.224, PDF p.4352)</sub>
- Offset: `B0Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_System_Time_Nan B0Ch ; oseconds

The System Time Nanoseconds register, along with System Time Seconds register, indicates the current value of the system time maintained by the MAC.

- **[30:0] TSSS** - Timestamp Sub Seconds. The value in this field has the sub-second representation of time, with an accuracy of 0.46 ns. When Bit 9 is set in MAC_Timestamp_Control, each bit represents 1 ns. The maximum value is 0x3B9A_C9FF after which it rolls-over to zero.
NOTE: This field is not testable by an automated register test.

#### MAC_System_Time_Seconds_Update - MAC System Time Seconds Update  <sub>(§76.17.225, PDF p.4353)</sub>
- Offset: `B10h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_System_Time_Sec B10h ; onds_Update

The System Time Seconds Update register, along with the System Time Nanoseconds Update register, initializes or updates the system time maintained by the MAC. You must write both registers before setting the TSINIT or TSUPDT bits in DWC_eqos_top_map/EQOS_MAC/MAC_Timestamp_Control.

- **[31:0] TSS** - Timestamp Seconds. The value in this field is the seconds part of the update. When ADDSUB is reset, this field must be programmed with the seconds part of the update value. When ADDSUB is set, this field must be programmed with the complement of the seconds part of the update value. For example, to subtract 2.000000001 seconds from the system time, the TSS field in the MAC_Timestamp_Seconds_Update register must be 0xFFFF_FFFE (that is, 2^32 - 2).

#### MAC_System_Time_Nanoseconds_Update - MAC System Time Nanoseconds Update  <sub>(§76.17.226, PDF p.4354)</sub>
- Offset: `B14h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_System_Time_Nan B14h ; oseconds_Update

MAC System Time Nanoseconds Update register.

- **[31] ADDSUB** - Add or Subtract Time. When this bit is set, the time value is subtracted with the contents of the update register. When this bit is reset, the time value is added with the contents of the update register.
  - `0b` Add time
  - `1b` Subtract time
- **[30:0] TSSS** - Timestamp Sub Seconds. The value in this field is the sub-seconds part of the update. - ADDSUB is 1: This field must be programmed with the complement of the sub-seconds part of the update value as described. - ADDSUB is 0: This field must be programmed with the sub-seconds part of the update value, with an accuracy based on the TSCTRLSSR bit of the MAC_Timestamp_Control register. - TSCTRLSSR field in the MAC_Timestamp_Control register is 1: -- The programmed value must be 10^9 - <sub-second value>. -- Each bit represents 1 ns and the programmed value should not exceed 0x3B9A_C9FF. - TSCTRLSSR field in the MAC_Timestamp_Control register is 0: -- The programmed value must be 2^31 - <sub- second_value>. -- Each bit represents an accuracy of 0.46 ns. For example, to subtract 2.000000001 seconds from the system time, then the TSSS field in the MAC_Timestamp_Nanoseconds_Update register must be 0x7FFF_FFFF (that is, 2^31 - 1), when TSCTRLSSR bit in MAC_Timestamp_Control is reset and 0x3B9A_C9FF (that is, 10^9 - 1), when TSCTRLSSR bit in MAC_Timestamp_Control is set.

#### MAC_Timestamp_Addend - MAC Timestamp Addend  <sub>(§76.17.227, PDF p.4355)</sub>
- Offset: `B18h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Adden B18h ; d

This register value is used only when the system time is configured for Fine Update mode (TSCFUPDT bit in the MAC_Timestamp_Control register). The content of this register is added to a 32-bit accumulator in every clock cycle (of CLK_PTP_REF_I) and the system time is updated when the accumulator overflows.

- **[31:0] TSAR** - Timestamp Addend Register. This field indicates the 32-bit time value to be added to the Accumulator register to achieve time synchronization.

#### MAC_System_Time_Higher_Word_Seconds - MAC System Time Higher Word In Seconds  <sub>(§76.17.228, PDF p.4356)</sub>
- Offset: `B1Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_System_Time_Hig | B1Ch ; her_Word_Seconds

System Time - Higher Word Seconds register.

- **[15:0] TSHWR** - Timestamp Higher Word Register. This field contains the most-significant 16-bits of timestamp seconds value. This register is optional. You can add this register by selecting the Add IEEE 1588 Higher Word Register option. This register is directly written to initialize the value and it is incremented when there is an overflow from 32-bits of the System Time Seconds register. Access restriction applies. Updated based on the event. Setting 1 sets. Setting 0 clears.
NOTE: This field is not testable by an automated register test.

#### MAC_Timestamp_Status - MAC Timestamp Status  <sub>(§76.17.229, PDF p.4357)</sub>
- Offset: `B20h` | Width: 32 | Access: R | Reset: `0000_0000h`

Timestamp Status register. All bits except Bits[27:25] gets cleared when the application reads this register.

- **[15] TXTSSIS** - Tx Timestamp Status Interrupt Status. In non-EQOS_CORE configurations when drop transmit status is enabled in MTL, this bit is set when the captured transmit timestamp is updated in the MAC_Tx_Timestamp_Status_Nanoseconds and MAC_Tx_Timestamp_Status_Seconds registers. When PTP offload feature is enabled, this bit is set when the captured transmit timestamp is updated in the MAC_Tx_Timestamp_Status_Nanoseconds and MAC_Tx_Timestamp_Status_Seconds registers, for PTO generated Delay Request and Pdelay request packets. This bit is cleared when the MAC_Tx_Timestamp_Status_Seconds register is read (or write to MAC_Tx_Timestamp_Status_Seconds register when RCWE bit of MAC_CSR_SW_Ctrl register is set).
  - `0b` Tx Timestamp Status Interrupt status not detected
  - `1b` Tx Timestamp Status Interrupt status detected
- **[9] TSTRGTERR3** - Timestamp Target Time Error. This bit is set when the latest target time programmed in the MAC_PPS3_Target_Time_Seconds and MAC_PPS3_Target_Time_Nanoseconds registers elapses. This bit is cleared when the application reads this bit. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Error status not detected
  - `1b` Timestamp Target Time Error status detected
- **[8] TSTARGT3** - Timestamp Target Time Reached for Target Time PPS3. When this bit is set and MCGREN3 of MAC_PPS_Control register is reset, it indicates that the value of system time is greater than or equal to the value specified in the MAC_PPS3_Target_Time_Seconds and MAC_PPS3_Target_Time_Nanoseconds registers. When this bit is set and MCGREN3 of MAC_PPS_Control register is set, it indicates that mcgr_dma_req_o[3] is asserted. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Reached for Target Time PPS3 status not detected
  - `1b` Timestamp Target Time Reached for Target Time PPS3 status detected
- **[7] TSTRGTERR2** - Timestamp Target Time Error. This bit is set when the latest target time programmed in the MAC_PPS2_Target_Time_Seconds and MAC_PPS2_Target_Time_Nanoseconds registers elapses. This bit is cleared when the application reads this bit. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Error status not detected
  - `1b` Timestamp Target Time Error status detected
- **[6] TSTARGT2** - Timestamp Target Time Reached for Target Time PPS2. When this bit is set and MCGREN2 of MAC_PPS_Control register is reset, it indicates that the value of system time is greater than or equal to the value specified in the MAC_PPS2_Target_Time_Seconds and MAC_PPS2_Target_Time_Nanoseconds registers. When this bit is set and MCGREN2 of MAC_PPS_Control register is set, it indicates that mcgr_dma_req_o[2] is asserted. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Reached for Target Time PPS2 status not detected
  - `1b` Timestamp Target Time Reached for Target Time PPS2 status detected
- **[5] TSTRGTERR1** - Timestamp Target Time Error. This bit is set when the latest target time programmed in the MAC_PPS1_Target_Time_Seconds and MAC_PPS1_Target_Time_Nanoseconds registers elapses. This bit is cleared when the application reads this bit. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Error status not detected
  - `1b` Timestamp Target Time Error status detected
- **[4] TSTARGT1** - Timestamp Target Time Reached for Target Time PPS1. When this bit is set and MCGREN1 of MAC_PPS_Control register is reset, it indicates that the value of system time is greater than or equal to the value specified in the MAC_PPS1_Target_Time_Seconds and MAC_PPS1_Target_Time_Nanoseconds registers. When this bit is set and MCGREN1 of MAC_PPS_Control register is set, it indicates that mcgr_dma_req_o[1] is asserted. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Reached for Target Time PPS1 status not detected
  - `1b` Timestamp Target Time Reached for Target Time PPS1 status detected
- **[3] TSTRGTERR0** - Timestamp Target Time Error. This bit is set when the latest target time programmed in the MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds registers elapses. This bit is cleared when the application reads this bit. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Error status not detected
  - `1b` Timestamp Target Time Error status detected
- **[1] TSTARGT0** - Timestamp Target Time Reached. When this bit is set and MCGREN0 of MAC_PPS_Control register is reset, it indicates that the value of system time is greater than or equal to the value specified in the MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds registers. When this bit is set and MCGREN0 of MAC_PPS_Control register is set, it indicates that mcgr_dma_req_o[0] is asserted. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Target Time Reached status not detected
  - `1b` Timestamp Target Time Reached status detected
- **[0] TSSOVF** - Timestamp Seconds Overflow. When this bit is set, it indicates that the seconds value of the timestamp (when supporting version 2 format) has overflowed beyond 32'hFFFF_FFFF. Access restriction applies. Clears on read (or this bit is written to 1 when RCWE bit in MAC_CSR_SW_Ctrl register is set). Self-set to 1 on internal event.
  - `0b` Timestamp Seconds Overflow status not detected
  - `1b` Timestamp Seconds Overflow status detected

#### MAC_Tx_Timestamp_Status_Nanoseconds - MAC Transmit Timestamp Status In Nanoseconds  <sub>(§76.17.230, PDF p.4360)</sub>
- Offset: `B30h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_Tx_Timestamp_St | B30h ; atus_Nanoseconds

This register contains the nanosecond part of timestamp captured for Transmit packets when Tx status is disabled. The MAC_Tx_Timestamp_Status_Nanoseconds register, along with MAC_Tx_Timestamp_Status_Seconds, gives the 64-bit timestamp captured for the PTP packet successfully transmitted by the MAC. This value is considered to be read by the application when the last byte of MAC_Tx_Timestamp_Status_Nanoseconds is read. In the little-endian mode, this means when bits[31:24] are read; in big-endian mode, bits[7:0] are read. If the application does not read these registers and timestamp of another packet is captured, then either the current timestamp is lost (overwritten) or the new timestamp is lost (dropped), depending on the setting of the TXTSSTSM bit of the MAC_Timestamp_Control register. The status bit TXTSSIS bit [15] in MAC_Timestamp_Status register is set when the MAC transmitter captures the timestamp.

- **[31] TXTSSMIS** - Transmit Timestamp Status Missed. When this bit is set, it indicates one of the following: - The timestamp of the current packet is ignored if TXTSSTSM bit of the MAC_Timestamp_Control register is reset - The timestamp of the previous packet is overwritten with timestamp of the current packet if TXTSSTSM bit of the MAC_Timestamp_Control register is set. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Transmit Timestamp Status Missed status not detected
  - `1b` Transmit Timestamp Status Missed status detected
- **[30:0] TXTSSLO** - Transmit Timestamp Status Low. This field contains the 31 bits of the Nanoseconds field of the Transmit packet's captured timestamp.

#### MAC_Tx_Timestamp_Status_Seconds - MAC Transmit Timestamp Status In Seconds  <sub>(§76.17.231, PDF p.4361)</sub>
- Offset: `B34h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_Tx_Timestamp_St | B34h ; atus_Seconds

The register contains the higher 32 bits of the timestamp (in seconds) captured when a PTP packet is transmitted.

- **[31:0] TXTSSHI** - Transmit Timestamp Status High. This field contains the lower 32 bits of the Seconds field of Transmit packet's captured timestamp.

#### MAC_Timestamp_Ingress_Asym_Corr - MAC Timestamp Ingress Asymmetry Correction  <sub>(§76.17.232, PDF p.4362)</sub>
- Offset: `B50h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Ingres | B50h ; s_Asym_Corr

The MAC Timestamp Ingress Asymmetry Correction register contains the Ingress Asymmetry Correction value to be used while updating correction field in PDelay_Resp PTP messages.

- **[31:0] OSTIAC** - One-Step Timestamp Ingress Asymmetry Correction. This field contains the ingress path asymmetry value to be added to correctionField of Pdelay_Resp PTP packet. The programmed value should be in units of nanoseconds and multiplied by 2^16. For example, 2.5 ns is represented as 0x00028000. The value can also be negative, which is represented in 2's complement form with bit 31 representing the sign bit.

#### MAC_Timestamp_Egress_Asym_Corr - MAC Timestamp Egress Asymmetry Correction  <sub>(§76.17.233, PDF p.4363)</sub>
- Offset: `B54h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Egres | B54h ; s_Asym_Corr

The MAC Timestamp Egress Asymmetry Correction register contains the Egress Asymmetry Correction value to be used while updating the correction field in PDelay_Req PTP messages.

- **[31:0] OSTEAC** - One-Step Timestamp Egress Asymmetry Correction. This field contains the egress path asymmetry value to be subtracted from correctionField of Pdelay_Resp PTP packet. The programmed value must be the negated value in units of nanoseconds multiplied by 2^16. For example, if the required correction is +2.5 ns, the programmed value must be 0xFFFD_8000, which is the 2's complement of 0x0002_8000(2.5 * 216). Similarly, if the required correction is -3.3 ns, the programmed value is 0x0003_4CCC (3.3 * 216).

#### MAC_Timestamp_Ingress_Corr_Nanosecond - MAC Timestamp Ingress Correction In Nanoseconds  <sub>(§76.17.234, PDF p.4364)</sub>
- Offset: `B58h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Ingres | B58h ; s_Corr_Nanosecond

This register contains the correction value in nanoseconds to be used with the captured timestamp value in the ingress path.

- **[31:0] TSIC** - Timestamp Ingress Correction. This field contains the ingress path correction value as defined by the Ingress Correction expression.

#### MAC_Timestamp_Egress_Corr_Nanosecond - MAC Timestamp Egress Correction In Nanoseconds  <sub>(§76.17.235, PDF p.4364)</sub>
- Offset: `B5Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Egres | B5Ch ; s_Corr_Nanosecond

This register contains the correction value in nanoseconds to be used with the captured timestamp value in the egress path.

- **[31:0] TSEC** - Timestamp Egress Correction. This field contains the nanoseconds part of the egress path correction value as defined by the Egress Correction expression.

#### MAC_Timestamp_Ingress_Corr_Subnanosec - MAC Timestamp Ingress Correction In Subnanoseconds  <sub>(§76.17.236, PDF p.4365)</sub>
- Offset: `B60h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Ingres | B60h ; s_Corr_Subnanosec

This register contains the sub-nanosecond part of the correction value to be used with the captured timestamp value, for ingress direction.

- **[15:8] TSICSNS** - Timestamp Ingress Correction, sub-nanoseconds. This field contains the sub-nanoseconds part of the ingress path correction value as defined by the "Ingress Correction" expression.

#### MAC_Timestamp_Egress_Corr_Subnanosec - MAC Timestamp Egress Correction In Subnanoseconds  <sub>(§76.17.237, PDF p.4366)</sub>
- Offset: `B64h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Egres | B64h ; s_Corr_Subnanosec

This register contains the sub-nanosecond part of the correction value to be used with the captured timestamp value, for egress direction.

- **[15:8] TSECSNS** - Timestamp Egress Correction, sub-nanoseconds. This field contains the sub-nanoseconds part of the egress path correction value as defined by the "Egress Correction" expression.

#### MAC_Timestamp_Ingress_Latency - MAC Timestamp Ingress Latency  <sub>(§76.17.238, PDF p.4367)</sub>
- Offset: `B68h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Ingres | B68h ; s_Latency

This register holds the Ingress MAC latency.

- **[27:16] ITLNS** - Ingress Timestamp Latency, in sub-nanoseconds. This register holds the average latency in sub-nanoseconds between the input ports (PHY_RXD_I) of MAC and the actual point (GMII/MII) where the ingress timestamp is taken. Ingress correction value is computed as described in the section, "Ingress Correction".
- **[15:8] ITLSNS** - Ingress Timestamp Latency, in nanoseconds. This register holds the average latency in nanoseconds between the input ports (PHY_RXD_I) of MAC and the actual point (GMII/MII) where the ingress timestamp is taken. Ingress correction value is computed as described in the section, "Ingress Correction".

#### MAC_Timestamp_Egress_Latency - MAC Timestamp Egress Latency  <sub>(§76.17.239, PDF p.4368)</sub>
- Offset: `B6Ch` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MAC_Timestamp_Egres | B6Ch ; s_Latency

This register holds the Egress MAC latency.

- **[27:16] ETLNS** - Egress Timestamp Latency, in sub-nanoseconds. This register holds the average latency in nanoseconds between the actual point (GMII/MII) where the egress timestamp is taken and the output ports (PHY_TXD_O) of the MAC. Ingress correction value is computed as described in the section, "Ingress Correction".
- **[15:8] ETLSNS** - Egress Timestamp Latency, in sub-nanoseconds. This register holds the average latency in sub-nanoseconds between the actual point (GMII/MII) where the egress timestamp is taken and the output ports (PHY_TXD_O) of the MAC. Ingress correction value is computed as described in the section "Ingress Correction".

#### MAC_PPS_Control - MAC PPS Control  <sub>(§76.17.240, PDF p.4369)</sub>
- Offset: `B70h` | Width: 32 | Access: RW | Reset: `0000_0000h`

PPS Control register. Bits[30:24] of this register are valid only when four Flexible PPS outputs are selected. Bits[22:16] are valid only when three or more Flexible PPS outputs are selected. Bits[14:8] are valid only when two or more Flexible PPS outputs are selected. Bits[6:4] are valid only when Flexible PPS feature is selected.

- **[31] MCGREN3** - MCGR Mode Enable for PPS3 Output. This field enables the 3rd PPS instance to operate in PPS or MCGR mode. - 1: Operates in MCGR mode - 0: Operates in PPS mode
- **[30:29] TRGTMODSEL3** - Target Time Register Mode for PPS3 Output. This field indicates the Target Time registers (MAC_PPS3_Target_Time_Seconds and MAC_PPS3_Target_Time_Nanoseconds) mode for PPS3 output signal.
  - `00b` Target Time registers are programmed only for generating the interrupt event. The Flexible PPS function must not be enabled in this mode, otherwise spurious transitions may be observed on the corresponding PTP_PPS_O output port
  - `01b` Enables MCGR Interrupt whose status bit is indicated by TSTARGT3 (MAC_Timestamp_Status[8])
  - `10b` Target Time registers are programmed for generating the interrupt event and starting or stopping the PPS0 output signal generation
  - `11b` Target Time registers are programmed only for starting or stopping the PPS0 output signal generation. No interrupt is asserted
- **[28] TIMESEL** - Time Select. When this bit is set, 64 bit PTP time is used to capture time at MCGR trigger[0] input When this bit is reset, presentation time is used to capture time at trigger input, maintaining backward compatibility
- **[27:24] PPSCMD3** - Flexible PPS3 Output Control. This field controls the flexible PPS3 output (ptp_pps_o[3]) signal. This field is similar to the PPSCMD0[2:0] field. - When MCGREN3 is 1, PPSCMD3 indicated by the 4 bits [27:24] are taken as Presentation Time Control bits for media clock generation and recovery for comparator instance 3. This field is similar to the PPSCMD0 Presentation Time Control bits. - When MCGREN3 is 0, only 3 bits from [26:24] are used as PPSCMD3 and the 4th bit must be set as 0. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
- **[23] MCGREN2** - MCGR Mode Enable for PPS2 Output. This field enables the 2nd PPS instance to operate in PPS or MCGR mode. - 1: Operates in MCGR mode - 0: Operates in PPS mode
  - `0b` 2nd PPS instance is disabled to operate in PPS or MCGR mode
  - `1b` 2nd PPS instance is enabled to operate in PPS or MCGR mode
- **[22:21] TRGTMODSEL2** - Target Time Register Mode for PPS2 Output. This field indicates the Target Time registers (MAC_PPS2_Target_Time_Seconds and MAC_PPS2_Target_Time_Nanoseconds) mode for PPS2 output signal.
  - `00b` Target Time registers are programmed only for generating the interrupt event. The Flexible PPS function must not be enabled in this mode, otherwise spurious transitions may be observed on the corresponding ptp_pps_o output port
  - `01b` Enables MCGR Interrupt whose status bit is indicated by TSTARGT2 (MAC_Timestamp_Status[6])
  - `10b` Target Time registers are programmed for generating the interrupt event and starting or stopping the PPS0 output signal generation
  - `11b` Target Time registers are programmed only for starting or stopping the PPS0 output signal generation. No interrupt is asserted
- **[19:16] PPSCMD2** - Flexible PPS2 Output Control. This field controls the flexible PPS2 output (ptp_pps_o[2]) signal. This field is similar to the PPSCMD0 field. - When MCGREN2 is 1, PPSCMD2 indicated by the 4 bits, [19:16] are taken as Presentation Time Control bits for media clock generation and recovery for comparator instance 2. This field is similar to the PPSCMD0 Presentation Time Control bits. - When MCGREN2 is 0, only 3 bits, [18:16] are used as PPSCMD2 and the 4th bit must be set as 0. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
- **[15] MCGREN1** - MCGR Mode Enable for PPS1 Output. This field enables the 1st PPS instance to operate in PPS or MCGR mode. - 1: Operates in MCGR mode - 0: Operates in PPS mode
  - `0b` 1st PPS instance is disabled to operate in PPS or MCGR mode
  - `1b` 1st PPS instance is enabled to operate in PPS or MCGR mode
- **[14:13] TRGTMODSEL1** - Target Time Register Mode for PPS1 Output. This field indicates the Target Time registers (MAC_PPS1_Target_Time_Seconds and MAC_PPS1_Target_Time_Nanoseconds) mode for PPS1 output signal.
  - `00b` Target Time registers are programmed only for generating the interrupt event. The Flexible PPS function must not be enabled in this mode, otherwise spurious transitions may be observed on the corresponding PTP_PPS_O output port
  - `01b` Enables MCGR Interrupt whose status bit is indicated by TSTARGT1 (MAC_Timestamp_Status[4])
  - `10b` Target Time registers are programmed for generating the interrupt event and starting or stopping the PPS0 output signal generation
  - `11b` Target Time registers are programmed only for starting or stopping the PPS0 output signal generation. No interrupt is asserted
- **[11:8] PPSCMD1** - Flexible PPS1 Output Control. This field controls the flexible PPS1 output (ptp_pps_o[1]) signal. This field is similar to the PPSCMD0 field. - When MCGREN1 is 1, PPSCMD1 indicated by the 4 bits [11:8] are taken as Presentation Time Control bits for media clock generation and recovery for comparator instance 1. This field is similar to the PPSCMD0 Presentation Time Control bits. - When MCGREN1 is 0, only 3 bits, [10:8] are used as
PPSCMD1 and the 4th bit must be set as 0. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
- **[7] MCGREN0** - MCGR Mode Enable for PPS0 Output. This field enables the 0th PPS instance to operate in PPS or MCGR mode. When set it operates in MCGR mode and on reset it operates in PPS mode.
  - `0b` 0th PPS instance is enabled to operate in PPS mode
  - `1b` 0th PPS instance is enabled to operate in MCGR mode
- **[6:5] TRGTMODSEL0** - Target Time Register Mode for PPS0 Output. This field indicates the Target Time registers (MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds) mode for PPS0 output signal.
  - `00b` Target Time registers are programmed only for generating the interrupt event. The Flexible PPS function must not be enabled in this mode, otherwise spurious transitions may be observed on the corresponding PTP_PPS_O output port
  - `01b` Enables MCGR Interrupt whose status bit is indicated by TSTARGT0 (MAC_Timestamp_Status[1])
  - `10b` Target Time registers are programmed for generating the interrupt event and starting or stopping the PPS0 output signal generation
  - `11b` Target Time registers are programmed only for starting or stopping the PPS0 output signal generation. No interrupt is asserted
- **[4] PPSEN0** - Flexible PPS Output Mode Enable. When this bit is - 1: Bits[3:0] function as PPSCMD. - 0: Bits[3:0] function as PPSCTRL (Fixed PPS mode).
  - `0b` Flexible PPS Output Mode is disabled
  - `1b` Flexible PPS Output Mode is enabled
- **[3:0] PPSCTRL_PPSCMD** - PPS Output Frequency Control. This field controls the frequency of the PPS0 output (ptp_pps_o[0]) signal. The default value of PPSCTRL is 0000, and the PPS output is 1 pulse (of width clk_ptp_i) every second. For other values of PPSCTRL, the PPS output becomes a generated clock of following frequencies: - 0001: The binary rollover is 2 Hz, and the digital rollover is 1 Hz. - 0010: The binary rollover is 4 Hz, and the digital rollover is 2 Hz. - 0011: The binary rollover is 8 Hz, and the digital rollover is 4 Hz. - 0100: The binary rollover is 16 Hz, and the digital rollover is 8 Hz. - .. - 1111: The binary rollover is 32.768 KHz and the digital rollover is 16.384 KHz. Note: In the binary rollover mode, the PPS output (ptp_pps_o) has a duty cycle of 50 percent with these frequencies. In the digital rollover mode, the PPS output frequency is an average number. The actual clock is of different frequency that gets synchronized every second. For example: - When PPSCTRL = 0001, the PPS (1 Hz) has a low period of 537 ms and a high period of 463 ms - When PPSCTRL = 0010, the PPS (2 Hz) is a sequence of One clock of 50 percent duty cycle and 537 ms period Second clock of 463 ms period (268 ms low and 195 ms high) - When PPSCTRL = 0011, the PPS (4 Hz) is a sequence of Three clocks of 50 percent duty cycle and 268 ms period Fourth clock of 195 ms period (134 ms low and 61 ms high) This behavior is because of the non-linear toggling of bits in the digital rollover mode in the MAC_System_Time_Nanoseconds
register. or Flexible PPS Output (ptp_pps_o[0]) Control Programming these bits with a non-zero value instructs the MAC to initiate an event. When the command is transferred or synchronized to the PTP clock domain, these bits get cleared automatically. The software should ensure that these bits are programmed only when they are 'all-zero'. The following list describes the values of PPSCMD0: - 0000: No Command - 0001: START Single Pulse This command generates single pulse rising at the start point defined in MAC_PPS0_Target_Time_Seconds and MAC_PPS0_Target_Time_Nanoseconds register and of a duration defined in the PPS0 Width Register. - 0010: START Pulse Train This command generates the train of pulses rising at the start point defined in the Target Time Registers and of a duration defined in the PPS0 Width Register and repeated at interval defined in the PPS Interval Register. By default, the PPS pulse train is free-running unless stopped by the 'Stop Pulse train at time' or 'Stop Pulse Train immediately' commands. - 0011: Cancel START This command cancels the START Single Pulse and START Pulse Train commands if the system time has not crossed the programmed start time. - 0100: STOP Pulse train at time This command stops the train of pulses initiated by the START Pulse Train command (PPSCMD = 0010) after the time programmed in the Target Time registers elapses. - 0101: STOP Pulse Train immediately This command immediately stops the train of pulses initiated by the START Pulse Train command (PPSCMD = 0010). - 110: Cancel STOP Pulse train This command cancels the STOP pulse train at time command if the programmed stop time has not elapsed. The PPS pulse train becomes free-running on the successful execution of this command. - 0111-1111: Reserved or Presentation Time Control When MCGREN0 is 1, these bits are treated as Presentation time control bits. The following list describes the values of PPSCMD0: - 0000: MCGR operation is not carried out. If set to this value in the mid of clock recovery or generation, all the processing inputs are flushed - 0001: Capture the Presentation time at the rising edge of MCG_PST_TRIG_I[0] into the MAC_PPS0_Target_Time_Seconds register - 0010: Capture the Presentation time at the falling edge of MCG_PST_TRIG_I[0] into the MAC_PPS0_Target_Time_Seconds register - 0011: Capture the Presentation time at both edges of MCG_PST_TRIG_I[0] into the MAC_PPS0_Target_Time_Seconds register - 0100-1000: Reserved - 1001: Toggle output on compare - 1010: Pulse output low on compare for one PTP-clock cycle - 1011: Pulse output high on compare for one PTP-clock cycle - 1100-1111: Reserved

#### MAC_PPS0_Target_Time_Seconds - MAC PPS0 Target Time In Seconds  <sub>(§76.17.241, PDF p.4373)</sub>
- Offset: `B80h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS0_Target_Tim | B80h ; e_Seconds

The PPS Target Time Seconds register, along with PPS Target Time Nanoseconds register, is used to schedule an interrupt event [Bit 1 of MAC_Timestamp_Status] when the system time exceeds the value programmed in these registers.

- **[31:0] TSTRH0** - PPS Target Time Seconds Register. This field stores the time in seconds. When the timestamp value matches or exceeds both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on Target Time mode selected for the corresponding PPS output in the MAC_PPS_Control register. If DWC_EQOS_FLEXI_PPS_OUT_EN is enabled in the configuration and PTGE field of MAC_Timestamp_Control Register is set with Presentation time control set in recovery mode, then these bits indicate the TPT being programmed by the application and in generation mode it indicates the CPT generated at the sampled trigger.

#### MAC_PPS0_Target_Time_Nanoseconds - MAC PPS0 Target Time In Nanoseconds  <sub>(§76.17.242, PDF p.4374)</sub>
- Offset: `B84h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS0_Target_Tim | B84h ; e_Nanoseconds

PPS0 Target Time Nanoseconds register.

- **[31] TRGTBUSY0** - PPS Target Time Register Busy. The MAC sets this bit when the PPSCMD0 field in the MAC_PPS_Control register is programmed to 010 or 011. Programming the PPSCMD0 field to 010 or 011 instructs the MAC to synchronize the Target Time Registers to the PTP clock domain. The MAC clears this bit after synchronizing the Target Time Registers to the PTP clock domain The application must not update the Target Time Registers when this bit is read as 1. Otherwise, the synchronization of the previous programmed time gets corrupted.
NOTE: This field is not testable by an automated register test.
  - `0b` PPS Target Time Register Busy status is not detected
  - `1b` PPS Target Time Register Busy is detected
- **[30:0] TTSL0** - Target Time Low for PPS Register. This register stores the time in (signed) nanoseconds. When the value of the timestamp matches the value in both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on the TRGTMODSEL0 field (Bits [6:5]) in MAC_PPS_Control. When the TSCTRLSSR bit is reset in the MAC_Timestamp_Control register, this value should be (time in ns / 0.465). The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. When the TSCTRLSSR bit is set in the MAC_Timestamp_Control register, this value should not exceed 0x3B9A_C9FF. The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.

#### MAC_PPS0_Interval - MAC PPS0 Interval  <sub>(§76.17.243, PDF p.4375)</sub>
- Offset: `B88h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Interval register contains the number of units of sub-second increment value between the rising edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSINT0** - PPS Output Signal Interval. These bits store the interval between the rising edges of PPS0 signal output. The interval is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if the PTP reference clock is 50 MHz (period of 20 ns), and desired interval between the rising edges of PPS0 signal output is 100 ns (that is, 5 units of sub-second increment value), you should program value 4 (5-1) in this register.

#### MAC_PPS0_Width - MAC PPS0 Width  <sub>(§76.17.244, PDF p.4376)</sub>
- Offset: `B8Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Width register contains the number of units of sub-second increment value between the rising and corresponding falling edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSWIDTH0** - PPS Output Signal Width. These bits store the width between the rising edge and corresponding falling edge of PPS0 signal output. The width is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if PTP reference clock is 50 MHz (period of 20 ns), and width between the rising and corresponding falling edges of PPS0 signal output is 80 ns (that is, four units of sub-second increment value), you should program value 3 (4-1) in this register. Note: The value programmed in this register must be lesser than the value programmed in MAC_PPS0_Interval.

#### MAC_PPS1_Target_Time_Seconds - MAC PPS1 Target Time In Seconds  <sub>(§76.17.245, PDF p.4377)</sub>
- Offset: `B90h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS1_Target_Tim | B90h ; e_Seconds

The PPS Target Time Seconds register, along with PPS Target Time Nanoseconds register, is used to schedule an interrupt event [Bit 1 of MAC_Timestamp_Status] when the system time exceeds the value programmed in these registers.

- **[31:0] TSTRH1** - PPS Target Time Seconds Register. This field stores the time in seconds. When the timestamp value matches or exceeds both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on Target Time mode selected for the corresponding PPS output in the MAC_PPS_Control register. If DWC_EQOS_FLEXI_PPS_OUT_EN is enabled in the configuration and PTGE field of MAC_Timestamp_Control Register is set with Presentation time control set in recovery mode, then these bits indicate the TPT being programmed by the application and in generation mode it indicates the CPT generated at the sampled trigger.

#### MAC_PPS1_Target_Time_Nanoseconds - MAC PPS1 Target Time In Nanoseconds  <sub>(§76.17.246, PDF p.4378)</sub>
- Offset: `B94h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS1_Target_Tim | B94h ; e_Nanoseconds

PPS0 Target Time Nanoseconds register.

- **[31] TRGTBUSY1** - PPS Target Time Register Busy. The MAC sets this bit when the PPSCMD0 field in the MAC_PPS_Control register is programmed to 010 or 011. Programming the PPSCMD0 field to 010 or 011 instructs the MAC to synchronize the Target Time Registers to the PTP clock domain. The MAC clears this bit after synchronizing the Target Time Registers to the PTP clock domain The application must not update the Target Time Registers when this bit is read as 1. Otherwise, the synchronization of the previous programmed time gets corrupted.
NOTE: This field is not testable by an automated register test.
  - `0b` PPS Target Time Register Busy status is not detected
  - `1b` PPS Target Time Register Busy is detected
- **[30:0] TTSL1** - Target Time Low for PPS Register. This register stores the time in (signed) nanoseconds. When the value of the timestamp matches the value in both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on the TRGTMODSEL0 field (Bits [6:5]) in MAC_PPS_Control. When the TSCTRLSSR bit is reset in the MAC_Timestamp_Control register, this value should be (time in ns / 0.465). The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. When the TSCTRLSSR bit is set in the MAC_Timestamp_Control register, this value should not exceed 0x3B9A_C9FF. The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.

#### MAC_PPS1_Interval - MAC PPS1 Interval  <sub>(§76.17.247, PDF p.4379)</sub>
- Offset: `B98h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Interval register contains the number of units of sub-second increment value between the rising edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSINT1** - PPS Output Signal Interval. These bits store the interval between the rising edges of PPS0 signal output. The interval is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if the PTP reference clock is 50 MHz (period of 20 ns), and desired interval between the rising edges of PPS0 signal output is 100 ns (that is, 5 units of sub-second increment value), you should program value 4 (5-1) in this register.

#### MAC_PPS1_Width - MAC PPS1 Width  <sub>(§76.17.248, PDF p.4380)</sub>
- Offset: `B9Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Width register contains the number of units of sub-second increment value between the rising and corresponding falling edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSWIDTH1** - PPS Output Signal Width. These bits store the width between the rising edge and corresponding falling edge of PPS0 signal output. The width is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if PTP reference clock is 50 MHz (period of 20 ns), and width between the rising and corresponding falling edges of PPS0 signal output is 80 ns (that is, four units of sub-second increment value), you should program value 3 (4-1) in this register. Note: The value programmed in this register must be lesser than the value programmed in MAC_PPS0_Interval.

#### MAC_PPS2_Target_Time_Seconds - MAC PPS2 Target Time In Seconds  <sub>(§76.17.249, PDF p.4381)</sub>
- Offset: `BA0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS2_Target_Tim | BA0h ; e_Seconds

The PPS Target Time Seconds register, along with PPS Target Time Nanoseconds register, is used to schedule an interrupt event [Bit 1 of MAC_Timestamp_Status] when the system time exceeds the value programmed in these registers.

- **[31:0] TSTRH2** - PPS Target Time Seconds Register. This field stores the time in seconds. When the timestamp value matches or exceeds both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on Target Time mode selected for the corresponding PPS output in the MAC_PPS_Control register. If DWC_EQOS_FLEXI_PPS_OUT_EN is enabled in the configuration and PTGE field of MAC_Timestamp_Control Register is set with Presentation time control set in recovery mode, then these bits indicate the TPT being programmed by the application and in generation mode it indicates the CPT generated at the sampled trigger.

#### MAC_PPS2_Target_Time_Nanoseconds - MAC PPS2 Target Time In Nanoseconds  <sub>(§76.17.250, PDF p.4382)</sub>
- Offset: `BA4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS2_Target_Tim | BA4h ; e_Nanoseconds

PPS0 Target Time Nanoseconds register.

- **[31] TRGTBUSY2** - PPS Target Time Register Busy. The MAC sets this bit when the PPSCMD0 field in the MAC_PPS_Control register is programmed to 010 or 011. Programming the PPSCMD0 field to 010 or 011 instructs the MAC to synchronize the Target Time Registers to the PTP clock domain. The MAC clears this bit after synchronizing the Target Time Registers to the PTP clock domain The application must not update the Target Time Registers when this bit is read as 1. Otherwise, the synchronization of the previous programmed time gets corrupted.
NOTE: This field is not testable by an automated register test.
  - `0b` PPS Target Time Register Busy status is not detected
  - `1b` PPS Target Time Register Busy is detected
- **[30:0] TTSL2** - Target Time Low for PPS Register. This register stores the time in (signed) nanoseconds. When the value of the timestamp matches the value in both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on the TRGTMODSEL0 field (Bits [6:5]) in MAC_PPS_Control. When the TSCTRLSSR bit is reset in the MAC_Timestamp_Control register, this value should be (time in ns / 0.465). The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. When the TSCTRLSSR bit is set in the MAC_Timestamp_Control register, this value should not exceed 0x3B9A_C9FF. The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.

#### MAC_PPS2_Interval - MAC PPS2 Interval  <sub>(§76.17.251, PDF p.4383)</sub>
- Offset: `BA8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Interval register contains the number of units of sub-second increment value between the rising edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSINT2** - PPS Output Signal Interval. These bits store the interval between the rising edges of PPS0 signal output. The interval is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if the PTP reference clock is 50 MHz (period of 20 ns), and desired interval between the rising edges of PPS0 signal output is 100 ns (that is, 5 units of sub-second increment value), you should program value 4 (5-1) in this register.

#### MAC_PPS2_Width - MAC PPS2 Width  <sub>(§76.17.252, PDF p.4384)</sub>
- Offset: `BACh` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Width register contains the number of units of sub-second increment value between the rising and corresponding falling edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSWIDTH2** - PPS Output Signal Width. These bits store the width between the rising edge and corresponding falling edge of PPS0 signal output. The width is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if PTP reference clock is 50 MHz (period of 20 ns), and width between the rising and corresponding falling edges of PPS0 signal output is 80 ns (that is, four units of sub-second increment value), you should program value 3 (4-1) in this register. Note: The value programmed in this register must be lesser than the value programmed in MAC_PPS0_Interval.

#### MAC_PPS3_Target_Time_Seconds - MAC PPS3 Target Time In Seconds  <sub>(§76.17.253, PDF p.4385)</sub>
- Offset: `BB0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS3_Target_Tim | BB0h ; e_Seconds

The PPS Target Time Seconds register, along with PPS Target Time Nanoseconds register, is used to schedule an interrupt event [Bit 1 of MAC_Timestamp_Status] when the system time exceeds the value programmed in these registers.

- **[31:0] TSTRH3** - PPS Target Time Seconds Register. This field stores the time in seconds. When the timestamp value matches or exceeds both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on Target Time mode selected for the corresponding PPS output in the MAC_PPS_Control register. If DWC_EQOS_FLEXI_PPS_OUT_EN is enabled in the configuration and PTGE field of MAC_Timestamp_Control Register is set with Presentation time control set in recovery mode, then these bits indicate the TPT being programmed by the application and in generation mode it indicates the CPT generated at the sampled trigger.

#### MAC_PPS3_Target_Time_Nanoseconds - MAC PPS3 Target Time In Nanoseconds  <sub>(§76.17.254, PDF p.4386)</sub>
- Offset: `BB4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MAC_PPS3_Target_Tim | BB4h ; e_Nanoseconds

PPS0 Target Time Nanoseconds register.

- **[31] TRGTBUSY3** - PPS Target Time Register Busy. The MAC sets this bit when the PPSCMD0 field in the MAC_PPS_Control register is programmed to 010 or 011. Programming the PPSCMD0 field to 010 or 011 instructs the MAC to synchronize the Target Time Registers to the PTP clock domain. The MAC clears this bit after synchronizing the Target Time Registers to the PTP clock domain The application must not update the Target Time Registers when this bit is read as 1. Otherwise, the synchronization of the previous programmed time gets corrupted.
NOTE: This field is not testable by an automated register test.
  - `0b` PPS Target Time Register Busy status is not detected
  - `1b` PPS Target Time Register Busy is detected
- **[30:0] TTSL3** - Target Time Low for PPS Register. This register stores the time in (signed) nanoseconds. When the value of the timestamp matches the value in both Target Timestamp registers, the MAC starts or stops the PPS signal output and generates an interrupt (if enabled) based on the TRGTMODSEL0 field (Bits [6:5]) in MAC_PPS_Control. When the TSCTRLSSR bit is reset in the MAC_Timestamp_Control register, this value should be (time in ns / 0.465). The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. When the TSCTRLSSR bit is set in the MAC_Timestamp_Control register, this value should not exceed 0x3B9A_C9FF. The actual start or stop time of the PPS signal output might have an error margin up to one unit of sub-second increment value. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.

#### MAC_PPS3_Interval - MAC PPS3 Interval  <sub>(§76.17.255, PDF p.4387)</sub>
- Offset: `BB8h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Interval register contains the number of units of sub-second increment value between the rising edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSINT3** - PPS Output Signal Interval. These bits store the interval between the rising edges of PPS0 signal output. The interval is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if the PTP reference clock is 50 MHz (period of 20 ns), and desired interval between the rising edges of PPS0 signal output is 100 ns (that is, 5 units of sub-second increment value), you should program value 4 (5-1) in this register.

#### MAC_PPS3_Width - MAC PPS3 Width  <sub>(§76.17.256, PDF p.4388)</sub>
- Offset: `BBCh` | Width: 32 | Access: RW | Reset: `0000_0000h`

The PPS0 Width register contains the number of units of sub-second increment value between the rising and corresponding falling edges of PPS0 signal output (PTP_PPS_O[0]).

- **[31:0] PPSWIDTH3** - PPS Output Signal Width. These bits store the width between the rising edge and corresponding falling edge of PPS0 signal output. The width is stored in terms of number of units of sub-second increment value. You need to program one value less than the required interval. For example, if PTP reference clock is 50 MHz (period of 20 ns), and width between the rising and corresponding falling edges of PPS0 signal output is 80 ns (that is, four units of sub-second increment value), you should program value 3 (4-1) in this register. Note: The value programmed in this register must be lesser than the value programmed in MAC_PPS0_Interval.

#### MTL_TBS_CTRL - MTL TBS Control  <sub>(§76.17.263, PDF p.4402)</sub>
- Offset: `C40h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the operation of Time Based Scheduling.

- **[31:8] LEOS** - Launch Expiry Offset. The value in units of 256 nanoseconds that has to be added to the Launch time to compute the Launch Expiry time. Value valid only when LEOV is set. Max value: 999,999,999 ns, additionally should be smaller than CTR-1 value when ESTM mode is set since this value is a modulo CTR value.
- **[6:4] LEGOS** - Launch Expiry GSN Offset. The number GSN slots that has to be added to the Launch GSN to compute the Launch Expiry time. Value valid only when LEOV is set.
- **[1] LEOV** - Launch Expiry Offset Valid. When set indicates the LEOS field is valid. When not set, indicates the Launch Expiry Offset is not valid and the MTL must not check for Launch expiry time.
  - `0b` LEOS field is invalid
  - `1b` LEOS field is valid
- **[0] ESTM** - EST offset Mode. When this bit is set, the Launch Time value used in Time Based Scheduling is interpreted as an EST offset value and is added to the Base Time Register (BTR) of the current list. When reset, the Launch Time value is used as an absolute value that should be compared with the System time [39:8].
  - `0b` EST offset Mode is disabled
  - `1b` EST offset Mode is enabled

#### MTL_EST_Control - MTL EST Control  <sub>(§76.17.264, PDF p.4404)</sub>
- Offset: `C50h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the operation of Enhancements to Scheduled Transmission (IEEE802.1Qbv).

- **[31:24] PTOV** - PTP Time Offset Value. The value of PTP Clock period multiplied by 6 in nanoseconds. This value is needed to avoid transmission overruns at the beginning of the installation of a new GCL.
- **[23:12] CTOV** - Current Time Offset Value. Provides a 12 bit time offset value in nano second that is added to the current time to compensate for all the implementation pipeline delays such as the CDC sync delay, buffering delays, data path delays and so on. This offset helps to ensure that the impact of gate controls is visible on the line exactly at the pre-determined schedule (or as close to the schedule as possible).
- **[10:8] TILS** - Time Interval Left Shift Amount. This field provides the left shift amount for the programmed Time Interval values used in the Gate Control Lists. - 000: No left shift needed (equal to x1ns) - 001: Left shift TI by 1 bit (equal to x2ns) - 010: Left shift TI by 2 bits (equal to x4ns) - . - . - 100: Left shift TI by 7 bits (equal to x128ns) Based on the configuration one or more bits of this field should be treated as Reserved/Read-Only.
- **[7:6] LCSE** - Loop Count to report Scheduling Error. Programmable number of GCL list iterations before reporting an HLBS error defined in EST_Status register.
  - `00b` 4 iterations
  - `01b` 8 iterations
  - `10b` 16 iterations
  - `11b` 32 iterations
- **[5] DFBS** - Drop Frames causing Scheduling Error. When set frames reported to cause HOL Blocking due to not getting scheduled (HLBS field of EST_Status register) after 4,8,16,32 (based on LCSE field of this register) GCL iterations are dropped.
  - `0b` Do not Drop Frames causing Scheduling Error
  - `1b` Drop Frames causing Scheduling Error
- **[4] DDBF** - Do not Drop frames during Frame Size Error. When set, frames are not be dropped during Head-of-Line blocking due to Frame Size Error (HLBF field of EST_Status register).
  - `0b` Drop frames during Frame Size Error
  - `1b` Do not Drop frames during Frame Size Error
- **[3] QHLBF** - Quick Assertion of HLBF Error. When set, Time Window for Head-of-Line blocking due to Frame Size Error is 1 to 2 loop count of GCL list.On reset,Time Window for Head-of-Line blocking due to Frame Size Error is 2 to 3 loop counts of GCL list.
  - `0b` Disable Quick assertion of HLBF error
  - `1b` Quick Assertion of HLBF Error
- **[1] SSWL** - Switch to S/W owned list. When set indicates that the software has programmed that list that it currently owns (SWOL) and the hardware should switch to the new list based on the new BTR. Hardware clears this bit when the switch to the SWOL happens to indicate the completion of the switch or when an BTR error (BTRE in Status register) is set. When BTRE is set this bit is cleared but SWOL is not updated as the switch was not successful. Access restriction applies. Setting 1 sets. Self-cleared. Setting 0 has no effect.
  - `0b` Switch to S/W owned list is disabled
  - `1b` Switch to S/W owned list is enabled
- **[0] EEST** - Enable EST. When reset, the gate control list processing is halted and all gates are assumed to be in Open state. Should be set for the hardware to start processing the gate control lists. During the toggle from 0 to 1,
the gate control list processing starts only after the SSWL bit it set. When DWC_EQOS_ASP_ECC is selected during the configuration, if any uncorrectable error is detected in the EST memory the hardware resets this bit and disables the EST function.
  - `0b` EST is disabled
  - `1b` EST is enabled

#### MTL_EST_Ext_Control - MTL EST Extended Control  <sub>(§76.17.265, PDF p.4406)</sub>
- Offset: `C54h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register indicates the number of Overhead bytes for EST related scheduling.

- **[5:0] OVHD** - Overhead Bytes Value. This field indicates the fixed overhead for every packet to account for EST Scheduler Delay, IPG or EIPG, and Preamble bytes.

#### MTL_EST_Status - MTL EST Status  <sub>(§76.17.266, PDF p.4407)</sub>
- Offset: `C58h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register provides Status related to Enhancements to Scheduled Transmission (IEEE802.1Qbv).

- **[19:16] CGSN** - Current GCL Slot Number. Indicates the slot number of the GCL list. Slot number is a modulo 16 count of the GCL List loops executed so far. Even if a new GCL list is installed, the count is incremental.
- **[15:8] BTRL** - BTR Error Loop Count. Provides the minimum count (N) for which the equation Current Time =< New BTR + (N * New Cycle Time) becomes true. N = "11111111" indicates the iterations exceeded the value of 128 and the hardware was not able to update New BTR to be equal to or greater than Current Time. Software intervention is needed to update the New BTR. Value cleared when BTRE field of this register is cleared.
- **[7] SWOL** - S/W owned list. When '0' indicates Gate control list number "0" is owned by software and when "1" indicates the Gate Control list "1" is owned by the software. Any reads/writes by the software (using indirect access through GCL_Control) is directed to the list indicated by this value by default. The inverse of this value is treated as HWOL. R/W operations performed by hardware are directed to the list pointed by HWOL by default.
  - `0b` Gate control list number "0" is owned by software
  - `1b` Gate control list number "1" is owned by software
- **[4] CGCE** - Constant Gate Control Error. This error occurs when the list length (LLR) is 1 and the Cycle Time (CTR) is less than or equal to the programmed Time Interval (TI) value after the optional Left Shifting. This implies, Gates are either always Closed or always Open based on the Gate Control values; the same effect can be achieved by other simpler (non TSN) programming mechanisms. Since the implementation does not support such a programming an error is reported. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
  - `0b` Constant Gate Control Error not detected
  - `1b` Constant Gate Control Error detected
- **[3] HLBS** - Head-Of-Line Blocking due to Scheduling. Set when the frame is not able to win arbitration and get scheduled even after 4 iterations of the GCL. Indicates to software a potential programming error. The one hot encoded values of the Queue Numbers that are not able to make progress are indicated in the MTL_EST_Sch_Error register. Bit cleared when MTL_EST_Sch_Error register is all zeros.
  - `0b` Head-Of-Line Blocking due to Scheduling not detected
  - `1b` Head-Of-Line Blocking due to Scheduling detected
- **[2] HLBF** - Head-Of-Line Blocking due to Frame Size. Set when HOL Blocking is noticed on one or more Queues as a result of none of the Time Intervals of gate open in the GCL being greater than or equal to the duration needed for frame size (or frame fragment size when preemption is enabled) transmission. The one hot encoded Queue numbers that are experiencing HLBF are indicated in the MTL_EST_Frm_Size_Error register. Additionally, the first Queue number that experienced HLBF along with the frame size is captured in MTL_EST_Frm_Size_Capture register. Bit cleared when MTL_EST_Frame_Size_ Error register is all zeros.
  - `0b` Head-Of-Line Blocking due to Frame Size not detected
  - `1b` Head-Of-Line Blocking due to Frame Size detected
- **[1] BTRE** - BTR Error. When "1" indicates a programming error in the BTR of SWOL where the programmed value is less than current time. If the BTRL = "11111111", SWOL is not updated and software should reprogram the BTR to a value greater than current time and then set SSWL to reinitiate the switch to SWOL. Else if the value of BTRL < "11111111", SWOL is updated and this field indicates the number of iterations (of + CycleTime) taken by hardware to update the BTR to a value greater than Current Time. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
  - `0b` BTR Error not detected
  - `1b` BTR Error detected
- **[0] SWLC** - Switch to S/W owned list Complete. When "1" indicates the hardware has successfully switched to the SWOL, and the SWOL bit has been updated to that effect. Cleared when the SSWL of EST_Control register transitions from 0 to 1, or on a software write. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
  - `0b` Switch to S/W owned list Complete not detected
  - `1b` Switch to S/W owned list Complete detected

#### MTL_EST_Sch_Error - MTL EST Scheduling Error  <sub>(§76.17.267, PDF p.4409)</sub>
- Offset: `C60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register provides the One Hot encoded Queue Numbers that are having the Scheduling related error (timeout).

- **[2:0] SEQN** - Schedule Error Queue Number. The One Hot Encoded Queue Numbers that have experienced error/timeout described in HLBS field of status register. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.

#### MTL_EST_Frm_Size_Error - MTL EST Frame Size Error  <sub>(§76.17.268, PDF p.4410)</sub>
- Offset: `C64h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_EST_Frm_Size_Err C64h ; or

This register provides the One Hot encoded Queue Numbers that are having the Frame Size related error.

- **[2:0] FEQN** - Frame Size Error Queue Number. The One Hot Encoded Queue Numbers that have experienced error described in HLBF field of status register. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.

#### MTL_EST_Frm_Size_Capture - MTL EST Frame Size Capture  <sub>(§76.17.269, PDF p.4410)</sub>
- Offset: `C68h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_EST_Frm_Size_Ca | C68h ; pture

This register captures the Frame Size and Queue Number of the first occurrence of the Frame Size related error. Up on clearing it captures the data of immediate next occurrence of a similar error.

- **[17:16] HBFQ** - Queue Number of HLBF. Captures the binary value of the of the first Queue (number) experiencing HLBF error (see HLBF field of status register). Value once written is not altered by any subsequent queue errors of similar nature. Once cleared the queue number of the next occurring HLBF error is captured. Width is based on the number of Tx Queues configured; remaining bits are Read-Only. Cleared when MTL_EST_Frm_Size_Error register is all zeros.
- **[14:0] HBFS** - Frame Size of HLBF. Captures the Frame Size of the dropped frame related to queue number indicated in HBFQ field of this register. Contents of this register should be considered invalid, if this field is zero. Cleared when MTL_EST_Frm_Size_Error register is all zeros.

#### MTL_EST_Intr_Enable - MTL EST Interrupt Enable  <sub>(§76.17.270, PDF p.4411)</sub>
- Offset: `C70h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register implements the Interrupt Enable bits for the various events that generate an interrupt. Bit positions have a 1 to 1 correlation with the status bit positions in MTL_ETS_Status register.

- **[4] CGCE** - Interrupt Enable for CGCE. When set, generates interrupt when the Constant Gate Control Error occurs and is indicated in the status. When reset this event does not generate an interrupt
  - `0b` Interrupt for CGCE is disabled
  - `1b` Interrupt for CGCE is enabled
- **[3] IEHS** - Interrupt Enable for HLBS. When set, generates interrupt when the Head-of-Line Blocking due to Scheduling issue and is indicated in the status. When reset this event does not generate an interrupt.
  - `0b` Interrupt for HLBS is disabled
  - `1b` Interrupt for HLBS is enabled
- **[2] IEHF** - Interrupt Enable for HLBF. When set, generates interrupt when the Head-of-Line Blocking due to Frame Size error occurs and is indicated in the status. When reset this event does not generate an interrupt.
  - `0b` Interrupt for HLBF is disabled
  - `1b` Interrupt for HLBF is enabled
- **[1] IEBE** - Interrupt Enable for BTR Error. When set, generates interrupt when the BTR Error occurs and is indicated in the status. When reset this event does not generate an interrupt.
  - `0b` Interrupt for BTR Error is disabled
  - `1b` Interrupt for BTR Error is enabled
- **[0] IECC** - Interrupt Enable for Switch List. When set, generates interrupt when the configuration change is successful and the hardware has switched to the new list. When reset this event does not generate an interrupt.
  - `0b` Interrupt for Switch List is disabled
  - `1b` Interrupt for Switch List is enabled

#### MTL_EST_GCL_Control - MTL EST GCL Control  <sub>(§76.17.271, PDF p.4413)</sub>
- Offset: `C80h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register provides the control information for reading/writing to the Gate Control lists.

- **[23] ESTEIEC** - ECC Inject Error Control for EST Memory. When ESTEIEE or ESTEIAEE bit of this register is set, following are the errors inserted based on the value encoded in this field. This field is valid only if DWC_EQOS_ASP_ECC feature is selected during the configuration, else it is reserved.
  - `0b` Insert 1 bit error
  - `1b` Insert 2 bit errors
- **[22] ESTEIAEE** - EST ECC Inject Address Error Enable. When set along with EEST bit of MTL_EST_Control register, enables the ECC address error injection feature. When reset, disables the ECC address error injection feature.
  - `0b` EST ECC Inject Address Error is disabled
  - `1b` EST ECC Inject Address Error is enabled
- **[21] ESTEIEE** - EST ECC Inject Error Enable. When set along with EEST bit of MTL_EST_Control register, enables the ECC error injection feature. When reset, disables the ECC error injection feature.
  - `0b` EST ECC Inject Error is disabled
  - `1b` EST ECC Inject Error is enabled
- **[15:8] ADDR** - Gate Control List Address: (GCLA when GCRR is "0").. Provides the address (row number) of the Gate Control List at which the R/W operation has to be performed. By default the Gate Control List pointed by SWOL of MTL_EST_Status is selected for R/W, however if the DBGM bit of this register is set, a debug mode access is given to R/W from DBGB. The width of this field is dependent on DWC_EQOS_EST_DEP; unused bits should be treated as read only. Gate Control List Related Registers Address: (GCRA when GCRR is "1"). By default the GCL related register set pointed by SWOL of MTL_EST_Status is selected for R/W, however if the DBGM bit of this register is set, a debug mode access is given to R/W from DBGB. Lower 3 bits are only used in this mode, higher order bits are treated as dont cares. - 000: BTR Low (31:0) - 001: BTR High (63:31) - 010: CTR Low (31:0) - 011: CTR High (39:32) - 100: TER (31:0) - 101: LLR (n:0) (where n is (log{DWC_EQOS_EST_DEP} / log2)) - Others: Reserved
- **[5] DBGB** - Debug Mode Bank Select. When set to "0" indicates R/W in debug mode should be directed to Bank 0 (GCL0 and corresponding Time related registers). When set to "1" indicates R/W in debug mode should be directed to Bank 1 (GCL1 and corresponding Time related registers). This value is used when DBGM is set and overrides by value of SWOL which is normally used.
  - `0b` R/W in debug mode should be directed to Bank 0
  - `1b` R/W in debug mode should be directed to Bank 1
- **[4] DBGM** - Debug Mode. When set to "1" indicates R/W in debug mode where the memory bank (for GCL and Time related registers) is explicitly provided by DBGB value, when set to "0" SWOL bit is used to determine which bank to use.
  - `0b` Debug Mode is disabled
  - `1b` Debug Mode is enabled
- **[2] GCRR** - Gate Control Related Registers. When set to "1" indicates the R/W access is for the GCL related registers (BTR, CTR, TER, LLR) whose address is provided by GCRA. When "0" indicates R/W should be directed to GCL from the address provided by GCLA.
  - `0b` Gate Control Related Registers are disabled
  - `1b` Gate Control Related Registers are enabled
- **[1] R1W0** - Read '1', Write '0':. - 1: Read operation - 0: Write operation.
  - `0b` Write Operation
  - `1b` Read Operation
- **[0] SRWO** - Start Read/Write Op. - 1: Indicates the start/progress of a Read/Write operation. - Reset by hardware: Indicates the R/W operation has completed or an error has occurred (when bit 20 is set) - Reads: Data can be read from MTL_EST_GCL_Data register after this bit is reset - Writes: MTL_EST_GCL_Data should be programmed with write data before setting SRWO. Access restriction applies. Setting 1 sets. Self- cleared. Setting 0 has no effect.
  - `0b` Start Read/Write Op disabled
  - `1b` Start Read/Write Op enabled

#### MTL_EST_GCL_Data - MTL EST GCL Data  <sub>(§76.17.272, PDF p.4415)</sub>
- Offset: `C84h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register holds the read data or write data in case of reads and writes respectively.

- **[31:0] GCD** - Gate Control Data. The data corresponding to the address selected in the GCL_Control register. Used for both Read and Write operations.

#### MTL_FPE_CTRL_STS - MTL FPE Control Status  <sub>(§76.17.273, PDF p.4416)</sub>
- Offset: `C90h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register controls the operation of, and provides status for Frame Preemption (IEEE802.1Qbu/802.3br).

- **[28] HRS** - Hold/Release Status. - 1: Indicates a Set-and-Hold-MAC operation was last executed and the pMAC is in Hold State. - 0: Indicates a Set-and-Release-MAC operation was last executed and the pMAC is in Release State.
  - `0b` Indicates a Set-and-Release-MAC operation was last executed and the pMAC is in Release State
  - `1b` Indicates a Set-and-Hold-MAC operation was last executed and the pMAC is in Hold State
- **[10:8] PEC** - Preemption Classification. When set indicates the corresponding Queue must be classified as preemptable, when '0' Queue is classified as express. When both EST (Qbv) and Preemption are enabled, Queue-0 is always assumed to be preemptable. When EST (Qbv) is enabled Queues categorized as preemptable here are always assumed to be in "Open" state in the Gate Control List.
- **[1:0] AFSZ** - Additional Fragment Size. used to indicate, in units of 64 bytes, the minimum number of bytes over 64 bytes required in non-final fragments of preempted frames. The minimum non-final fragment size is (AFSZ +1) * 64 bytes

#### MTL_FPE_Advance - MTL FPE Advance  <sub>(§76.17.274, PDF p.4417)</sub>
- Offset: `C94h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register holds the Hold and Release Advance time.

- **[31:16] RADV** - Release Advance. The maximum time in nanoseconds that can elapse between issuing a RELEASE to the MAC and the MAC being ready to resume transmission of preemptable frames, in the absence of there being any express frames available for transmission.
- **[15:0] HADV** - Hold Advance. The maximum time in nanoseconds that can elapse between issuing a HOLD to the MAC and the MAC ceasing to transmit any preemptable frame that is in the process of transmission or any preemptable frames that are queued for transmission.

#### MTL_RXP_Control_Status - MTL Rx Parser Control Status  <sub>(§76.17.275, PDF p.4418)</sub>
- Offset: `CA0h` | Width: 32 | Access: RW | Reset: `803F_003Fh`
- Offset table: MTL_RXP_Control_Statu CA0h ; s

The MTL_RXP_Control_Status register establishes the operating mode of Rx Parser and provides some status.

- **[31] RXPI** - RX Parser in Idle state. This status bit is set to 1 when the Rx parser is in Idle State and waiting for a new packet for processing. This bit is used as a handshake with software when parser gets disables. After disabling, when bit is set then software can update the Rx parser instruction table.
  - `0b` RX Parser not in Idle state
  - `1b` RX Parser in Idle state
- **[30] ELIRS** - Enable Last Instruction in RX Status. When this bit is set, RDES2[31:16] indicates the index of the last instruction excecuted in Rx Parse, when set to 0 indicates MAC filter status.
- **[21:16] NPE** - Number of parsable entries in the Instruction table. This control indicates the number of parsable entries in the Instruction Memory. This is used in Rx parser logic to detect programming Error. In case number of parsed entries for a packet is more than this entry then NPEOVIS bit in the MTL_RXP_Interrupt_Control_Status register is set.
- **[5:0] NVE** - Number of valid entry address/index in the Instruction table. This control indicates the number of valid entries address/index in the Instruction Memory (i.e. when NVE field in register=31, the maximum valid entry address is NVE+1 i.e. addresses/indices=0 to 32, or 33 entries). This is used in Rx parser logic to detect any programming Error. In case while parsing Table address (memory address) found to be more than this maximum valid entry address then NVEOVIS bit in the MTL_RXP_Interrupt_Control_Status register is set. Note: The minimum value of this should be 2.

#### MTL_RXP_Interrupt_Control_Status - MTL Rx Parser Interrupt Control Status  <sub>(§76.17.276, PDF p.4420)</sub>
- Offset: `CA4h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RXP_Interrupt_Con CA4h ; trol_Status

The MTL_RXP_Interrupt_Control_Status registers provides enable control for the interrupts and provides interrupt status.

- **[19] PDRFIE** - Packet Drop due to RF Interrupt Enable. When this bit is set, the PDRFIS interrupt is enabled. When this bit is reset, the PDRFIS interrupt is disabled.
  - `0b` Packet Drop due to RF Interrupt is disabled
  - `1b` Packet Drop due to RF Interrupt is enabled
- **[18] FOOVIE** - Frame Offset Overflow Interrupt Enable. When this bit is set, the FOOVIS interrupt is enabled. When this bit is reset, the FOOVIS interrupt is disabled.
  - `0b` Frame Offset Overflow Interrupt is disabled
  - `1b` Frame Offset Overflow Interrupt is enabled
- **[17] NPEOVIEWhen** - Number of Parsable Entries Overflow Interrupt Enable. this bit is set, the NPEOVIS interrupt is enabled. When this bit is reset, the NPEOVIS interrupt is disabled.
  - `0b` Number of Parsable Entries Overflow Interrupt is disabled
  - `1b` Number of Parsable Entries Overflow Interrupt is enabled
- **[16] NVEOVIE** - Number of Valid Entries Overflow Interrupt Enable. When this bit is set, the NVEOVIS interrupt is enabled. When this bit is reset, the NVEOVIS interrupt is disabled.
  - `0b` Number of Valid Entries Overflow Interrupt is disabled
  - `1b` Number of Valid Entries Overflow Interrupt is enabled
- **[3] PDRFIS** - Packet Dropped due to RF Interrupt Status. If the Rx Parser result says to drop the packet by setting RF=1 in the instruction memory, then this bit is set to 1. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Packet Dropped due to RF Interrupt Status not detected
  - `1b` Packet Dropped due to RF Interrupt Status detected
- **[2] FOOVIS** - Frame Offset Overflow Interrupt Status. While parsing if the Instruction table entry's 'Frame Offset' found to be more than EOF offset, then then this bit is set. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Frame Offset Overflow Interrupt Status not detected
  - `1b` Frame Offset Overflow Interrupt Status detected
- **[1] NPEOVIS** - Number of Parsable Entries Overflow Interrupt Status. While parsing a packet if the number of parsed entries found to be more than NPE[] (Number of Parseable Entries in MTL_RXP_Control register),then this bit is set to 1. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Number of Parsable Entries Overflow Interrupt Status not detected
  - `1b` Number of Parsable Entries Overflow Interrupt Status detected
- **[0] NVEOVIS** - Number of Valid Entry Address/Index Overflow Interrupt Status. While parsing if the Instruction address found to be more than NVE (Number of Valid Entry Address/ index in MTL_RXP_Control register), then this bit is set to 1. For example, when NVE field in register=31, the maximum valid entry address/index is NVE+1 i.e. 32 (addresses/indices=0 to 32, or 33 entries), so NVEOVIS is set when currently processed entry indicates next address is 33 or more i.e. 34th or later entries. This bit is cleared when the application writes 1 to this bit. Access restriction applies. Self-set to 1 on internal event. Setting 1 clears. Setting 0 has no effect.
NOTE: This field is not testable by an automated register test.
  - `0b` Number of Valid Entries Overflow Interrupt Status not detected
  - `1b` Number of Valid Entries Overflow Interrupt Status detected

#### MTL_RXP_Drop_Cnt - MTL Rx Parser Drop Count  <sub>(§76.17.277, PDF p.4422)</sub>
- Offset: `CA8h` | Width: 32 | Access: R | Reset: `0000_0000h`

The MTL_RXP_Drop_Cnt register provides the drop count of Rx Parser initiated drops.

- **[31] RXPDCOVF** - Rx Parser Drop Counter Overflow Bit. When set, this bit indicates that the MTL_RXP_Drop_cnt (RXPDC) Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Drop count overflow not occurred
  - `1b` Rx Parser Drop count overflow occurred
- **[30:0] RXPDC** - Rx Parser Drop count. This 31-bit counter is implemented when a Rx Parser Drops a packet due to RF =1. The counter is cleared when the register is read.

#### MTL_RXP_Error_Cnt - MTL Rx Parser Error Count  <sub>(§76.17.278, PDF p.4423)</sub>
- Offset: `CACh` | Width: 32 | Access: R | Reset: `0000_0000h`

The MTL_RXP_Error_Cnt register provides the Rx Parser related error occurrence count.

- **[31] RXPECOVF** - Rx Parser Error Counter Overflow Bit. When set, this bit indicates that the MTL_RXP_Error_cnt (RXPEC) Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Error count overflow not occurred
  - `1b` Rx Parser Error count overflow occurred
- **[30:0] RXPEC** - Rx Parser Error count. This 31-bit counter is implemented whenr a Rx Parser encounters following Error scenarios - Entry address >= NVE[] - Number Parsed Entries >= NPE[] - Entry address > EOF data entry address The counter is cleared when the register is read.

#### MTL_RXP_Indirect_Acc_Control_Status - MTL Rx Parser Indirect Access Control Status  <sub>(§76.17.279, PDF p.4424)</sub>
- Offset: `CB0h` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_RXP_Indirect_Acc_ CB0h ; Control_Status

The MTL_RXP_Indirect_Acc_Control_Status register provides the Indirect Access control and status for Rx Parser memory.

- **[31] STARTBUSY** - FRP Instruction Table Access Busy. - Set to 1 by the software, indicates to start the Read/Write operation from/to the Rx Parser Memory. Software should read this bit as 0 before issuing read or write request to access the Parser Memory Instructions. - Set to 1 by the IP, indicates that the IP is busy until it is cleared by the IP. Software should not issue read or write operation.
NOTE: This field is not testable by an automated register test.
  - `0b` hardware not busy
  - `1b` hardware is busy (Read/Write operation from/to the Rx Parser Memory)
- **[22] RXPEIEC** - ECC Inject Error Control for Rx Parser Memory. When RXPEIEE or RXPEIAEE bit of this register is set, following are the errors inserted based on the value encoded in this field: - 1: Insert 1 bit error. - 0: Insert 2 bit errors.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert 1 bit error
  - `1b` Insert 2 bit errors
- **[21] RXPEIAEE** - ECC Inject Address Error Enable for Rx Parser Memory. - 1: Enables the ECC address error injection feature. - 0: Disables the ECC address error injection feature.
NOTE: This field is not testable by an automated register test.
  - `0b` ECC Inject Address Error for Rx Parser Memory is disabled
  - `1b` ECC Inject Address Error for Rx Parser Memory is enabled
- **[20] RXPEIEE** - ECC Inject Error Enable for Rx Parser Memory. - 1: Enables the ECC error injection feature. - 0: Disables the ECC error injection feature.
NOTE: This field is not testable by an automated register test.
  - `0b` ECC Inject Error for Rx Parser Memory is disabled
  - `1b` ECC Inject Error for Rx Parser Memory is enabled
- **[16] WRRDN** - Read Write Control. - 1: Indicates the write operation to the Rx Parser Memory. - 0: Indicates the read operation to the Rx Parser Memory.
  - `0b` Read operation to the Rx Parser Memory
  - `1b` Write operation to the Rx Parser Memory
- **[7:0] ADDR** - FRP Instruction Table Offset Address. This field indicates the ADDR of the 32-bit entry in Rx parser instruction table. Each entry has 128-bit (4x32-bit words). The X is based on the configurable DWC_EQOS_FRP_ENTRIES. If DWC_EQOS_FRP_ENTRIES is - 256: X = 9 - 128: X = 8 - 64: X = 7

#### MTL_RXP_Indirect_Acc_Data - MTL Rx Parser Indirect Access Data  <sub>(§76.17.280, PDF p.4426)</sub>
- Offset: `CB4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_RXP_Indirect_Acc_ CB4h ; Data

The MTL_RXP_Indirect_Acc_Data registers holds the data associated to Indirect Access to Rx Parser memory.

- **[31:0] DATA** - FRP Instruction Table Write/Read Data. Software should write this register before issuing any write command. The hardware provides the read data from the Rx Parser Memory for read operation when STARTBUSY =0 after read command.

#### MTL_RXP_Bypass_Cnt - MTL Rx Parser Bypass Count  <sub>(§76.17.281, PDF p.4427)</sub>
- Offset: `CB8h` | Width: 32 | Access: R | Reset: `0000_0000h`

The MTL_RXP_Bypass_Cnt register provides the bypass count of Rx Parser.

- **[31] RXPBCOF** - Rx Parser bypass Counter Overflow Bit. When set, this bit indicates that the MTL_RXP_Bypass_cnt (RXPBC) Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Bypass count overflow not occurred
  - `1b` Rx Parser Bypass count overflow occurred
- **[30:0] RXPBC** - Rx Parser Bypass count. This 31-bit counter is implemented when a Rx Parser bypass a packet due to AF=1 and RF =1. The counter is cleared when the register is read.

#### MTL_ECC_Control - MTL ECC Control  <sub>(§76.17.282, PDF p.4427)</sub>
- Offset: `CC0h` | Width: 32 | Access: RW | Reset: `0000_000Fh`

The MTL_ECC_Control register establishes the operating mode of ECC related to MTL memories.

- **[8] MEEAO** - MTL ECC Error Address Status Over-ride. - 1: The EUEAS/ECEAS field of MTL_ECC_Err_Addr_Status register holds the last valid address where the error is detected. - 0: The EUEAS/ECEAS field of MTL_ECC_Err_Addr_Status register holds the first address where the error is detected.
  - `0b` MTL ECC Error Address Status Over-ride is disabled
  - `1b` MTL ECC Error Address Status Over-ride is enabled
- **[3] MRXPEE** - MTL Rx Parser ECC Enable. - 1: Enables the ECC feature for Rx Parser memory - 0: Disables the ECC feature for Rx Parser memory
  - `0b` MTL Rx Parser ECC is disabled
  - `1b` MTL Rx Parser ECC is enabled
- **[2] MESTEE** - MTL EST ECC Enable. - 1: Enables the ECC feature for EST memory - 0: Disables the ECC feature for EST memory
  - `0b` MTL EST ECC is disabled
  - `1b` MTL EST ECC is enabled
- **[1] MRXEE** - MTL Rx FIFO ECC Enable. - 1: Enables the ECC feature for MTL Rx FIFO memory. - 0: Disables the ECC feature for MTL Rx FIFO memory.
  - `0b` MTL Rx FIFO ECC is disabled
  - `1b` MTL Rx FIFO ECC is enabled
- **[0] MTXEE** - MTL Tx FIFO ECC Enable. - 1: Enables the ECC feature for MTL Tx FIFO memory - 0: Disables the ECC feature for MTL Tx FIFO memory
  - `0b` MTL Tx FIFO ECC is disabled
  - `1b` MTL Tx FIFO ECC is enabled

#### MTL_Safety_Interrupt_Status - MTL Safety Interrupt Status  <sub>(§76.17.283, PDF p.4429)</sub>
- Offset: `CC4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_Safety_Interrupt_St CC4h ; atus

The MTL_Safety_Interrupt_Status registers provides Safety interrupt status.

- **[1] MEUIS** - MTL ECC Uncorrectable error Interrupt Status. This bit indicates that an uncorrectable error interrupt event in the MTL ECC safety feature. To get the exact cause of the interrupt the application should read the MTL_ECC_Interrupt_Status register.
  - `0b` MTL ECC Uncorrectable error Interrupt Status not detected
  - `1b` MTL ECC Uncorrectable error Interrupt Status detected
- **[0] MECIS** - MTL ECC Correctable error Interrupt Status. This bit indicates that a correctable error interrupt event in the MTL ECC safety feature. To get the exact cause of the interrupt the application should read the MTL_ECC_Interrupt_Status register.
  - `0b` MTL ECC Correctable error Interrupt Status not detected
  - `1b` MTL ECC Correctable error Interrupt Status detected

#### MTL_ECC_Interrupt_Enable - MTL ECC Interrupt Enable  <sub>(§76.17.284, PDF p.4430)</sub>
- Offset: `CC8h` | Width: 32 | Access: RW | Reset: `0000_1111h`
- Offset table: MTL_ECC_Interrupt_Ena CC8h ; ble

The MTL_ECC_Interrupt_Enable register provides enable bits for the ECC interrupts.

- **[12] RPCEIE** - Rx Parser memory Correctable Error Interrupt Enable. When set, generates an interrupt when an uncorrectable error is detected at the Rx Parser memory interface. It is indicated in RPCES status bit of MTL_ECC_Interrupt_Status register. When reset this event does not generates an interrupt.
  - `0b` Rx Parser memory Correctable Error Interrupt is disabled
  - `1b` Rx Parser memory Correctable Error Interrupt is enabled
- **[8] ECEIE** - EST memory Correctable Error Interrupt Enable. When set, generates an interrupt when a correctable error is detected at the MTL EST memory interface. It is indicated in the ECES bit of MTL_ECC_Interrupt_Status register. When reset this event does not generates an interrupt.
  - `0b` EST memory Correctable Error Interrupt is disabled
  - `1b` EST memory Correctable Error Interrupt is enabled
- **[4] RXCEIE** - Rx memory Correctable Error Interrupt Enable. When set, generates an interrupt when a correctable error is detected at the MTL Rx memory interface. It is indicated in the RXCES bit of MTL_ECC_Interrupt_Status register. When reset this event does not generates an interrupt.
  - `0b` Rx memory Correctable Error Interrupt is disabled
  - `1b` Rx memory Correctable Error Interrupt is enabled
- **[0] TXCEIE** - Tx memory Correctable Error Interrupt Enable. When set, generates an interrupt when a correctable error is detected at the MTL Tx memory interface. It is indicated in the TXCES bit of MTL_ECC_Interrupt_Status register. When reset this event does not generates an interrupt.
  - `0b` Tx memory Correctable Error Interrupt is disabled
  - `1b` Tx memory Correctable Error Interrupt is enabled

#### MTL_ECC_Interrupt_Status - MTL ECC Interrupt Status  <sub>(§76.17.285, PDF p.4432)</sub>
- Offset: `CCCh` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_ECC_Interrupt_Stat CCCh ; us

The MTL_ECC_Interrupt_Status register provides MTL ECC Interrupt Status.

- **[14] RPUES** - Rx Parser memory Uncorrectable Error Status. When set, indicates that an uncorrectable error is detected at Rx Parser memory interface.
NOTE: This field is not testable by an automated register test.
  - `0b` Rx Parser memory Uncorrectable Error Status not detected
  - `1b` Rx Parser memory Uncorrectable Error Status detected
- **[13] RPAMS** - MTL Rx Parser memory Address Mismatch Status. This bit when set indicates that address mismatch is found for address bus of Rx Parser memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Rx Parser memory Address Mismatch Status not detected
  - `1b` MTL Rx Parser memory Address Mismatch Status detected
- **[12] RPCES** - MTL Rx Parser memory Correctable Error Status. This bit when set indicates that correctable error is detected at RX Parser memory interface.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Rx Parser memory Correctable Error Status not detected
  - `1b` MTL Rx Parser memory Correctable Error Status detected
- **[10] EUES** - MTL EST memory Uncorrectable Error Status. When set, indicates that an uncorrectable error is detected at MTL EST memory interface.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL EST memory Uncorrectable Error Status not detected
  - `1b` MTL EST memory Uncorrectable Error Status detected
- **[9] EAMS** - MTL EST memory Address Mismatch Status. This bit when set indicates that address mismatch is found for address bus of MTL EST memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL EST memory Address Mismatch Status not detected
  - `1b` MTL EST memory Address Mismatch Status detected
- **[8] ECES** - MTL EST memory Correctable Error Status. This bit when set indicates that correctable error is detected at the MTL EST memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL EST memory Correctable Error Status not detected
  - `1b` MTL EST memory Correctable Error Status detected
- **[6] RXUES** - MTL Rx memory Uncorrectable Error Status. When set, indicates that an uncorrectable error is detected at the MTL Rx memory interface.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Rx memory Uncorrectable Error Status not detected
  - `1b` MTL Rx memory Uncorrectable Error Status detected
- **[5] RXAMS** - MTL Rx memory Address Mismatch Status. This bit when set indicates that address mismatch is found for address bus of the MTL Rx memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Rx memory Address Mismatch Status not detected
  - `1b` MTL Rx memory Address Mismatch Status detected
- **[4] RXCES** - MTL Rx memory Correctable Error Status. This bit when set indicates that correctable error is detected at the MTL Rx memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Rx memory correctable Error Status not detected
  - `1b` MTL Rx memory correctable Error Status detected
- **[2] TXUES** - MTL Tx memory Uncorrectable Error Status. When set, indicates that an uncorrectable error is detected at the MTL TX memory interface.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Tx memory Uncorrectable Error Status not detected
  - `1b` MTL Tx memory Uncorrectable Error Status detected
- **[1] TXAMS** - MTL Tx memory Address Mismatch Status. This bit when set indicates that address mismatch is found for address bus of the MTL Tx memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Tx memory Address Mismatch Status not detected
  - `1b` MTL Tx memory Address Mismatch Status detected
- **[0] TXCES** - MTL Tx memory Correctable Error Status. This bit when set indicates that a correctable error is detected at the MTL Tx memory.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL Tx memory Correctable Error Status not detected
  - `1b` MTL Tx memory Correctable Error Status detected

#### MTL_ECC_Err_Sts_Rctl - MTL ECC Error Status  <sub>(§76.17.286, PDF p.4435)</sub>
- Offset: `CD0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MTL_ECC_Err_Sts_Rctl register establishes the control for ECC Error status capture.

- **[5] CUESWhen** - Clear Uncorrectable Error Status. this bit is set along with EESRE bit of this register, based on the EMS field of this register, the respective memory's uncorrectable error address and uncorrectable error count values are cleared upon reading. Hardware resets this bit when all the error status values are cleared.
NOTE: This field is not testable by an automated register test.
  - `0b` Clear Uncorrectable Error Status not detected
  - `1b` Clear Uncorrectable Error Status detected
- **[4] CCES** - Clear Correctable Error Status. When this bit is set along with EESRE bit of this register, based on the EMS field of this register, the respective memory's correctable error address and correctable error count values are cleared upon reading. Hardware resets this bit when all the error status values are cleared.
NOTE: This field is not testable by an automated register test.
  - `0b` Clear Correctable Error Status not detected
  - `1b` Clear Correctable Error Status detected
- **[3:1] EMS** - MTL ECC Memory Selection. When EESRE bit of this register is set, this field indicates which memory's error status value to be read. The memory selection encoding is as described.
  - `000b` MTL Tx memory
  - `001b` MTL Rx memory
  - `010b` MTL EST memory
  - `011b` MTL Rx Parser memory
  - `100b` DMA TSO memory
  - `101b` DMA DCACHE memory
- **[0] EESRE** - MTL ECC Error Status Read Enable. When this bit is set, based on the EMS field of this register, the respective memory's error status values are captured as described: - The correctable and uncorrectable error count values are captured into MTL_ECC_Err_Cnt_Status register - The address location's of correctable and uncorrectable errors are captured into MTL_ECC_Err_Addr_Status register. Hardware resets this bit when all the status values are captured into the MTL_ECC_Err_Cnt_Status and MTL_ECC_Err_Addr_Status registers.
NOTE: This field is not testable by an automated register test.
  - `0b` MTL ECC Error Status Read is disabled
  - `1b` MTL ECC Error Status Read is enabled

#### MTL_ECC_Err_Addr_Status - MTL ECC Error Address Status  <sub>(§76.17.287, PDF p.4437)</sub>
- Offset: `CD4h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_ECC_Err_Addr_Sta CD4h ; tus

The MTL_ECC_Err_Addr_Status register provides the memory addresses for the correctable and uncorrectable errors.

- **[31:16] EUEAS** - MTL ECC Uncorrectable Error Address Status. Based on the EMS field of MTL_ECC_Err_Sts_Rctl register, this field holds the respective memory's address locations for which an uncorrectable error or address mismatch is detected. - MEEAO field of MTL_ECC_Control register is 1: This field holds the last valid address of memory for which either an uncorrectable error or an address mismatch is detected. - MEEAO field of MTL_ECC_Control register is 0: This field holds the first address of the memory for which either an uncorrectable error or address mismatch is detected.
- **[15:0] ECEAS** - MTL ECC Correctable Error Address Status. Based on the EMS field of MTL_ECC_Err_Sts_Rctl register, this field holds the respective memory's address locations for which a correctable error is detected. - MEEAO field of MTL_ECC_Control register is 1: This field holds the last valid address of memory for which correctable error or address mismatch is detected. - MEEAO field of MTL_ECC_Control register is 0: This field holds the first address of the memory for which correctable error is detected.

#### MTL_ECC_Err_Cntr_Status - MTL ECC Error Control Status  <sub>(§76.17.288, PDF p.4438)</sub>
- Offset: `CD8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: MTL_ECC_Err_Cntr_Stat CD8h ; us

The MTL_ECC_Err_Cntr_Status register provides ECC Error count for Correctable and uncorrectable errors.

- **[19:16] EUECS** - MTL ECC Uncorrectable Error Counter Status. Based on the EMS field of MTL_ECC_Err_Cntr_Rctl register, this field holds the respective memory's uncorrectable error count value.
- **[7:0] ECECS** - MTL ECC Correctable Error Counter Status. Based on the EMS field of MTL_ECC_Err_Cntr_Rctl register, this field holds the respective memory's correctable error count value.

#### MTL_DPP_Control - MTL DPP Control  <sub>(§76.17.289, PDF p.4439)</sub>
- Offset: `CE0h` | Width: 32 | Access: RW | Reset: `0000_0003h`

The MTL_DPP_Control establishes the operating mode of Data Parity protection and error injection.

- **[15] IPEMRWC** - Insert Parity Error in MTL RWC Data Parity Checker. When set to 1, parity/data bit of first valid input parity/data of the MTL RWC data parity checker (or at PC12 as shown in received data path parity protection diagram) is flipped. Based on the EIM/BLEI field of MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit once respective parity bit is flipped.
  - `0b` Insert Parity error in MTL RWC data parity checker is disabled
  - `1b` Insert Parity error in MTL RWC data parity
- **[14] IPEMTFCofonce** - Insert Parity error in MAC TFC data parity checker. When set to 1, parity/data bit of first valid input parity/data of the MAC TFC data parity checker (or at PC11 as shown in Transmit Data path parity protection diagram) is flipped. Based on the EIM/BLEI field
MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity error in MAC TFC data parity checker is disabled
  - `1b` Insert Parity error in MAC TFC data parity checker is enabled
- **[13] IPEMTBU** - Insert Parity error in MTL RWC data parity checker. When set to 1, parity/data bit of first valid input parity/data of the MTL RWC data parity checker (or at PC12 as shown in Recieve data path parity protection diagram) is flipped. Based on the EIM/BLEI field of MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit once respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity error in MAC TBU data parity checker is disabled
  - `1b` Insert Parity error in MAC TBU data parity checker is enabled
- **[9] IPERID** - Insert Parity Error in RX Interface Data parity checker. When set to 1, parity/data bit of first valid input parity/data of the RX Interface Data parity checker is (or at PC6 as shown in Receive data path parity protection diagram) flipped. Based on the EIM/BLEI field of MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Following are the input data bus on which parity bits are generated based on configuration selected In AHB Config, hwdata_o In AXI config, wdata_m_o In DMA Config, mdc_wdata_o In MTL Config, ari_data_o Hardware clears this bit once respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity Error in Rx Interface Data parity checker is disabled
  - `1b` Insert Parity Error in Rx Interface Data parity checker is enabled
- **[8] IPEMTSWhenatofonce** - Insert Parity Error in MTL Tx Status FIFO parity checker. set to 1, parity/data bit of first valid input parity/data of the MTL Tx Status FIFO parity checker (or PC5 as shown in Transmit data path parity protection diagram) is flipped. Based on the EIM/BLEI field MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity Error in MTL TX Status FIFO parity checker is disabled
  - `1b` Insert Parity Error in MTL TX Status FIFO parity checker is enabled
- **[7] IPEMTF** - Insert Parity Error in MTL Tx FIFO write data parity checker. When set to 1, parity/data bit of first valid input parity/data of the MTL Tx FIFO write data parity checker (or at PC4 as shown in Transmit data path parity protection diagram) is flipped. Based on the EIM/BLEI field of MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit once respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity Error in MTL Tx FIFO write data parity checker is disabled
  - `1b` Insert Parity Error in MTL Tx FIFO write data parity checker is enabled
- **[6] IPETRD** - Insert Parity Error in DMA Tx/Rx Descriptor parity checker. When set to 1, parity/data bit of first valid input parity/data of the DMA Tx/Rx Descriptor parity checker (or at PC3 as shown in Transmit data path parity protection diagram) is flipped. Based on the EIM/BLEI field of MTL_DPP_ECC_EIC register, software can corrupt any one bit of parity/data. Hardware clears this bit once respective parity bit is flipped.
NOTE: This field is not testable by an automated register test.
  - `0b` Insert Parity Error in DMA Tx/Rx Descriptor parity checker is disabled
  - `1b` Insert Parity Error in DMA Tx/Rx Descriptor parity checker is enabled
- **[1] OPE** - Odd Parity Enable. When set to 1, enables odd parity protection on all the external interfaces and when set to 0, enables even parity protection on all the external interfaces.
  - `0b` Odd Parity is disabled
  - `1b` Odd Parity is enabled
- **[0] EDPP** - Enable Data path Parity Protection. When set to 1, enables the parity protection for EQOS datapath by generating and checking the parity on EQOS datapath. When set to 0, disables the parity protection for EQOS datapath.
  - `0b` Data path Parity Protection is disabled
  - `1b` Data path Parity Protection is enabled

#### MTL_DPP_ECC_EIC - MTL DPP ECC Error Injection Channel  <sub>(§76.17.290, PDF p.4442)</sub>
- Offset: `CE4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The MTL_DPP_ECC_EIC establishes the operating mode of ECC/DPP error injection.

- **[16] EIM** - Error Injection Mode. When it set to 0, indicate error injection on data; When it set to 1, indicate error injection on ECC/Parity bits(need to check the address error injection mode is disabled).
- **[7:0] BLEI** - Bit Location of error injection. This field indicates the bit location of DPP/ECC error injection, determination of error in Parity/ECC bits or Data (being protected) depends on the Error Injection Mode(EIM field). Depending on the interface being used for error injection not all bits of this field are valid. Example, for error injection on a 64 bit data interface this field should be programmed to a value between 63 and 0. In case of 2-bit error injection bit 0 is always included in error injection and this field should represent the second bit selection for error injection.If the second bit is programed at bit 0 when 2-bit error injection is enabled, DUT only insert 1-bit error at bit 0.

#### MTL_TxQ0_ETS_Status - MTL Tx Queue 0 ETS Staus  <sub>(§76.17.294, PDF p.4448)</sub>
- Offset: `D14h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 0 ETS Status register provides the average traffic transmitted in Queue 0.

- **[23:0] ABS** - Average Bits per Slot. This field contains the average transmitted bits per slot. When the DCB operation is enabled for Queue 0, this field is computed over every 10 million bit times slot (4 ms in 2500 Mbps; 10 ms in 1000 Mbps; 100 ms in 100 Mbps). The maximum value is 0x989680.

#### MTL_TxQ1_ETS_Control - MTL Tx Queue 1 ETS Control  <sub>(§76.17.304, PDF p.4464)</sub>
- Offset: `D50h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Queue ETS Control register controls the enhanced transmission selection operation.

- **[6:4] SLC** - Slot Count. If the credit-based shaper algorithm is enabled, the software can program the number of slots (of duration programmed in DMA_CH(#i)_Slot_Interval register) over which the average transmitted bits per slot, provided in the MTL_TxQ(#i)_ETS_Status register, need to be computed for Queue. The encoding is as follows:
  - `000b` 1 slot
  - `001b` 2 slots
  - `010b` 4 slots
  - `011b` 8 slots
  - `100b` 16 slots
  - `101b` Reserved
- **[3] CC** - Credit Control. When this bit is set, the accumulated credit parameter in the credit-based shaper algorithm logic is not reset to zero when there is positive credit and no packet to transmit in Channel 1. The credit accumulates even when there is no packet waiting in Channel 1 and another channel is transmitting. When this bit is reset, the accumulated credit parameter in the credit-based shaper algorithm logic is set to zero when there is positive credit and no packet to transmit in Channel 1. When there is no packet waiting in Channel 1 and other channel is transmitting, no credit is accumulated.
  - `0b` Credit Control is disabled
  - `1b` Credit Control is enabled
- **[2] AVALG** - AV Algorithm. When Queue 1 is programmed for AV, this field configures the scheduling algorithm for this queue: This bit when set, indicates credit based shaper algorithm (CBS) is selected for Queue 1 traffic. When reset, strict priority is selected.
  - `0b` CBS Algorithm is disabled
  - `1b` CBS Algorithm is enabled

#### MTL_TxQ1_ETS_Status - MTL Tx Queue 1 ETS_Status  <sub>(§76.17.305, PDF p.4465)</sub>
- Offset: `D54h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 1 ETS Status register provides the average traffic transmitted in Queue 1.

- **[23:0] ABS** - Average Bits per Slot. This field contains the average transmitted bits per slot. If AV operation is enabled, this field is computed over number of slots, programmed in the SLC field of MTL_TxQ(#i)_ETS_CONTROL register. The maximum value of this field is 0x6_4000 in 100 Mbps, 0x3E_8000 in 1000 Mbps and 9C_4000 in 2500 Mbps mode respectively. When the DCB operation is enabled for Queue, this field is computed over every 10 million bit times slot (4 ms in 2500 Mbps; 10 ms in 1000 Mbps; 100 ms in 100 Mbps). The maximum value is 0x989680.

#### MTL_TxQ1_SendSlopeCredit - MTL Tx Queue 1 Sendslope Credit  <sub>(§76.17.307, PDF p.4468)</sub>
- Offset: `D5Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ1_SendSlopeC D5Ch ; redit

The sendSlopeCredit register contains the sendSlope credit value required for the credit-based shaper algorithm for the Queue.

- **[13:0] SSC** - sendSlopeCredit Value. When AV operation is enabled, this field contains the sendSlopeCredit value required for credit-based shaper algorithm for Queue 1. This is the rate of change of credit in bits per cycle (40 ns, 8 ns and 3.2 ns for 100 Mbps, 1000 Mbps and 2500 Mbps respectively) when the credit is decreasing. The software should program this field with computed credit in bits per cycle scaled by 1,024. The maximum value is portTransmitRate, that is, 0x2000 in 1000/2500 Mbps mode and 0x1000 in 100 Mbps mode. This field should be programmed with absolute sendSlopeCredit value. The credit-based shaper logic subtracts it from the accumulated credit when Channel 1 is selected for transmission.

#### MTL_TxQ1_HiCredit - MTL Tx Queue 1 Hi Credit  <sub>(§76.17.308, PDF p.4468)</sub>
- Offset: `D60h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The hiCredit register contains the hiCredit value required for the credit-based shaper algorithm for the Queue.

- **[28:0] HC** - hiCredit Value. When the AV feature is enabled, this field contains the hiCredit value required for the credit-based shaper algorithm. This is the maximum value that can be accumulated in the credit parameter. This is specified in bits scaled by 1,024. The maximum value is maxInterferenceSize, that is, best-effort maximum packet size (16,384 bytes or 131,072 bits). The value to be specified is 131,072 * 1,024 = 134,217,728 or 0x0800_0000.

#### MTL_TxQ1_LoCredit - MTL Tx Queue 1 Lo Credit  <sub>(§76.17.309, PDF p.4469)</sub>
- Offset: `D64h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The loCredit register contains the loCredit value required for the credit-based shaper algorithm for the Queue.

- **[28:0] LC** - loCredit Value. When AV operation is enabled, this field contains the loCredit value required for the credit-based shaper algorithm. This is the minimum value that can be accumulated in the credit parameter. This is specified in bits scaled by 1,024. The maximum value to be programmed is corresponds to twice the maxFrameSize transmitted from this queue. If the maxFrameSize is 8192 bytes, then (8192*2) * 8 * 1024 = 134,217,728 or 0x0800_0000. Because it is a negative value, the programmed value is 2's complement of the value, that is, 0x1800_0000.

#### MTL_TxQ2_ETS_Control - MTL Tx Queue 2 ETS Control  <sub>(§76.17.318, PDF p.4484)</sub>
- Offset: `D90h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The Queue ETS Control register controls the enhanced transmission selection operation.

- **[6:4] SLC** - Slot Count. If the credit-based shaper algorithm is enabled, the software can program the number of slots (of duration programmed in DMA_CH(#i)_Slot_Interval register) over which the average transmitted bits per slot, provided in the MTL_TxQ(#i)_ETS_Status register, need to be computed for Queue. The encoding is as follows:
  - `000b` 1 slot
  - `001b` 2 slots
  - `010b` 4 slots
  - `011b` 8 slots
  - `100b` 16 slots
  - `101b` Reserved
- **[3] CC** - Credit Control. When this bit is set, the accumulated credit parameter in the credit-based shaper algorithm logic is not reset to zero when there is positive credit and no packet to transmit in Channel 1. The credit accumulates even when there is no packet waiting in Channel 1 and another channel is transmitting. When this bit is reset, the accumulated credit parameter in the credit-based shaper algorithm logic is set to zero when there is positive credit and no packet to transmit in Channel 1. When there is no packet waiting in Channel 1 and other channel is transmitting, no credit is accumulated.
  - `0b` Credit Control is disabled
  - `1b` Credit Control is enabled
- **[2] AVALG** - AV Algorithm. When Queue 1 is programmed for AV, this field configures the scheduling algorithm for this queue: This bit when set, indicates credit based shaper algorithm (CBS) is selected for Queue 1 traffic. When reset, strict priority is selected.
  - `0b` CBS Algorithm is disabled
  - `1b` CBS Algorithm is enabled

#### MTL_TxQ2_ETS_Status - MTL Tx Queue 2 ETS Status  <sub>(§76.17.319, PDF p.4486)</sub>
- Offset: `D94h` | Width: 32 | Access: R | Reset: `0000_0000h`

The Queue 2 ETS Status register provides the average traffic transmitted in Queue 2.

- **[23:0] ABS** - Average Bits per Slot. This field contains the average transmitted bits per slot. If AV operation is enabled, this field is computed over number of slots, programmed in the SLC field of MTL_TxQ(#i)_ETS_CONTROL register. The maximum value of this field is 0x6_4000 in 100 Mbps, 0x3E_8000 in 1000 Mbps and 9C_4000 in 2500 Mbps mode respectively. When the DCB operation is enabled for Queue, this field is computed over every 10 million bit times slot (4 ms in 2500 Mbps; 10 ms in 1000 Mbps; 100 ms in 100 Mbps). The maximum value is 0x989680.

#### MTL_TxQ2_SendSlopeCredit - MTL Tx Queue 2 SendSlope Credit  <sub>(§76.17.321, PDF p.4488)</sub>
- Offset: `D9Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`
- Offset table: MTL_TxQ2_SendSlopeC D9Ch ; redit

The sendSlopeCredit register contains the sendSlope credit value required for the credit-based shaper algorithm for the Queue.

- **[13:0] SSC** - sendSlopeCredit Value. When AV operation is enabled, this field contains the sendSlopeCredit value required for credit-based shaper algorithm for Queue 1. This is the rate of change of credit in bits per cycle (40 ns, 8 ns and 3.2 ns for 100 Mbps, 1000 Mbps and 2500 Mbps respectively) when the credit is decreasing. The software should program this field with computed credit in bits per cycle scaled by 1,024. The maximum value is portTransmitRate, that is, 0x2000 in 1000/2500 Mbps mode and 0x1000 in 100 Mbps mode. This field should be programmed with absolute sendSlopeCredit value. The credit-based shaper logic subtracts it from the accumulated credit when Channel 1 is selected for transmission.

#### MTL_TxQ2_HiCredit - MTL Tx Queue 2 Hi Credit  <sub>(§76.17.322, PDF p.4489)</sub>
- Offset: `DA0h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The hiCredit register contains the hiCredit value required for the credit-based shaper algorithm for the Queue.

- **[28:0] HC** - hiCredit Value. When the AV feature is enabled, this field contains the hiCredit value required for the credit-based shaper algorithm. This is the maximum value that can be accumulated in the credit parameter. This is specified in bits scaled by 1,024. The maximum value is maxInterferenceSize, that is, best-effort maximum packet size (16,384 bytes or 131,072 bits). The value to be specified is 131,072 * 1,024 = 134,217,728 or 0x0800_0000.

#### MTL_TxQ2_LoCredit - MTL Tx Queue 2 Lo Credit  <sub>(§76.17.323, PDF p.4490)</sub>
- Offset: `DA4h` | Width: 32 | Access: RW | Reset: `0000_0000h`

The loCredit register contains the loCredit value required for the credit-based shaper algorithm for the Queue.

- **[28:0] LC** - loCredit Value. When AV operation is enabled, this field contains the loCredit value required for the credit-based shaper algorithm. This is the minimum value that can be accumulated in the credit parameter. This is specified in bits scaled by 1,024. The maximum value to be programmed is corresponds to twice the maxFrameSize transmitted from this queue. If the maxFrameSize is 8192 bytes, then (8192*2) * 8 * 1024 = 134,217,728
or 0x0800_0000. Because it is a negative value, the programmed value is 2's complement of the value, that is, 0x1800_0000.

#### DMA_TBS_CTRL0 - DMA TBS Control 0  <sub>(§76.17.333, PDF p.4510)</sub>
- Offset: `1050h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to control the TBS attributes.

- **[31:8] FTOS** - Fetch Time Offset. The value in units of 256 nanoseconds, that has to be deducted from the Launch time to compute the Fetch Time. Max value: 999,999,999 ns, additionally should be smaller than CTR-1 value when ESTM mode is set since this value is a modulo CTR value.
- **[6:4] FGOS** - Fetch GSN Offset. The number GSN slots that must be deducted from the Launch GSN to compute the Fetch GSN. Value valid only when FTOV is set.
- **[0] FTOV** - Fetch Time Offset Valid. When set indicates the FTOS field is valid. When not set, indicates the Fetch Offset is not valid and the DMA engine can fetch the frames from host memory without any time restrictions.
  - `0b` Fetch Time Offset is invalid
  - `1b` Fetch Time Offset is valid

#### DMA_TBS_CTRL1 - DMA TBS Control 1  <sub>(§76.17.334, PDF p.4511)</sub>
- Offset: `1054h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to control the TBS attributes.

- **[31:8] FTOS** - Fetch Time Offset. The value in units of 256 nanoseconds, that has to be deducted from the Launch time to compute the Fetch Time. Max value: 999,999,999 ns, additionally should be smaller than CTR-1 value when ESTM mode is set since this value is a modulo CTR value.
- **[6:4] FGOS** - Fetch GSN Offset. The number GSN slots that must be deducted from the Launch GSN to compute the Fetch GSN. Value valid only when FTOV is set.
- **[0] FTOV** - Fetch Time Offset Valid. When set indicates the FTOS field is valid. When not set, indicates the Fetch Offset is not valid and the DMA engine can fetch the frames from host memory without any time restrictions.
  - `0b` Fetch Time Offset is invalid
  - `1b` Fetch Time Offset is valid

#### DMA_TBS_CTRL2 - DMA TBS Control 2  <sub>(§76.17.335, PDF p.4513)</sub>
- Offset: `1058h` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to control the TBS attributes.

- **[31:8] FTOS** - Fetch Time Offset. The value in units of 256 nanoseconds, that has to be deducted from the Launch time to compute the Fetch Time. Max value: 999,999,999 ns, additionally should be smaller than CTR-1 value when ESTM mode is set since this value is a modulo CTR value.
- **[6:4] FGOS** - Fetch GSN Offset. The number GSN slots that must be deducted from the Launch GSN to compute the Fetch GSN. Value valid only when FTOV is set.
- **[0] FTOV** - Fetch Time Offset Valid. When set indicates the FTOS field is valid. When not set, indicates the Fetch Offset is not valid and the DMA engine can fetch the frames from host memory without any time restrictions.
  - `0b` Fetch Time Offset is invalid
  - `1b` Fetch Time Offset is valid

#### DMA_TBS_CTRL3 - DMA TBS Control 3  <sub>(§76.17.336, PDF p.4514)</sub>
- Offset: `105Ch` | Width: 32 | Access: RW | Reset: `0000_0000h`

This register is used to control the TBS attributes.

- **[31:8] FTOS** - Fetch Time Offset. The value in units of 256 nanoseconds, that has to be deducted from the Launch time to compute the Fetch Time. Max value: 999,999,999 ns, additionally should be smaller than CTR-1 value when ESTM mode is set since this value is a modulo CTR value.
- **[6:4] FGOS** - Fetch GSN Offset. The number GSN slots that must be deducted from the Launch GSN to compute the Fetch GSN. Value valid only when FTOV is set.
- **[0] FTOV** - Fetch Time Offset Valid. When set indicates the FTOS field is valid. When not set, indicates the Fetch Offset is not valid and the DMA engine can fetch the frames from host memory without any time restrictions.
  - `0b` Fetch Time Offset is invalid
  - `1b` Fetch Time Offset is valid

#### DMA_Safety_Interrupt_Status - DMA Safety Interrupt Status  <sub>(§76.17.337, PDF p.4515)</sub>
- Offset: `1080h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_Safety_Interrupt_St 1080h ; atus

This register indicates summary (whether error occured in DMA/MTL/MAC and correctable/uncorrectable) of the Automotive Safety related error interrupts.

- **[31] MCSIS** - MAC Safety Uncorrectable Interrupt Status. Indicates a uncorrectable Safety related Interrupt is set in the MAC module. MAC_DPP_FSM_Interrupt_Status register should be read when this bit is set, to get the cause of the Safety Interrupt in MAC.
  - `0b` MAC Safety Uncorrectable Interrupt Status not detected
  - `1b` MAC Safety Uncorrectable Interrupt Status detected
- **[29] MSUIS** - MTL Safety Uncorrectable error Interrupt Status. This bit indicates an uncorrectable error interrupt event in MTL. To get exact cause of the interrupt the software should read the MTL_Safety_Interrupt_Status register.
  - `0b` MTL Safety Uncorrectable error Interrupt Status not detected
  - `1b` MTL Safety Uncorrectable error Interrupt Status detected
- **[28] MSCIS** - MTL Safety Correctable error Interrupt Status. This bit indicates a correctable error interrupt event in MTL. To get exact cause of the interrupt the software should read the MTL_Safety_Interrupt_Status register.
  - `0b` MTL Safety Correctable error Interrupt Status not detected
  - `1b` MTL Safety Correctable error Interrupt Status detected

#### DMA_CH0_RXP_Accept_Cnt - DMA Channel 0 Rx Parser Accept Count  <sub>(§76.17.356, PDF p.4543)</sub>
- Offset: `1168h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH0_RXP_Accept | 1168h ; _Cnt

The DMA_CH(#i)_RXP_Accept_Cnt registers provides the count of the number of frames accepted by Rx Parser.

- **[31] RXPACOF** - Rx Parser Accept Counter Overflow Bit. When set, this bit indicates that the RXPAC Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Accept Counter overflow not occurred
  - `1b` Rx Parser Accept Counter overflow occurred
- **[30:0] RXPAC** - Rx Parser Accept Counter. This 31-bit counter is implemented when a Rx Parser Accept a packet due to AF =1. The counter is cleared when the register is read.

#### DMA_CH1_RXP_Accept_Cnt - DMA Channel 1 Rx Parser Accept Count  <sub>(§76.17.376, PDF p.4572)</sub>
- Offset: `11E8h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH1_RXP_Accept | 11E8h ; _Cnt

The DMA_CH(#i)_RXP_Accept_Cnt registers provides the count of the number of frames accepted by Rx Parser.

- **[31] RXPACOF** - Rx Parser Accept Counter Overflow Bit. When set, this bit indicates that the RXPAC Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Accept Counter overflow not occurred
  - `1b` Rx Parser Accept Counter overflow occurred
- **[30:0] RXPAC** - Rx Parser Accept Counter. This 31-bit counter is implemented when a Rx Parser Accept a packet due to AF =1. The counter is cleared when the register is read.

#### DMA_CH2_RXP_Accept_Cnt - DMA Channel 2 Rx Parser Accept Count  <sub>(§76.17.396, PDF p.4601)</sub>
- Offset: `1268h` | Width: 32 | Access: R | Reset: `0000_0000h`
- Offset table: DMA_CH2_RXP_Accept | 1268h ; _Cnt

The DMA_CH(#i)_RXP_Accept_Cnt registers provides the count of the number of frames accepted by Rx Parser.

- **[31] RXPACOF** - Rx Parser Accept Counter Overflow Bit. When set, this bit indicates that the RXPAC Counter field crossed the maximum limit. Access restriction applies. Clears on read. Self-set to 1 on internal event.
  - `0b` Rx Parser Accept Counter overflow not occurred
  - `1b` Rx Parser Accept Counter overflow occurred
- **[30:0] RXPAC** - Rx Parser Accept Counter. This 31-bit counter is implemented when a Rx Parser Accept a packet due to AF =1. The counter is cleared when the register is read.

## 76.18 Glossary  <sub>(PDF p.4603)</sub>

```text
AFM   Address filtering module

ARI   Application receive interface

ATI   Application transmit interface

AVB   Audio video bridging

AXI   Advanced extensible interface

BTR   Base time register

CPT   Current presentation time

CRC   Cyclic redundancy check

DA   Destination address

DCB   Data center bridging

DUT   Device under test

EOP   End of packet

FCS   A 32-bit cyclic redundancy check used to detect an in-transit corruption of data. Also marks the end of an Ethernet
        frame.

FIFO   First in first out

GCL   Gate control list

GMII   Gigabit media independent interface

MAC   Media access controller

MCI   MAC control interface

MDC   Management data clock

MDIO   Management data input/output

MII   Media independent interface

MRI   MAC receive interface

MTI   MAC transmit interface

MTL   MAC transmit layer

PBL   Programmable burst length

PHY   The physical interface transceiver that implements the OSI physical layer for an ethernet network. The IEEE 802.3
        standard defines it.
```

RGMII Reduced gigabit media independent interface

```text
RMII   Reduced media independent interface
```

RMON Remote network monitoring

```text
SA   Source address

SFD   Start frame delimiter
```

SGMII Serial gigabit media independent interface

```text
SMA   Station management agent

TCP   Transmission control protocol

UDP   User datagram protocol

VLAN   Virtual local area network
```
