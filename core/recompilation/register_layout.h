#ifndef PS2_REGISTER_LAYOUT_H
#define PS2_REGISTER_LAYOUT_H

#include <cstddef>
#include <cstdint>
#include "../cpu/cpu_state.h"

namespace ps2::recompilation {

class RegisterLayout {
public:
    static constexpr std::uint8_t STATE = 0;

    static constexpr std::uint8_t SOURCE = 9;
    static constexpr std::uint8_t TARGET = 10;
    static constexpr std::uint8_t RESULT = 11;
    static constexpr std::uint8_t TEMP = 12;

    static constexpr std::uint8_t ZERO = 31;

    static constexpr std::size_t GPR_COUNT = 32;

    static constexpr std::size_t REGISTER_SIZE =
        sizeof(cpu::Register128);

    static constexpr bool valid_gpr(std::size_t index) {
        return index < GPR_COUNT;
    }

    static constexpr std::size_t low_offset(
        std::size_t index
    ) {
        return offsetof(cpu::CpuState, registers) +
               offsetof(cpu::CpuRegisters, gpr) +
               index * REGISTER_SIZE +
               offsetof(cpu::Register128, low);
    }

    static constexpr std::size_t high_offset(
        std::size_t index
    ) {
        return offsetof(cpu::CpuState, registers) +
               offsetof(cpu::CpuRegisters, gpr) +
               index * REGISTER_SIZE +
               offsetof(cpu::Register128, high);
    }
};

} // namespace ps2::recompilation

#endif
