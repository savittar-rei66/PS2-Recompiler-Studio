#include "../../core/recompilation/native_block_dispatcher.h"
#include "../../core/memory/ram.h"
#include "native_control_flow_metadata.h"

#include <cassert>
#include <iostream>

using namespace ps2::cpu;
using namespace ps2::recompilation;

int main() {
    ps2::memory::MainRam ram;

    CpuState state{};
    state.attach_ram(ram);

    NativeBlockDispatcher dispatcher;

    constexpr std::size_t count =
        sizeof(flow_metadata) /
        sizeof(flow_metadata[0]);

    static_assert(count ==
        sizeof(flow_functions) /
        sizeof(flow_functions[0]));

    assert(count == 5);

    std::cout << "[OK] Five automatic blocks generated\n";

    for (std::size_t i = 0; i < count; ++i) {
        assert(dispatcher.register_block(
            flow_metadata[i],
            flow_functions[i]));
    }

    assert(dispatcher.size() == 5);

    std::cout << "[OK] Automatic native registration\n";

    assert(flow_metadata[2].dynamic_pc);

    for (std::size_t i = 0; i < count; ++i) {
        if (i != 2) {
            assert(!flow_metadata[i].dynamic_pc);
        }
    }

    std::cout << "[OK] Dynamic PC metadata preserved\n";

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    for (unsigned i = 1; i < 32; ++i) {
        state.registers.write_gpr(
            i, {0, marker});
    }

    state.registers.pc = 0x100000;

    auto result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 9);

    std::cout << "[OK] Complete native program executed\n";

    assert(state.registers.read_gpr(1).low == 0);

    std::cout << "[OK] Native loop completed\n";

    assert(state.registers.read_gpr(2).low == 3);

    std::cout << "[OK] Three delay slot executions\n";

    std::uint32_t value = 0;

    assert(ram.read32(0x100, value));
    assert(value == 3);

    std::cout << "[OK] Native loop result stored in RAM\n";

    assert(state.registers.read_gpr(3).low == 3);

    std::cout << "[OK] Native loop result loaded from RAM\n";

    assert(state.registers.pc == 0x10001C);

    std::cout << "[OK] Final program counter\n";

    assert(state.instruction_count == 13);

    std::cout << "[OK] Thirteen MIPS instructions executed\n";

    for (unsigned i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high ==
               marker);
    }

    std::cout << "[OK] Upper registers preserved\n";

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register preserved\n";

    assert(state.memory_fault == MemoryFault::NONE);

    std::cout << "[OK] No memory faults\n";

    assert(!state.branch_pending);

    std::cout << "[OK] No pending branch\n";

    // Pause after the first loop iteration.

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 3);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(state.registers.pc == 0x100008);
    assert(state.registers.read_gpr(1).low == 2);
    assert(state.registers.read_gpr(2).low == 1);
    assert(state.instruction_count == 5);

    std::cout << "[OK] Automatic loop execution paused\n";

    result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(state.registers.read_gpr(3).low == 3);
    assert(state.instruction_count == 13);

    std::cout << "[OK] Automatic program resumed\n";

    // Test memory fault after successful loop.

    state.reset();
    state.detach_ram();

    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::RUNTIME_ERROR);

    assert(result.runtime_status ==
           NativeBlockStatus::MEMORY_ACCESS_FAILED);

    assert(state.memory_fault ==
           MemoryFault::RAM_NOT_ATTACHED);

    std::cout << "[OK] Memory fault after native loop\n";

    assert(result.executed_blocks == 7);
    assert(state.registers.pc == 0x100014);
    assert(state.instruction_count == 11);
    assert(state.registers.read_gpr(2).low == 3);

    std::cout << "[OK] Loop progress preserved after fault\n";

    state.attach_ram(ram);
    state.clear_memory_fault();

    result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 2);
    assert(state.registers.read_gpr(3).low == 3);
    assert(state.instruction_count == 13);
    assert(state.registers.pc == 0x10001C);

    std::cout << "[OK] Native program recovered from fault\n";

    std::cout
        << "\nNative control flow tests passed!\n";

    return 0;
}
