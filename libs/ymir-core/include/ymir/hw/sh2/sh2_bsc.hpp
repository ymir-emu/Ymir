#pragma once

namespace ymir::sh2 {

// addr r/w  access   init      code    name
// 1E0  R/W  16,32    03F0      BCR1    Bus Control Register 1
//
//   bits   r/w  code     description
//     15   R    MASTER   Bus Arbitration (0=master, 1=slave)
//  14-13   R    -        Reserved - must be zero
//     12   R/W  ENDIAN   Endian Specification for Area 2 (0=big, 1=little)
//     11   R/W  BSTROM   Area 0 Burst ROM Enable
//     10   R/W  PSHR     Partial Space Share Specification
//    9-8   R/W  AHLW1-0  Long Wait Specification for Areas 2 and 3
//    7-6   R/W  A1LW1-0  Long Wait Specification for Area 1
//    5-4   R/W  A0LW1-0  Long Wait Specification for Area 0
//                          00 (0) = 3 waits
//                          01 (1) = 4 waits
//                          10 (2) = 5 waits
//                          11 (3) = 6 waits
//      3   R    -        Reserved - must be zero
//    2-0   R/W  DRAM2-0  Enable for DRAM and Other Memory
//                          000 (0) = Areas 2 and 3 are ordinary spaces
//                          001 (1) = Area 2 is ordinary space; area 3 is SDRAM space
//                          010 (2) = Area 2 is ordinary space; area 3 is DRAM space
//                          011 (3) = Area 2 is ordinary space; area 3 is pseudo-SRAM space
//                          100 (4) = Area 2 is SDRAM space; area 3 is ordinary space
//                          101 (5) = Areas 2 and 3 are SDRAM spaces
//                          110 (6) = Reserved
//                          111 (7) = Reserved
union RegBCR1 {
    uint16 u16;
    struct {
        uint16 DRAMn : 3;
        uint16 _rsvd3 : 1;
        uint16 A0LWn : 2;
        uint16 A1LWn : 2;
        uint16 AHLWn : 2;
        uint16 PSHR : 1;
        uint16 BSTROM : 1;
        uint16 ENDIAN : 1;
        uint16 _rsvd13 : 1;
        uint16 _rsvd14 : 1;
        uint16 MASTER : 1;
    };
    uint16 u15 : 15;
};

// 1E4  R/W  16,32    00FC      BCR2    Bus Control Register 2
//
//   bits   r/w  code     description
//   15-8   R    -        Reserved - must be zero
//    7-6   R/W  A3SZ1-0  Bus Size Specification for Area 3
//    5-4   R/W  A3SZ1-0  Bus Size Specification for Area 2
//    3-2   R/W  A3SZ1-0  Bus Size Specification for Area 1
//                          00 (0) = Reserved
//                          01 (1) = Byte (8-bit) size
//                          10 (2) = Word (16-bit) size
//                          11 (3) = Longword (32-bit) size
//    1-0   R    -        Reserved - must be zero
union RegBCR2 {
    uint16 u16;
    struct {
        uint16 _rsvd0 : 1;
        uint16 _rsvd1 : 1;
        uint16 A1SZn : 2;
        uint16 A2SZn : 2;
        uint16 A3SZn : 2;
    };
};

// 1E8  R/W  16,32    AAFF      WCR     Wait Control Register
//
//   bits   r/w  code     description
//  15-14   R/W  IW31-30  Idles between Cycles for Area 3
//  13-12   R/W  IW21-20  Idles between Cycles for Area 2
//  11-10   R/W  IW11-10  Idles between Cycles for Area 1
//    9-8   R/W  IW01-00  Idles between Cycles for Area 0
//                          00 (0) = No idle cycle
//                          01 (1) = One idle cycle inserted
//                          10 (2) = Two idle cycles inserted
//                          11 (3) = Reserved
//    7-6   R/W  W31-30   Wait Control for Area 3
//    5-4   R/W  W21-20   Wait Control for Area 2
//    3-2   R/W  W11-10   Wait Control for Area 1
//    1-0   R/W  W01-00   Wait Control for Area 0
//                          For ordinary spaces:
//                            00 (0) = External wait input disabled without wait
//                            01 (1) = External wait input enabled with one wait
//                            10 (2) = External wait input enabled with two waits
//                            11 (3) = Complies with the long wait specification of bus control register 1 (BCR1)
//                                     External wait input is enabled
//                          For DRAM spaces, specifies CAS assert cycles:
//                            00 (0) = 1 cycle
//                            01 (1) = 2 cycles with external wait input
//                            10 (2) = 3 cycles with external wait input
//                            11 (3) = Reserved
//                          For SDRAM spaces, specifies CAS latency and disables external wait input:
//                            00 (0) = 1 cycle
//                            01 (1) = 2 cycles
//                            10 (2) = 3 cycles
//                            11 (3) = 4 cycles
//                          For pseudo-SRAM spaces, cycles between !BS assertion and the end of the access cycle:
//                            00 (0) = 2 cycles
//                            01 (1) = 3 cycles with external wait input
//                            10 (2) = 4 cycles with external wait input
//                            11 (3) = Reserved
union RegWCR {
    uint16 u16;
    struct {
        uint16 W0n : 2;
        uint16 W1n : 2;
        uint16 W2n : 2;
        uint16 W3n : 2;
        uint16 IW0n : 2;
        uint16 IW1n : 2;
        uint16 IW2n : 2;
        uint16 IW3n : 2;
    };
};

// 1EC  R/W  16,32    0000      MCR     Individual Memory Control Register
//
//   bits   r/w  code     description
//     15   R/W  TRP      RAS Precharge Time    (0=1 cycle, 1=2 cycles)
//     14   R/W  RCD      RAS-CAS Delay         (0=1 cycle, 1=2 cycles)
//     13   R/W  TRWL     Write-Precharge Delay (0=1 cycle, 1=2 cycles)
//  12-11   R/W  TRAS1-0  CAS-Before-RAS Refresh RAS Assert Time
//                            00 (0) = 2 cycles
//                            01 (1) = 3 cycles
//                            10 (2) = 4 cycles
//                            11 (3) = Reserved
//     10   R/W  BE       Burst Enable
//      9   R/W  RASD     RAS Down Mode
//                          For DRAM:
//                            0 = RAS is negated after access ends
//                            1 = RAS down mode is entered after access ends
//                          For SDRAM:
//                            0 = Read/write performed using auto-precharge mode
//                            1 = Access ends in the bank active state (CS3 only; CS2 always auto-precharges)
//      8   R    -        Reserved - must be zero
//  7,5,4   R/W  AMX2-0   Address Multiplex
//                          For DRAM:
//                            000 (0) = 8-bit column address DRAM
//                            001 (1) = 9-bit column address DRAM
//                            010 (2) = 10-bit column address DRAM
//                            011 (3) = 11-bit column address DRAM
//                            100 (4) = Reserved
//                            101 (5) = Reserved
//                            110 (6) = Reserved
//                            111 (7) = Reserved
//                          For SDRAM:
//                            000 (0) = 16-Mbit DRAM (1M x 16 bits)
//                            001 (1) = 16-Mbit DRAM (2M x 8 bits) [requires SZ=1]
//                            010 (2) = 16-Mbit DRAM (4M x 4 bits) [requires SZ=1]
//                            011 (3) = 4-Mbit DRAM (256k x 16 bits)
//                            100 (4) = Reserved
//                            101 (5) = Reserved
//                            110 (6) = Reserved
//                            111 (7) = 2-Mbit DRAM (128k x 16 bits)
//      6   R/W  SZ       Memory Data Size (0=16-bit, 1=32-bit) [DRAM, SDRAM, pseudo-SRAM areas]
//      3   R/W  RFSH     Refresh Control (0=disable, 1=enable) [always disabled in slave mode]
//      2   R/W  RMODE    Refresh Mode (0=normal refresh, 1=self-refresh)
//    1-0   R    -        Reserved - must be zero
union RegMCR {
    uint16 u16;
    struct {
        uint16 _rsvd0 : 1;
        uint16 _rsvd1 : 1;
        uint16 RMD : 1;
        uint16 RFSH : 1;
        uint16 AMX0 : 1;
        uint16 AMX1 : 1;
        uint16 SZ : 1;
        uint16 AMX2 : 1;
        uint16 _rsvd8 : 1;
        uint16 RASD : 1;
        uint16 BE : 1;
        uint16 TRASn : 2;
        uint16 TRWL : 1;
        uint16 RCD : 1;
        uint16 TRP : 1;
    };
};

// 1F0  R/W  16,32    0000      RTCSR   Refresh Timer Control/Status Register
//
//   bits   r/w  code     description
//   15-8   R    -        Reserved - must be zero
//      7   R/W  CMF      Compare Match Flag [set when RTCNT==RTCOR; cleared by reading 1 then writing 0]
//      6   R/W  CMIE     Compare Match Interrupt Enable
//    5-3   R/W  CKS2-0   Compare Match Interrupt Enable
//                          000 (0) = Count-up disabled
//                          001 (1) = CLK/4
//                          010 (2) = CLK/16
//                          011 (3) = CLK/64
//                          100 (4) = CLK/256
//                          101 (5) = CLK/1024
//                          110 (6) = CLK/2048
//                          111 (7) = CLK/4096
//    2-0   R    -        Reserved - must be zero
union RegRTCSR {
    uint16 u16;
    struct {
        uint16 _rsvd0 : 1;
        uint16 _rsvd1 : 1;
        uint16 _rsvd2 : 1;
        uint16 CKSn : 3;
        uint16 CMIE : 1;
        uint16 CMF : 1;
    };
};

// 1F4  R/W  16,32    0000      RTCNT   Refresh Timer Counter
//
//   bits   r/w  code     description
//   15-8   R    -        Reserved - must be zero
//    7-0   R/W  RTCNT    Refresh Timer Counter
using RegRTCNT = uint8;

// 1F8  R/W  16,32    0000      RTCOR   Refresh Timer Constant Register
//
//   bits   r/w  code     description
//   15-8   R    -        Reserved - must be zero
//    7-0   R/W  RTCOR    Refresh Timer Constant Register
using RegRTCOR = uint8;

} // namespace ymir::sh2
