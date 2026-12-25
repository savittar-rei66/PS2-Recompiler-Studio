#include "../../core/cpu/cpu_state.h"

#include <cassert>
#include <cstdint>
#include <iostream>

extern "C" void ps2_native_block(
    ps2::cpu::CpuState* state
);

int main() {
    ps2::cpu::CpuState state{};

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    state.registers.write_gpr(1, {7, 0});
    state.registers.write_gpr(2, {10, 0});
    state.registers.write_gpr(3, {0, marker});

    ps2_native_block(&state);

    assert(state.registers.read_gpr(3).low == 17);
    std::cout << "[OK] Native ADDU: 7 + 10 = 17\n";

    assert(state.registers.read_gpr(3).high == marker);
    std::cout << "[OK] Upper 64 bits preserved\n";

    assert(state.registers.read_gpr(1).low == 7);
    assert(state.registers.read_gpr(2).low == 10);
    std::cout << "[OK] Source registers preserved\n";

    state.registers.write_gpr(1, {0x7FFFFFFF, 0});
    state.registers.write_gpr(2, {1, 0});

    ps2_native_block(&state);

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000000ULL);

    std::cout << "[OK] Native sign extension\n";

    state.registers.write_gpr(1, {0xFFFFFFFF, 0});
    state.registers.write_gpr(2, {1, 0});

    ps2_native_block(&state);

    assert(state.registers.read_gpr(3).low == 0);
    std::cout << "[OK] Native 32-bit wraparound\n";

    assert(state.registers.read_gpr(0).low == 0);
    assert(state.registers.read_gpr(0).high == 0);
    std::cout << "[OK] Zero register preserved\n";

    assert(state.registers.read_gpr(3).high == marker);
    std::cout << "[OK] Upper bits preserved after repeated calls\n";

    std::cout << "\nTodos os testes nativos passaram!\n";

    return 0;
}
