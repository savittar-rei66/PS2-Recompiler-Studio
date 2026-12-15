#ifndef PS2_RECOMPILER_STUDIO_CPU_DECODER_H
#define PS2_RECOMPILER_STUDIO_CPU_DECODER_H

#include "../instruction.h"

namespace ps2::cpu {

enum class InstructionFormat {
    SPECIAL,
    JUMP,
    IMMEDIATE
};

// Identifica o formato básico da instrução MIPS.
constexpr InstructionFormat decode_format(const Instruction& instruction) {
    const auto op = instruction.opcode();

    if (op == 0) {
        return InstructionFormat::SPECIAL;
    }

    if (op == 2 || op == 3) {
        return InstructionFormat::JUMP;
    }

    return InstructionFormat::IMMEDIATE;
}

} // namespace ps2::cpu

#endif
