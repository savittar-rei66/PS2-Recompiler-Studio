
#ifndef PS2_RECOMPILER_STUDIO_CPU_INSTRUCTION_H
#define PS2_RECOMPILER_STUDIO_CPU_INSTRUCTION_H

#include <cstdint>

namespace ps2::cpu {

// Represents one 32-bit instruction from the Emotion Engine.
struct Instruction {
    std::uint32_t raw = 0;

    constexpr std::uint8_t opcode() const {
        return (raw >> 26) & 0x3F;
    }

    constexpr std::uint8_t rs() const {
        return (raw >> 21) & 0x1F;
    }

    constexpr std::uint8_t rt() const {
        return (raw >> 16) & 0x1F;
    }

    constexpr std::uint8_t rd() const {
        return (raw >> 11) & 0x1F;
    }

    constexpr std::uint8_t shift_amount() const {
        return (raw >> 6) & 0x1F;
    }

    constexpr std::uint8_t function() const {
        return raw & 0x3F;
    }

    constexpr std::uint16_t immediate() const {
        return raw & 0xFFFF;
    }

    constexpr std::uint32_t target() const {
        return raw & 0x03FFFFFF;
    }
};

} // namespace ps2::cpu

#endif
