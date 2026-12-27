#ifndef PS2_MEMORY_INSTRUCTION_H
#define PS2_MEMORY_INSTRUCTION_H

#include "native_memory.h"

namespace ps2::recompilation {

struct MemoryInstruction {
    MemoryOperation operation = MemoryOperation::LB;

    std::uint8_t rs = 0;
    std::uint8_t rt = 0;
    std::uint16_t immediate = 0;

    static bool decode(
        std::uint32_t raw,
        MemoryInstruction& output
    ) {
        MemoryInstruction result{};

        switch ((raw >> 26) & 0x3F) {
            case 0x20:
                result.operation = MemoryOperation::LB;
                break;

            case 0x24:
                result.operation = MemoryOperation::LBU;
                break;

            case 0x21:
                result.operation = MemoryOperation::LH;
                break;

            case 0x25:
                result.operation = MemoryOperation::LHU;
                break;

            case 0x23:
                result.operation = MemoryOperation::LW;
                break;

            case 0x28:
                result.operation = MemoryOperation::SB;
                break;

            case 0x29:
                result.operation = MemoryOperation::SH;
                break;

            case 0x2B:
                result.operation = MemoryOperation::SW;
                break;

            default:
                return false;
        }

        result.rs = (raw >> 21) & 31;
        result.rt = (raw >> 16) & 31;

        result.immediate =
            static_cast<std::uint16_t>(raw);

        output = result;

        return true;
    }
};

}

#endif
