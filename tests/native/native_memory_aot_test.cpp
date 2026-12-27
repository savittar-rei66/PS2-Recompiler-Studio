#include "../../core/recompilation/native_block_dispatcher.h"
#include "../../core/recompilation/native_memory_helper.h"
#include "../../core/memory/ram.h"

#include <cassert>
#include <iostream>

using namespace ps2::cpu;
using namespace ps2::recompilation;
using ps2::memory::MainRam;

extern "C" void ps2_mem_sb(CpuState*);
extern "C" void ps2_mem_lb(CpuState*);
extern "C" void ps2_mem_lbu(CpuState*);
extern "C" void ps2_mem_sh(CpuState*);
extern "C" void ps2_mem_lh(CpuState*);
extern "C" void ps2_mem_lhu(CpuState*);
extern "C" void ps2_mem_sw(CpuState*);
extern "C" void ps2_mem_lw(CpuState*);

int main() {
    MainRam ram;
    CpuState state{};
    NativeBlockDispatcher dispatcher;

    state.attach_ram(ram);

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    const NativeBlockFunction functions[] = {
        ps2_mem_sb,
        ps2_mem_lb,
        ps2_mem_lbu,
        ps2_mem_sh,
        ps2_mem_lh,
        ps2_mem_lhu,
        ps2_mem_sw,
        ps2_mem_lw
    };

    std::uint32_t pc = 0x100000;

    for (auto function : functions) {
        BlockMetadata metadata{};

        assert(BlockMetadata::create(
            pc, 1, metadata));

        metadata.arm64_count = 8;

        assert(dispatcher.register_block(
            metadata, function));

        pc = metadata.end_pc;
    }

    assert(dispatcher.size() == 8);

    std::cout << "[OK] Eight memory blocks registered\n";

    state.registers.pc = 0x100000;

    for (unsigned i = 1; i < 32; ++i) {
        state.registers.write_gpr(
            i, {0, marker});
    }

    state.registers.write_gpr(
        1, {0x100, marker});

    state.registers.write_gpr(
        2, {0x80008080, marker});

    auto result = dispatcher.run(state, 8);

    assert(result.executed_blocks == 8);
    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    std::cout << "[OK] Eight AOT memory blocks executed\n";

    std::uint8_t byte = 0;
    std::uint16_t half = 0;
    std::uint32_t word = 0;

    assert(ram.read8(0x100, byte));
    assert(byte == 0x80);

    std::cout << "[OK] Native SB\n";

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFFFFFFFF80ULL);

    std::cout << "[OK] Native LB\n";

    assert(state.registers.read_gpr(4).low ==
           0x80);

    std::cout << "[OK] Native LBU\n";

    assert(ram.read16(0x102, half));
    assert(half == 0x8080);

    std::cout << "[OK] Native SH\n";

    assert(state.registers.read_gpr(5).low ==
           0xFFFFFFFFFFFF8080ULL);

    std::cout << "[OK] Native LH\n";

    assert(state.registers.read_gpr(6).low ==
           0x8080);

    std::cout << "[OK] Native LHU\n";

    assert(ram.read32(0x104, word));
    assert(word == 0x80008080);

    std::cout << "[OK] Native SW\n";

    assert(state.registers.read_gpr(7).low ==
           0xFFFFFFFF80008080ULL);

    std::cout << "[OK] Native LW\n";

    assert(state.registers.pc == 0x100020);
    assert(state.instruction_count == 8);

    std::cout << "[OK] PC and instruction count\n";

    for (unsigned i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high ==
               marker);
    }

    std::cout << "[OK] Upper registers preserved\n";

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register preserved\n";

    state.registers.pc = 0x10001C;

    state.registers.write_gpr(
        1, {0x101, marker});

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::RUNTIME_ERROR);

    assert(result.runtime_status ==
           NativeBlockStatus::MEMORY_ACCESS_FAILED);

    assert(state.memory_fault ==
           MemoryFault::INVALID_READ);

    assert(state.fault_address == 0x105);

    std::cout << "[OK] Native memory fault propagated\n";

    assert(state.registers.pc == 0x10001C);
    assert(state.instruction_count == 8);
    assert(result.executed_blocks == 0);

    std::cout << "[OK] Fault preserves PC and count\n";

    assert(state.registers.read_gpr(7).low ==
           0xFFFFFFFF80008080ULL);

    std::cout << "[OK] Fault preserves destination\n";

    state.clear_memory_fault();

    state.registers.write_gpr(
        1, {0x100, marker});

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(state.registers.pc == 0x100020);
    assert(state.instruction_count == 9);

    std::cout << "[OK] Native fault recovery\n";

    std::cout << "\nNative memory AOT tests passed!\n";

    return 0;
}
