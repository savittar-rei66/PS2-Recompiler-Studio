#include "../../core/recompilation/native_block_dispatcher.h"
#include "native_chain_metadata.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using ps2::cpu::CpuState;

extern "C" void ps2_chain_0(CpuState*);
extern "C" void ps2_chain_1(CpuState*);
extern "C" void ps2_chain_2(CpuState*);

int main() {
    NativeBlockDispatcher dispatcher;

    assert(dispatcher.register_block(
        chain_metadata[0], ps2_chain_0));

    assert(dispatcher.register_block(
        chain_metadata[1], ps2_chain_1));

    assert(dispatcher.register_block(
        chain_metadata[2], ps2_chain_2));

    std::cout << "[OK] Three native AOT blocks registered\n";

    CpuState state{};
    state.registers.pc = 0x100000;

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    for (std::size_t i = 1; i < 32; ++i) {
        state.registers.write_gpr(i, {0, marker});
    }

    auto result = dispatcher.run(state, 1);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(result.executed_blocks == 1);
    assert(state.registers.pc == 0x100008);
    assert(state.instruction_count == 2);

    assert(state.registers.read_gpr(1).low == 7);
    assert(state.registers.read_gpr(2).low == 10);

    std::cout << "[OK] Native block 1 executed\n";

    result = dispatcher.run(state, 1);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(result.executed_blocks == 1);
    assert(state.registers.pc == 0x100010);
    assert(state.instruction_count == 4);

    assert(state.registers.read_gpr(3).low == 17);
    assert(state.registers.read_gpr(4).low == 68);

    std::cout << "[OK] Native block 2 executed\n";

    result = dispatcher.run(state, 1);

    assert(result.status ==
           DispatchStatus::BLOCK_LIMIT_REACHED);

    assert(result.executed_blocks == 1);
    assert(state.registers.read_gpr(5).low == 317);

    std::cout << "[OK] Native block 3 executed\n";

    assert(state.registers.pc == 0x100018);

    std::cout << "[OK] Final program counter\n";

    assert(state.instruction_count == 6);

    std::cout << "[OK] Total instruction count\n";

    for (std::size_t i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high
               == marker);
    }

    std::cout << "[OK] Upper register values preserved\n";

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register preserved\n";

    result = dispatcher.step(state);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    std::cout << "[OK] End of native chain detected\n";

    state.reset();
    state.registers.pc = 0x100000;

    result = dispatcher.run(state, 10);

    assert(result.status ==
           DispatchStatus::BLOCK_NOT_FOUND);

    assert(result.executed_blocks == 3);
    assert(state.instruction_count == 6);
    assert(state.registers.pc == 0x100018);
    assert(state.registers.read_gpr(5).low == 317);

    std::cout << "[OK] Complete native chain execution\n";

    std::cout << "\nNative AOT chain passed!\n";

    return 0;
}
