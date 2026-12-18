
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

        // ADDI: 10 + 7 = 17
    Instruction addi{0x20230007};
    assert(Executor::execute(state, addi, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 17);
       // ADD
    state.registers.write_gpr(1, {10, 0});
    state.registers.write_gpr(2, {5, 0});

    Instruction add{0x00221820};
    assert(Executor::execute(state, add, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 15);

    // ADD com overflow
    state.registers.write_gpr(1, {0x7FFFFFFF, 0});
    state.registers.write_gpr(2, {1, 0});

    Instruction add_overflow{0x00221820};
    assert(
        Executor::execute(state, add_overflow, ram) ==
        ExecutionResult::UNSUPPORTED_INSTRUCTION
    ); // ADD
    state.registers.write_gpr(1, {10, 0});
    state.registers.write_gpr(2, {5, 0});

    Instruction add{0x00221820};
    assert(Executor::execute(state, add, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 15);
    // ANDI
      // ADD com overflow
        // SUB
    state.registers.write_gpr(1, {15, 0});
    state.registers.write_gpr(2, {5, 0});

    Instruction sub{0x00221822};
    assert(Executor::execute(state, sub, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(3).low == 10);
    state.registers.write_gpr(1, {0x7FFFFFFF, 0});
    state.registers.write_gpr(2, {1, 0});
    
    // SUB com overflow
    state.registers.write_gpr(1, {0x80000000, 0});
    state.registers.write_gpr(2, {1, 0});

    Instruction sub_overflow{0x00221822};
    
    // SUBU
    state.registers.write_gpr(1, {15, 0});
    state.registers.write_gpr(2, {5, 0});

    Instruction subu{0x00221823};

    assert(
        Executor::execute(state, subu, ram) ==
        ExecutionResult::SUCCESS
    );

    assert(state.registers.read_gpr(3).low == 10);
    assert(
        Executor::execute(state, sub_overflow, ram) ==
        ExecutionResult::UNSUPPORTED_INSTRUCTION
    );
    Instruction add_overflow{0x00221820};
    assert(
        Executor::execute(state, add_overflow, ram) ==
        ExecutionResult::UNSUPPORTED_INSTRUCTION
    );
    state.registers.write_gpr(1, {0xFF, 0});
    Instruction andi{0x3022000F};
    assert(Executor::execute(state, andi, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(2).low == 0x0F);

    // ORI
    Instruction ori{0x342200F0};
    assert(Executor::execute(state, ori, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(2).low == 0xF0);

    // XORI
    Instruction xori{0x382200FF};
    assert(Executor::execute(state, xori, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(2).low == 0xFF);

    // LUI
    Instruction lui{0x3C070001};
    assert(Executor::execute(state, lui, ram) == ExecutionResult::SUCCESS);
    assert(state.registers.read_gpr(7).low == 0x00010000);
    std::cout << "Todos os testes do executor passaram!\n";

    return 0;
}
