#ifndef PS2_NATIVE_MEMORY_H
#define PS2_NATIVE_MEMORY_H

#include "../memory/ram.h"
#include <cstdint>

namespace ps2::recompilation {

enum class MemoryOperation {
    LB,
    LBU,
    LH,
    LHU,
    LW,
    SB,
    SH,
    SW
};

class NativeMemory {
public:
    static constexpr std::uint32_t effective_address(
        std::uint64_t base,
        std::uint16_t immediate
    ) {
        const std::uint32_t offset =
            (immediate & 0x8000u)
                ? (0xFFFF0000u | immediate)
                : immediate;

        return static_cast<std::uint32_t>(base)
               + offset;
    }

    static bool load(
        const memory::MainRam& ram,
        MemoryOperation operation,
        std::uint32_t address,
        std::uint64_t& result
    ) {
        std::uint8_t byte = 0;
        std::uint16_t half = 0;
        std::uint32_t word = 0;

        switch (operation) {
            case MemoryOperation::LB:
                if (!ram.read8(address, byte))
                    return false;

                result = sign_extend(byte, 8);
                return true;

            case MemoryOperation::LBU:
                if (!ram.read8(address, byte))
                    return false;

                result = byte;
                return true;

            case MemoryOperation::LH:
                if (!ram.read16(address, half))
                    return false;

                result = sign_extend(half, 16);
                return true;

            case MemoryOperation::LHU:
                if (!ram.read16(address, half))
                    return false;

                result = half;
                return true;

            case MemoryOperation::LW:
                if (!ram.read32(address, word))
                    return false;

                result = sign_extend(word, 32);
                return true;

            default:
                return false;
        }
    }

    static bool store(
        memory::MainRam& ram,
        MemoryOperation operation,
        std::uint32_t address,
        std::uint64_t value
    ) {
        switch (operation) {
            case MemoryOperation::SB:
                return ram.write8(
                    address,
                    static_cast<std::uint8_t>(value));

            case MemoryOperation::SH:
                return ram.write16(
                    address,
                    static_cast<std::uint16_t>(value));

            case MemoryOperation::SW:
                return ram.write32(
                    address,
                    static_cast<std::uint32_t>(value));

            default:
                return false;
        }
    }

private:
    static constexpr std::uint64_t sign_extend(
        std::uint64_t value,
        unsigned bits
    ) {
        const std::uint64_t sign =
            std::uint64_t{1} << (bits - 1);

        return (value ^ sign) - sign;
    }
};

} // namespace ps2::recompilation

#endif
