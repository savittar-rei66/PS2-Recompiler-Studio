#include "../core/recompilation/native_block_dispatcher.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using ps2::cpu::CpuState;

static void block_one(CpuState* state) {
    state->registers.write_gpr(1, {7, 0});
}

static void block_two(CpuState* state) {
    const auto value =
        state->registers.read_gpr(1).low;

    state->registers.write_gpr(
        2, {value + 10, 0});
}

int main() {
    NativeBlockDispatcher dispatcher;

    BlockMetadata first{};
    BlockMetadata second{};

    assert(BlockMetadata::create(
        0x100000, 2, first));

    assert(BlockMetadata::create(
        0x100008, 3, second));

    first.arm64_count = 10;
    second.arm64_count = 15;

    assert(dispatcher.register_block(
        first, block_one));

    assert(dispatcher.register_block(
        second, block_two));

    assert(dispatcher.size() == 2);

    std::cout << "[OK] Native blocks registered\n";

    assert(dispatcher.contains(0x100000));
    assert(dispatcher.contains(0x100008));
    assert(!dispatcher.contains(0x200000));

    std::cout << "[OK] Block address lookup\n";

    assert(!dispatcher.register_block(
        first, block_one));

    std::cout << "[OK] Duplicate block rejected\n";

    assert(!dispatcher.register_block(
        first, nullptr));

    std::cout << "[OK] Null function rejected\n";

    auto invalid = first;
    invalid.end_pc += 4;

    assert(!dispatcher.register_block(
        invalid, block_one));

    std::cout << "[OK] Invalid metadata rejected\n";

    CpuState state{};
    state.registers.pc = 0x200000;

    auto result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    std::cout << "[OK] Missing block detected\n";

    state.registers.pc = 0x100000;
    state.halted = true;

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::CPU_HALTED);

    state.halted = false;

    std::cout << "[OK] Halted CPU protected\n";

    state.branch_pending = true;

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::RUNTIME_ERROR);

    assert(result.runtime_status ==
           NativeBlockStatus::PENDING_BRANCH);

    state.branch_pending = false;

    std::cout << "[OK] Runtime error propagated\n";

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(result.executed_blocks == 1);
    assert(state.registers.pc == 0x100008);
    assert(state.instruction_count == 2);
    assert(state.registers.read_gpr(1).low == 7);

    std::cout << "[OK] Single block execution\n";

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::SUCCESS);

    assert(state.registers.read_gpr(2).low == 17);
    assert(state.registers.pc == 0x100014);
    assert(state.instruction_count == 5);

    std::cout << "[OK] Dependent block execution\n";

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 1);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(result.executed_blocks == 1);
    assert(state.registers.pc == 0x100008);

    std::cout << "[OK] Execution limit respected\n";

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 10);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 2);
    assert(state.instruction_count == 5);
    assert(state.registers.pc == 0x100014);
    assert(state.registers.read_gpr(2).low == 17);

    std::cout << "[OK] Multiple block execution\n";

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 0);

    assert(result.executed_blocks == 0);
    assert(state.instruction_count == 0);
    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    std::cout << "[OK] Zero execution budget\n";

    dispatcher.clear();

    assert(dispatcher.size() == 0);
    assert(!dispatcher.contains(0x100000));

    std::cout << "[OK] Block registry cleared\n";

    std::cout << "\nTodos os testes do Dispatcher passaram!\n";

    return 0;
}
