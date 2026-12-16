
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
        if (instruction.opcode() != 0 ||
            instruction.shift_amount() != 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        const std::uint8_t rs = instruction.rs();
        const std::uint8_t rt = instruction.rt();
        const std::uint8_t rd = instruction.rd();

        const std::uint8_t function = instruction.function();

        switch (function) {
            case 0x21: // ADDU
            case 0x23: // SUBU
            case 0x24: // AND
            case 0x25: // OR
            case 0x26: // XOR:
                break;

            default:
                return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        if (rd == 0) {
            emitter.emit_nop();
            return TranslationResult::SUCCESS;
        }

        if (rs == 0 || rt == 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        const std::uint8_t arm_rd = rd - 1;
        const std::uint8_t arm_rs = rs - 1;
        const std::uint8_t arm_rt = rt - 1;

        bool emitted = false;

        switch (function) {
            case 0x21:
                emitted = emitter.emit_add_w(
                    arm_rd, arm_rs, arm_rt
                );
                break;

            case 0x23:
                emitted = emitter.emit_sub_w(
                    arm_rd, arm_rs, arm_rt
                );
                break;

            case 0x24:
                emitted = emitter.emit_and_w(
                    arm_rd, arm_rs, arm_rt
                );
                break;

            case 0x25:
                emitted = emitter.emit_orr_w(
                    arm_rd, arm_rs, arm_rt
                );
                break;

            case 0x26:
                emitted = emitter.emit_eor_w(
                    arm_rd, arm_rs, arm_rt
                );
                break;
        }

        return emitted
            ? TranslationResult::SUCCESS
            : TranslationResult::INVALID_REGISTER;
    }
};

} // namespace ps2::recompilation

#endif
