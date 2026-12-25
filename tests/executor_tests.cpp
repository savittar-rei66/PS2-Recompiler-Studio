#include "../core/cpu/executor.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace ps2::cpu;

int main() {
    CpuState state{};
    ps2::memory::MainRam ram{};

    auto test = [&](const char* name,
                    std::uint32_t instruction,
                    std::uint32_t source,
                    std::uint32_t target,
                    std::uint32_t expected,
                    ExecutionResult expected_status =
                        ExecutionResult::SUCCESS) {

        state.registers.write_gpr(1, {source, 0});
        state.registers.write_gpr(2, {target, 0});
        state.registers.write_gpr(3, {0x12345678, 0});

        Instruction inst{instruction};

        assert(
            Executor::execute(state, inst, ram)
            == expected_status
        );

        assert(state.registers.read_gpr(3).low == expected);

        std::cout << "[OK] " << name << "\n";
    };

    const auto overflow =
        ExecutionResult::UNSUPPORTED_INSTRUCTION;

    // Arithmetic
    test("ADD", 0x00221820, 10, 5, 15);
    test("ADDU", 0x00221821, 10, 5, 15);
    test("SUB", 0x00221822, 15, 5, 10);
    test("SUBU", 0x00221823, 15, 5, 10);

    // Overflow
    test("ADD positive overflow",
         0x00221820, 0x7FFFFFFF, 1,
         0x12345678, overflow);

    test("ADD negative overflow",
         0x00221820, 0x80000000, 0xFFFFFFFF,
         0x12345678, overflow);

    test("SUB negative overflow",
         0x00221822, 0x80000000, 1,
         0x12345678, overflow);

    test("SUB positive overflow",
         0x00221822, 0x7FFFFFFF, 0xFFFFFFFF,
         0x12345678, overflow);

    // Unsigned wraparound
    test("ADDU wraparound",
         0x00221821, 0xFFFFFFFF, 1, 0);

    test("SUBU wraparound",
         0x00221823, 0, 1, 0xFFFFFFFF);

    // Immediate arithmetic
    test("ADDI", 0x20230007, 10, 0, 17);
    test("ADDIU", 0x24230007, 10, 0, 17);

    test("ADDI overflow",
         0x20230001, 0x7FFFFFFF, 0,
         0x12345678, overflow);

    test("ADDIU wraparound",
         0x24230001, 0xFFFFFFFF, 0, 0);

    // Logical instructions
    test("AND", 0x00221824, 10, 5, 0);
    test("OR", 0x00221825, 10, 5, 15);
    test("XOR", 0x00221826, 10, 5, 15);

    // Immediate logical instructions
    test("ANDI", 0x3023000F, 0xFF, 0, 0x0F);
    test("ORI", 0x342300F0, 0x0F, 0, 0xFF);
    test("XORI", 0x382300FF, 0xFF, 0, 0);

    // Load upper immediate
    test("LUI", 0x3C030001, 0, 0, 0x00010000);

    std::cout << "\nTodos os testes do executor passaram!\n";

    return 0;
}
