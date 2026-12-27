#include "../../core/recompilation/native_block_dispatcher.h"
#include "../../core/memory/ram.h"
#include "native_mixed_metadata.h"

#include <cassert>
#include <iostream>

using namespace ps2::cpu;
using namespace ps2::recompilation;

int main() {
    ps2::memory::MainRam ram;

    CpuState state{};
    NativeBlockDispatcher dispatcher;

    state.attach_ram(ram);

    constexpr std::size_t block_count =
        sizeof(mixed_metadata) /
        sizeof(mixed_metadata[0]);

    static_assert(
        block_count ==
        sizeof(mixed_functions) /
        sizeof(mixed_functions[0])
    );

    for (std::size_t i = 0;
         i < block_count; ++i) {

        assert(dispatcher.register_block(
            mixed_metadata[i],
            mixed_functions[i]));
    }

    assert(dispatcher.size() == 6);

    std::cout << "[OK] Automatic block registration\n";

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    for (unsigned i = 1; i < 32; ++i) {
        state.registers.write_gpr(
            i, {0, marker});
    }

    state.registers.pc =
        mixed_metadata[0].start_pc;

    auto result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 6);

    std::cout << "[OK] Complete mixed program executed\n";

    const std::uint64_t expected[] = {
        256, 7, 10, 17, 17, 68, 68
    };

    for (unsigned i = 1; i <= 7; ++i) {
        assert(state.registers.read_gpr(i).low ==
               expected[i - 1]);

        std::cout
            << "[OK] Register r"
            << i << " = "
            << expected[i - 1] << "\n";
    }

    std::uint32_t value = 0;

    assert(ram.read32(0x100, value));
    assert(value == 17);

    std::cout << "[OK] RAM[256] = 17\n";

    assert(ram.read32(0x104, value));
    assert(value == 68);

    std::cout << "[OK] RAM[260] = 68\n";

    assert(state.registers.pc == 0x100024);

    std::cout << "[OK] Final program counter\n";

    assert(state.instruction_count == 9);

    std::cout << "[OK] Nine MIPS instructions executed\n";

    for (unsigned i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high ==
               marker);
    }

    std::cout << "[OK] Upper register values preserved\n";

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register preserved\n";

    assert(state.memory_fault ==
           MemoryFault::NONE);

    std::cout << "[OK] No memory faults\n";

    // Test memory failure after arithmetic execution.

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

    assert(result.executed_blocks == 1);

    std::cout << "[OK] Mixed program fault detected\n";

    assert(state.registers.pc == 0x100010);
    assert(state.instruction_count == 4);
    assert(state.registers.read_gpr(4).low == 17);

    std::cout << "[OK] Previous arithmetic progress preserved\n";

    state.attach_ram(ram);
    state.clear_memory_fault();

    result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 5);
    assert(state.instruction_count == 9);
    assert(state.registers.pc == 0x100024);
    assert(state.registers.read_gpr(7).low == 68);

    std::cout << "[OK] Mixed program resumed after fault\n";

    std::cout << "\nNative mixed program passed!\n";

    return 0;
}
