
#include "../core/cpu/executor.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace ps2::cpu;

int main() {
    CpuState state{};

    // ADDU: 10 + 5 = 15
    state.registers.write_gpr(1, {10, 0});
    state.registers.write_gpr(2, {5, 0});

    Instruction addu{0x00221821};
    assert(Executor::execute(state, addu) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 15);

    // SUBU: 10 - 5 = 5
    Instruction subu{0x00221823};
    assert(Executor::execute(state, subu) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 5);

    // AND: 10 AND 5 = 0
    Instruction and_inst{0x00221824};
    assert(Executor::execute(state, and_inst) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 0);

    // OR: 10 OR 5 = 15
    Instruction or_inst{0x00221825};
    assert(Executor::execute(state, or_inst) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 15);

    // XOR: 10 XOR 5 = 15
    Instruction xor_inst{0x00221826};
    assert(Executor::execute(state, xor_inst) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 15);

    std::cout << "Todos os testes do executor passaram!\n";

    return 0;
}
