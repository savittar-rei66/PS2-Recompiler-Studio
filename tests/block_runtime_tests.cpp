#include "../core/recompilation/addressed_block_compiler.h"
#include "../core/recompilation/native_block_runtime.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using ps2::cpu::CpuState;

static int calls = 0;

static void test_function(CpuState* state) {
    ++calls;
    state->registers.write_gpr(1, {42, 0});
}

int main() {
    BlockMetadata metadata{};

    assert(BlockMetadata::create(
        0x100000, 3, metadata));

    assert(metadata.start_pc == 0x100000);
    assert(metadata.end_pc == 0x10000C);
    assert(metadata.instruction_count == 3);

    std::cout << "[OK] Block metadata\n";

    assert(!BlockMetadata::create(
        0x100001, 3, metadata));

    std::cout << "[OK] Unaligned address rejected\n";

    assert(!BlockMetadata::create(
        0x100000, 0, metadata));

    std::cout << "[OK] Empty block rejected\n";

    assert(!BlockMetadata::create(
        0xFFFFFFFC, 1, metadata));

    std::cout << "[OK] Address overflow rejected\n";

    AddressedBlock block;

    assert(AddressedBlockCompiler::compile(
        0x100000,
        {0x24010007, 0x2402000A, 0x00221821},
        block) == AddressedBlockStatus::SUCCESS);

    assert(block.metadata.end_pc == 0x10000C);
    assert(block.metadata.arm64_count == 16);

    std::cout << "[OK] Addressed block compilation\n";

    const auto previous =
        block.emitter.instructions();

    assert(AddressedBlockCompiler::compile(
        0x200000,
        {0xFFFFFFFF},
        block) ==
        AddressedBlockStatus::TRANSLATION_FAILED);

    assert(block.emitter.instructions() == previous);
    assert(block.metadata.start_pc == 0x100000);

    std::cout << "[OK] Previous addressed block preserved\n";

    CpuState state{};
    state.registers.pc = 0x100000;

    metadata = block.metadata;

    assert(NativeBlockRuntime::execute(
        state, metadata, nullptr) ==
        NativeBlockStatus::INVALID_FUNCTION);

    std::cout << "[OK] Null function rejected\n";

    auto invalid = metadata;
    invalid.end_pc += 4;

    assert(NativeBlockRuntime::execute(
        state, invalid, test_function) ==
        NativeBlockStatus::INVALID_METADATA);

    std::cout << "[OK] Invalid metadata rejected\n";

    state.halted = true;

    assert(NativeBlockRuntime::execute(
        state, metadata, test_function) ==
        NativeBlockStatus::CPU_HALTED);

    state.halted = false;

    std::cout << "[OK] Halted CPU protected\n";

    state.branch_pending = true;

    assert(NativeBlockRuntime::execute(
        state, metadata, test_function) ==
        NativeBlockStatus::PENDING_BRANCH);

    state.branch_pending = false;

    std::cout << "[OK] Pending branch protected\n";

    state.registers.pc = 0x200000;

    assert(NativeBlockRuntime::execute(
        state, metadata, test_function) ==
        NativeBlockStatus::PC_MISMATCH);

    state.registers.pc = 0x100000;

    std::cout << "[OK] PC mismatch rejected\n";

    state.instruction_count =
        std::numeric_limits<std::uint64_t>::max();

    assert(NativeBlockRuntime::execute(
        state, metadata, test_function) ==
        NativeBlockStatus::COUNTER_OVERFLOW);

    state.instruction_count = 0;

    std::cout << "[OK] Counter overflow rejected\n";

    assert(calls == 0);

    std::cout << "[OK] Rejected blocks never executed\n";

    assert(NativeBlockRuntime::execute(
        state, metadata, test_function) ==
        NativeBlockStatus::SUCCESS);

    assert(calls == 1);
    assert(state.registers.read_gpr(1).low == 42);

    std::cout << "[OK] Runtime function executed\n";

    assert(state.registers.pc == 0x10000C);

    std::cout << "[OK] Program counter updated\n";

    assert(state.instruction_count == 3);

    std::cout << "[OK] Instruction counter updated\n";

    std::cout << "\nTodos os testes do runtime passaram!\n";

    return 0;
}
