#include "../../core/recompilation/native_block_dispatcher.h"
#include "native_branch_metadata.h"

#include <cassert>
#include <iostream>

using namespace ps2::cpu;
using namespace ps2::recompilation;

int main() {
    CpuState state{};
    NativeBlockDispatcher dispatcher;

    for (unsigned i = 0; i < 4; ++i) {
        assert(dispatcher.register_block(
            branch_metadata[i],
            branch_functions[i]));
    }

    assert(dispatcher.size() == 4);

    std::cout << "[OK] Native branch blocks registered\n";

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

    assert(result.executed_blocks == 7);

    std::cout << "[OK] Native loop completed\n";

    assert(state.registers.read_gpr(1).low == 0);

    std::cout << "[OK] Loop counter reached zero\n";

    assert(state.registers.read_gpr(2).low == 3);

    std::cout << "[OK] Delay slot executed three times\n";

    assert(state.registers.pc == 0x100014);

    std::cout << "[OK] Loop exit PC\n";

    assert(state.instruction_count == 11);

    std::cout << "[OK] Eleven MIPS instructions executed\n";

    for (unsigned i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high ==
               marker);
    }

    std::cout << "[OK] Upper register values preserved\n";

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register preserved\n";

    assert(!state.branch_pending);

    std::cout << "[OK] No pending branch remains\n";

    // BEQ taken, even when delay slot changes r1.

    state.reset();
    state.registers.pc = 0x200000;

    state.registers.write_gpr(1, {7, marker});
    state.registers.write_gpr(2, {7, marker});

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(state.registers.pc == 0x200010);

    std::cout << "[OK] Native BEQ taken\n";

    assert(state.registers.read_gpr(1).low == 8);

    std::cout << "[OK] BEQ delay slot executed\n";

    assert(state.instruction_count == 2);

    std::cout << "[OK] Branch instruction count\n";

    // BEQ not taken.

    state.reset();
    state.registers.pc = 0x200000;

    state.registers.write_gpr(1, {7, 0});
    state.registers.write_gpr(2, {8, 0});

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(state.registers.pc == 0x200008);

    std::cout << "[OK] Native BEQ not taken\n";

    assert(state.registers.read_gpr(1).low == 8);

    std::cout << "[OK] Branch condition preserved across delay slot\n";

    // Compare all lower 64 bits.

    state.reset();
    state.registers.pc = 0x200000;

    state.registers.write_gpr(
        1, {0x100000001ULL, 0});

    state.registers.write_gpr(2, {1, 0});

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(state.registers.pc == 0x200008);

    std::cout << "[OK] Native 64-bit branch comparison\n";

    // Stop and resume loop using block budget.

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 3);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(result.executed_blocks == 3);
    assert(state.registers.pc == 0x100008);
    assert(state.registers.read_gpr(1).low == 2);
    assert(state.registers.read_gpr(2).low == 1);

    std::cout << "[OK] Loop execution budget respected\n";

    result = dispatcher.run(state, 32);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(state.registers.read_gpr(1).low == 0);
    assert(state.registers.read_gpr(2).low == 3);
    assert(state.instruction_count == 11);

    std::cout << "[OK] Native loop resumed correctly\n";

    std::cout << "\nNative branch tests passed!\n";

    return 0;
}
