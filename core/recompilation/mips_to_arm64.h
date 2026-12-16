
#ifndef PS2_RECOMPILER_STUDIO_MIPS_TO_ARM64_H
#define PS2_RECOMPILER_STUDIO_MIPS_TO_ARM64_H

#include <cstdint>

#include "../instruction.h"
#include "arm64_emitter.h"

namespace ps2::recompilation {

enum class TranslationResult {
    SUCCESS,
    UNSUPPORTED_INSTRUCTION,
    INVALID_REGISTER
};

class MipsToArm64Translator {
public:
    static TranslationResult translate(
        const cpu::Instruction& instruction,
        Arm64Emitter& emitter
    ) {
        // Only SPECIAL-format instructions are supported.
        if (instruction.opcode() != 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        if (instruction.shift_amount() != 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        const std::uint8_t rs = instruction.rs();
        const std::uint8_t rt = instruction.rt();
        const std::uint8_t rd = instruction.rd();

        // Writing to MIPS register zero has no effect.
        if (rd == 0) {
            emitter.emit_nop();
            return TranslationResult::SUCCESS;
        }

        // Register zero as a source is not implemented yet.
        if (rs == 0 || rt == 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        // Map MIPS registers 1-31 to ARM64 registers 0-30.
        const std::uint8_t arm_rd = rd - 1;
        const std::uint8_t arm_rs = rs - 1;
        const std::uint8_t arm_rt = rt - 1;

        switch (instruction.function()) {
            case 0x21: // ADDU
                return emitter.emit_add_w(
                    arm_rd, arm_rs, arm_rt
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;

            case 0x23: // SUBU
                return emitter.emit_sub_w(
                    arm_rd, arm_rs, arm_rt
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;

            case 0x24: // AND
                return emitter.emit_and_w(
                    arm_rd, arm_rs, arm_rt
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;

            case 0x25: // OR
                return emitter.emit_orr_w(
                    arm_rd, arm_rs, arm_rt
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;

            case 0x26: // XOR
                return emitter.emit_eor_w(
                    arm_rd, arm_rs, arm_rt
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;

            default:
                return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }
    }
};

} // namespace ps2::recompilation

#endif
