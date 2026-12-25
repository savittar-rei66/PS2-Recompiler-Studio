#include "../../core/cpu/cpu_state.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using ps2::cpu::CpuState;

extern "C" void ps2_native_block(CpuState*);

int main() {
    CpuState state{};

    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    for (std::size_t i = 1; i < 32; ++i) {
        state.registers.write_gpr(
            i, {0, marker});
    }

    ps2_native_block(&state);

    auto check = [&](std::size_t reg,
                     std::uint64_t expected) {

        const auto value =
            state.registers.read_gpr(reg);

        assert(value.low == expected);

        std::cout << "[OK] Register r"
                  << reg << " = 0x"
                  << std::hex << value.low
                  << std::dec << "\n";
    };

    check(1, 7);
    check(2, 10);
    check(3, 17);
    check(4, 68);
    check(5, 317);
    check(6, 449);
    check(7, 42);
    check(8, 0xFFFFFFFF80000000ULL);
    check(9, 1);

    assert(state.registers.gpr[0].low == 0);
    assert(state.registers.gpr[0].high == 0);

    std::cout << "[OK] Zero register write suppressed\n";

    for (std::size_t i = 1; i < 32; ++i) {
        assert(state.registers.read_gpr(i).high
               == marker);
    }

    std::cout << "[OK] All upper 64-bit values preserved\n";

    for (std::size_t i = 10; i < 32; ++i) {
        assert(state.registers.read_gpr(i).low
               == 0);
    }

    std::cout << "[OK] Unused registers preserved\n";

    ps2_native_block(&state);

    assert(state.registers.read_gpr(6).low == 449);
    assert(state.registers.read_gpr(9).low == 1);

    std::cout << "[OK] Repeated program execution\n";

    std::cout << "\nNative MIPS program passed!\n";

    return 0;
}
