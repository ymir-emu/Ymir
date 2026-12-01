#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <ymir/core/configuration.hpp>
#include <ymir/core/scheduler.hpp>
#include <ymir/hw/vdp/vdp.hpp>
#include <ymir/sys/bus.hpp>

using namespace ymir;

TEST_CASE("VDP1 command processing stalls during SCU DMA", "[vdp][dma]") {
    const bool threaded = GENERATE(false, true);

    core::Scheduler scheduler;
    core::Configuration config;
    vdp::VDP vdp{scheduler, config};
    sys::SH2Bus bus;
    vdp.MapMemory(bus);
    config.swRenderer.threadedVDP1 = threaded;

    bus.Write<uint16>(0x5C0'0000, 0x8000);
    bus.Write<uint16>(0x5D0'0004, 1);
    REQUIRE(vdp.GetProbe().GetVDP1Regs().currFrameEnded == false);

    vdp.CbVDP1DMAStateChange(true);
    vdp.Advance(100);
    CHECK_FALSE(vdp.GetProbe().GetVDP1Regs().currFrameEnded);

    vdp.CbVDP1DMAStateChange(false);
    vdp.Advance(100);
    CHECK(vdp.GetProbe().GetVDP1Regs().currFrameEnded);
}
