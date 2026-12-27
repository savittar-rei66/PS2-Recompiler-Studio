#include "../core/recompilation/native_memory_bridge.h"
#include "../core/recompilation/native_block_dispatcher.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using namespace ps2::cpu;
using ps2::memory::MainRam;

static void load_word(CpuState* state) {
    NativeMemoryBridge::execute(
        *state, MemoryOperation::LW, 1, 3, 0);
}

int main() {
    MainRam ram;
    CpuState state{};

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    state.attach_ram(ram);

    assert(state.ram == &ram);

    std::cout << "[OK] RAM attached\n";

    state.registers.write_gpr(1, {0x100, 0});
    state.registers.write_gpr(
        2, {0x80000001, marker});

    state.registers.write_gpr(3, {0, marker});

    assert(NativeMemoryBridge::execute(
        state, MemoryOperation::SW, 1, 2, 0));

    std::uint32_t word = 0;

    assert(ram.read32(0x100, word));
    assert(word == 0x80000001);

    std::cout << "[OK] CPU memory store\n";

    assert(NativeMemoryBridge::execute(
        state, MemoryOperation::LW, 1, 3, 0));

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000001ULL);

    std::cout << "[OK] CPU signed memory load\n";

    assert(state.registers.read_gpr(3).high ==
           marker);

    std::cout << "[OK] Upper register preserved\n";

    assert(NativeMemoryBridge::execute(
        state, MemoryOperation::LW, 1, 0, 0));

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register protected\n";

    assert(!NativeMemoryBridge::execute(
        state, MemoryOperation::LW, 1, 3, 1));

    assert(state.memory_fault ==
           MemoryFault::INVALID_READ);

    assert(state.fault_address == 0x101);

    std::cout << "[OK] Invalid read fault\n";

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000001ULL);

    assert(state.registers.read_gpr(3).high ==
           marker);

    std::cout << "[OK] Failed load preserves register\n";

    assert(!NativeMemoryBridge::execute(
        state, MemoryOperation::SW, 1, 2, 4));

    assert(ram.read32(0x104, word));
    assert(word == 0);

    std::cout << "[OK] Pending fault prevents access\n";

    state.clear_memory_fault();

    assert(!NativeMemoryBridge::execute(
        state, MemoryOperation::SW, 1, 2, 1));

    assert(state.memory_fault ==
           MemoryFault::INVALID_WRITE);

    assert(state.fault_address == 0x101);

    std::cout << "[OK] Invalid write fault\n";

    state.clear_memory_fault();

    assert(!NativeMemoryBridge::execute(
        state, MemoryOperation::LW, 1, 0, 1));

    assert(state.memory_fault ==
           MemoryFault::INVALID_READ);

    std::cout << "[OK] Invalid load to zero still faults\n";

    state.clear_memory_fault();
    state.detach_ram();

    assert(!NativeMemoryBridge::execute(
        state, MemoryOperation::LW, 1, 3, 0));

    assert(state.memory_fault ==
           MemoryFault::RAM_NOT_ATTACHED);

    std::cout << "[OK] Missing RAM detected\n";

    state.attach_ram(ram);
    state.reset();

    assert(state.ram == &ram);
    assert(state.memory_fault == MemoryFault::NONE);
    assert(state.fault_address == 0);

    assert(ram.read32(0x100, word));
    assert(word == 0x80000001);

    std::cout << "[OK] Reset preserves RAM binding\n";

    BlockMetadata metadata{};

    assert(BlockMetadata::create(
        0x100000, 1, metadata));

    metadata.arm64_count = 1;

    NativeBlockDispatcher dispatcher;

    assert(dispatcher.register_block(
        metadata, load_word));

    state.registers.pc = 0x100000;
    state.registers.write_gpr(1, {0x101, 0});
    state.registers.write_gpr(3, {123, marker});

    auto result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::RUNTIME_ERROR);

    assert(result.runtime_status ==
           NativeBlockStatus::MEMORY_ACCESS_FAILED);

    assert(result.executed_blocks == 0);

    std::cout << "[OK] Dispatcher propagates memory fault\n";

    assert(state.registers.pc == 0x100000);
    assert(state.instruction_count == 0);

    std::cout << "[OK] Failed block preserves PC and count\n";

    state.clear_memory_fault();
    state.registers.write_gpr(1, {0x100, 0});

    result = dispatcher.step(state);

    assert(result.status == DispatchStatus::SUCCESS);
    assert(result.executed_blocks == 1);
    assert(state.registers.pc == 0x100004);
    assert(state.instruction_count == 1);

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000001ULL);

    std::cout << "[OK] Successful block after fault recovery\n";

    std::cout << "\nMemory bridge tests passed!\n";

    return 0;
}
