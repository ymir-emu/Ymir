#pragma once

#include <ymir/core/types.hpp>

#include <array>

namespace ymir::savestate {

struct SMPCSaveState {
    alignas(16) std::array<uint8, 7> IREG;
    alignas(16) std::array<uint8, 32> OREG;
    uint8 COMREG;
    uint8 SR;
    bool SF;
    uint8 PDR1;
    uint8 PDR2;
    uint8 DDR1;
    uint8 DDR2;
    uint8 IOSEL;
    uint8 EXLE;

    struct INTBACKSaveState {
        bool getPeripheralData;
        bool optimize;
        uint8 port1mode;
        uint8 port2mode;

        std::vector<uint8> report;
        size_t reportOffset;
        bool inProgress;
        bool inOptimizedWindow;
    } intback;

    uint8 busValue;
    bool resetDisable;
    uint8 commandEventState; // 0 = OnCommandEvent, 1 = OnINTBACKBreakEvent

    sint64 rtcTimestamp;
    uint64 rtcSysClockCount;
};

} // namespace ymir::savestate
