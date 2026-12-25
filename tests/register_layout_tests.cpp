#include "../core/recompilation/register_layout.h"

#include <cassert>
#include <iostream>
#include <type_traits>

using namespace ps2::recompilation;

int main() {
    static_assert(
        std::is_standard_layout_v<ps2::cpu::CpuState>
    );

    static_assert(
        std::is_standard_layout_v<ps2::cpu::CpuRegisters>
    );

    static_assert(
        std::is_standard_layout_v<ps2::cpu::Register128>
    );

    ps2::cpu::CpuState state{};

    assert(RegisterLayout::REGISTER_SIZE == 16);
    std::cout << "[OK] 128-bit register size\n";

    assert(RegisterLayout::GPR_COUNT == 32);
    std::cout << "[OK] Register count\n";

    assert(RegisterLayout::valid_gpr(0));
    assert(RegisterLayout::valid_gpr(31));
    assert(!RegisterLayout::valid_gpr(32));
    std::cout << "[OK] Register validation\n";

    const auto base =
        reinterpret_cast<std::uintptr_t>(&state);

    for (std::size_t i = 0; i < 32; ++i) {
        const auto low =
            reinterpret_cast<std::uintptr_t>(
                &state.registers.gpr[i].low
            ) - base;

        const auto high =
            reinterpret_cast<std::uintptr_t>(
                &state.registers.gpr[i].high
            ) - base;

        assert(RegisterLayout::low_offset(i) == low);
        assert(RegisterLayout::high_offset(i) == high);
    }

    std::cout << "[OK] All 32 low offsets\n";
    std::cout << "[OK] All 32 high offsets\n";

    assert(RegisterLayout::STATE == 0);
    assert(RegisterLayout::SOURCE == 9);
    assert(RegisterLayout::TARGET == 10);
    assert(RegisterLayout::RESULT == 11);
    assert(RegisterLayout::TEMP == 12);
    assert(RegisterLayout::ZERO == 31);

    std::cout << "[OK] ARM64 register allocation\n";

    std::cout << "\nTodos os testes de layout passaram!\n";

    return 0;
}
