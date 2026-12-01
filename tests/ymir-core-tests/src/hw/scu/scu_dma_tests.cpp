#include <catch2/catch_test_macros.hpp>

#include <ymir/core/scheduler.hpp>
#include <ymir/hw/scu/scu.hpp>
#include <ymir/sys/bus.hpp>

#include <array>

using namespace ymir;

namespace {

struct TestSubject {
    core::Scheduler scheduler;
    sys::SH2Bus bus;
    scu::SCU scu{scheduler, bus};
    std::array<uint8, 0x10000> source{};
    uint32 writeAddress = 0;
    uint16 writeValue = 0;
    uint32 writeCount = 0;
    uint32 vdp1DMAStateChangeCount = 0;
    bool vdp1DMAActiveAtWrite = false;
    bool vdp1DMAStateAtWrite = false;
    bool vdp1DMAState = false;

    TestSubject() {
        source[0] = 0x12;
        source[1] = 0x34;

        scu.MapMemory(bus);
        scu.MapCallbacks(
            {}, {},
            {this,
             [](bool active, void *ctx) {
                 auto &subject = *static_cast<TestSubject *>(ctx);
                 if (subject.vdp1DMAState != active) {
                     ++subject.vdp1DMAStateChangeCount;
                 }
                 subject.vdp1DMAState = active;
             }});
        bus.MapArray(0x200'0000, 0x200'0FFF, source, true);
        bus.MapNormal(
            0x5C0'0000, 0x5D7'FFFF, this,
            [](uint32 address, uint16 value, void *ctx) {
                static_cast<TestSubject *>(ctx)->OnDestinationWrite(address, value);
            });
        bus.MapNormal(
            0x5E0'0000, 0x5E0'0FFF, this,
            [](uint32 address, uint16 value, void *ctx) {
                static_cast<TestSubject *>(ctx)->OnDestinationWrite(address, value);
            });
    }

    void StartTransfer(uint32 destination) {
        auto &probe = scu.GetProbe();
        probe.SetDMASourceAddress(0, 0x200'0000);
        probe.SetDMADestinationAddress(0, destination);
        probe.SetDMATransferCount(0, 2);
        probe.SetDMAEnabled(0, true);
        bus.Write<uint8>(0x5FE'0013, 1);
    }

    void OnDestinationWrite(uint32 address, uint16 value) {
        writeAddress = address;
        writeValue = value;
        vdp1DMAActiveAtWrite = scu.IsVDP1DMAActive();
        vdp1DMAStateAtWrite = vdp1DMAState;
        ++writeCount;
    }
};

} // namespace

TEST_CASE("SCU DMA writes to VDP1 memory mark VDP1 active", "[scu][dma][vdp1]") {
    for (const uint32 destination : {0x5C0'0000, 0x5C7'FFFE}) {
        TestSubject subject;

        subject.StartTransfer(destination);

        CHECK(subject.writeCount == 1);
        CHECK(subject.vdp1DMAActiveAtWrite);
        CHECK(subject.vdp1DMAStateAtWrite);
        CHECK_FALSE(subject.vdp1DMAState);
        CHECK(subject.vdp1DMAStateChangeCount == 2);
        CHECK_FALSE(subject.scu.IsVDP1DMAActive());
        CHECK(subject.writeAddress == destination);
    }
}

TEST_CASE("SCU DMA writes to VDP1 framebuffer do not stall VDP1", "[scu][dma][vdp1]") {
    for (const uint32 destination : {0x5C8'0000, 0x5CF'FFFE}) {
        TestSubject subject;

        subject.StartTransfer(destination);

        CHECK(subject.writeCount == 1);
        CHECK_FALSE(subject.vdp1DMAActiveAtWrite);
        CHECK_FALSE(subject.vdp1DMAStateAtWrite);
        CHECK_FALSE(subject.vdp1DMAState);
        CHECK(subject.vdp1DMAStateChangeCount == 0);
        CHECK(subject.writeAddress == destination);
    }
}

TEST_CASE("SCU DMA writes to VDP1 registers are ignored", "[scu][dma][vdp1]") {
    TestSubject subject;

    subject.StartTransfer(0x5D0'0000);

    CHECK(subject.writeCount == 0);
    CHECK_FALSE(subject.vdp1DMAState);
    CHECK(subject.vdp1DMAStateChangeCount == 0);
    CHECK_FALSE(subject.scu.IsVDP1DMAActive());
    CHECK_FALSE(subject.scu.IsDMAActive());
}

TEST_CASE("SCU DMA to VDP2 writes to its destination", "[scu][dma][vdp1]") {
    TestSubject subject;

    subject.StartTransfer(0x5E0'0000);

    CHECK(subject.writeCount == 1);
    CHECK_FALSE(subject.vdp1DMAActiveAtWrite);
    CHECK_FALSE(subject.scu.IsVDP1DMAActive());
    CHECK(subject.vdp1DMAStateChangeCount == 0);
    CHECK(subject.writeAddress == 0x5E0'0000);
    CHECK(subject.writeValue == 0x1234);
}
