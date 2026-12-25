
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
        const std::uint8_t opcode = instruction.opcode();
        const std::uint8_t rs = instruction.rs();
        const std::uint8_t rt = instruction.rt();

        if (opcode == 0) {
            return translate_special(instruction, emitter);
        }

        // ADDIU
        if (opcode == 0x09) {
            if (rt == 0) {
                emitter.emit_nop();
                return TranslationResult::SUCCESS;
            }

            const std::uint16_t raw = instruction.immediate();
            const std::int32_t immediate =
                (raw & 0x8000u)
                    ? static_cast<std::int32_t>(raw) - 0x10000
                    : static_cast<std::int32_t>(raw);

            const std::uint8_t arm_rt = rt - 1;

            if (rs == 0) {
                const std::uint32_t value =
                    static_cast<std::uint32_t>(immediate);

                if (!emitter.emit_movz_w(
                        arm_rt,
                        static_cast<std::uint16_t>(value))) {
                    return TranslationResult::INVALID_REGISTER;
                }

                const std::uint16_t high =
                    static_cast<std::uint16_t>(value >> 16);

                if (high != 0 &&
                    !emitter.emit_movk_w(arm_rt, high, 16)) {
                    return TranslationResult::INVALID_REGISTER;
                }

                return TranslationResult::SUCCESS;
            }

            const std::uint8_t arm_rs = rs - 1;

            if (immediate == 0) {
                return emitter.emit_add_imm_w(
                    arm_rt, arm_rs, 0
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;
            }

            const bool negative = immediate < 0;
            const std::uint32_t magnitude =
                negative
                    ? static_cast<std::uint32_t>(-immediate)
                    : static_cast<std::uint32_t>(immediate);

            const std::uint16_t high =
                static_cast<std::uint16_t>(magnitude >> 12);

            const std::uint16_t low =
                static_cast<std::uint16_t>(magnitude & 0xFFFu);

            if (high != 0) {
                const bool ok = negative
                    ? emitter.emit_sub_imm_w(
                        arm_rt, arm_rs, high, true)
                    : emitter.emit_add_imm_w(
                        arm_rt, arm_rs, high, true);

                if (!ok) {
                    return TranslationResult::INVALID_REGISTER;
                }
            }

            if (low != 0) {
                const std::uint8_t source =
                    high != 0 ? arm_rt : arm_rs;

                const bool ok = negative
                    ? emitter.emit_sub_imm_w(
                        arm_rt, source, low)
                    : emitter.emit_add_imm_w(
                        arm_rt, source, low);

                if (!ok) {
                    return TranslationResult::INVALID_REGISTER;
                }
            }

            return TranslationResult::SUCCESS;
        }

        // ANDI, ORI and XORI
        if (opcode == 0x0C ||
            opcode == 0x0D ||
            opcode == 0x0E) {

            if (rt == 0) {
                emitter.emit_nop();
                return TranslationResult::SUCCESS;
            }

            const std::uint16_t immediate =
                instruction.immediate();

            const std::uint8_t arm_rt = rt - 1;

            // Source is MIPS $zero.
            if (rs == 0) {
                if (opcode == 0x0C) {
                    return emitter.emit_movz_w(arm_rt, 0)
                        ? TranslationResult::SUCCESS
                        : TranslationResult::INVALID_REGISTER;
                }

                return emitter.emit_movz_w(arm_rt, immediate)
                    ? TranslationResult::SUCCESS
                    : TranslationResult::INVALID_REGISTER;
            }

            const std::uint8_t arm_rs = rs - 1;

            // Zero immediate special cases.
            if (immediate == 0) {
                if (opcode == 0x0C) {
                    return emitter.emit_movz_w(arm_rt, 0)
                        ? TranslationResult::SUCCESS
                        : TranslationResult::INVALID_REGISTER;
                }

                return emitter.emit_add_imm_w(
                    arm_rt, arm_rs, 0
                ) ? TranslationResult::SUCCESS
                  : TranslationResult::INVALID_REGISTER;
            }

            bool emitted = false;

            if (opcode == 0x0C) {
                emitted = emitter.emit_and_imm_w(
                    arm_rt, arm_rs, immediate);
            } else if (opcode == 0x0D) {
                emitted = emitter.emit_orr_imm_w(
                    arm_rt, arm_rs, immediate);
            } else {
                emitted = emitter.emit_eor_imm_w(
                    arm_rt, arm_rs, immediate);
            }

            return emitted
                ? TranslationResult::SUCCESS
                : TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        // LUI
        if (opcode == 0x0F) {
            if (rt == 0) {
                emitter.emit_nop();
                return TranslationResult::SUCCESS;
            }

            return emitter.emit_movz_w_shifted(
                rt - 1,
                instruction.immediate(),
                16
            ) ? TranslationResult::SUCCESS
              : TranslationResult::INVALID_REGISTER;
        }

        return TranslationResult::UNSUPPORTED_INSTRUCTION;
    }

private:
    static TranslationResult translate_special(
        const cpu::Instruction& instruction,
        Arm64Emitter& emitter
    ) {


        const std::uint8_t rs = instruction.rs();
        const std::uint8_t rt = instruction.rt();
        const std::uint8_t rd = instruction.rd();
        const std::uint8_t function = instruction.function();

        if (function == 0x00 ||
            function == 0x02 ||
            function == 0x03) {

            if (rs != 0) {
                return TranslationResult::UNSUPPORTED_INSTRUCTION;
            }

            if (rd == 0) {
                emitter.emit_nop();
                return TranslationResult::SUCCESS;
            }

            const std::uint8_t dest = rd - 1;
            const std::uint8_t shift = instruction.shift_amount();

            if (rt == 0) {
                return emitter.emit_movz_w(dest, 0)
                    ? TranslationResult::SUCCESS
                    : TranslationResult::INVALID_REGISTER;
            }

            const std::uint8_t source = rt - 1;

            bool ok = false;

            if (function == 0x00) {
                ok = emitter.emit_lsl_w(dest, source, shift);
            } else if (function == 0x02) {
                ok = emitter.emit_lsr_w(dest, source, shift);
            } else {
                ok = emitter.emit_asr_w(dest, source, shift);
            }

            return ok
                ? TranslationResult::SUCCESS
                : TranslationResult::INVALID_REGISTER;
        }

        if (instruction.shift_amount() != 0) {
            return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        // SLT and SLTU
        if (function == 0x2A || function == 0x2B) {
            if (rd == 0) {
                emitter.emit_nop();
                return TranslationResult::SUCCESS;
            }

            const std::uint8_t dest = rd - 1;
            const std::uint8_t lhs = rs == 0 ? 31 : rs - 1;
            const std::uint8_t rhs = rt == 0 ? 31 : rt - 1;

            if (!emitter.emit_cmp_w(lhs, rhs)) {
                return TranslationResult::INVALID_REGISTER;
            }

            const bool ok = function == 0x2A
                ? emitter.emit_cset_lt_w(dest)
                : emitter.emit_cset_lo_w(dest);

            return ok
                ? TranslationResult::SUCCESS
                : TranslationResult::INVALID_REGISTER;
        }

        switch (function) {
            case 0x21:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
                break;

            default:
                return TranslationResult::UNSUPPORTED_INSTRUCTION;
        }

        if (rd == 0) {
            emitter.emit_nop();
            return TranslationResult::SUCCESS;
        }

        if (rs == 0 || rt == 0) {
            const std::uint8_t dest = rd - 1;
            bool ok = false;

            if ((rs == 0 && rt == 0) || function == 0x24) {
                ok = emitter.emit_movz_w(dest, 0);
            } else if (function == 0x23 && rs == 0) {
                ok = emitter.emit_neg_w(dest, rt - 1);
            } else {
                const std::uint8_t source =
                    rs == 0 ? rt - 1 : rs - 1;

                ok = emitter.emit_add_imm_w(dest, source, 0);
            }

            return ok
                ? TranslationResult::SUCCESS
                : TranslationResult::INVALID_REGISTER;
        }

        const std::uint8_t arm_rd = rd - 1;
        const std::uint8_t arm_rs = rs - 1;
        const std::uint8_t arm_rt = rt - 1;

        bool emitted = false;

        switch (function) {
            case 0x21:
                emitted = emitter.emit_add_w(
                    arm_rd, arm_rs, arm_rt);
                break;

            case 0x23:
                emitted = emitter.emit_sub_w(
                    arm_rd, arm_rs, arm_rt);
                break;

            case 0x24:
                emitted = emitter.emit_and_w(
                    arm_rd, arm_rs, arm_rt);
                break;

            case 0x25:
                emitted = emitter.emit_orr_w(
                    arm_rd, arm_rs, arm_rt);
                break;

            case 0x26:
                emitted = emitter.emit_eor_w(
                    arm_rd, arm_rs, arm_rt);
                break;
        }

        return emitted
            ? TranslationResult::SUCCESS
            : TranslationResult::INVALID_REGISTER;
    }
};

} // namespace ps2::recompilation

#endif
