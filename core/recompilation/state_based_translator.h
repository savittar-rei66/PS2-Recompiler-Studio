#ifndef PS2_STATE_BASED_TRANSLATOR_H
#define PS2_STATE_BASED_TRANSLATOR_H

#include "register_access.h"
#include "../instruction.h"

namespace ps2::recompilation {

class StateBasedTranslator {
public:
    static bool translate(
        const cpu::Instruction& instruction,
        Arm64Emitter& emitter
    ) {
        const std::uint32_t raw = instruction.raw;

        const auto opcode = (raw >> 26) & 0x3F;
        const auto rs = (raw >> 21) & 0x1F;
        const auto rt = (raw >> 16) & 0x1F;
        const auto rd = (raw >> 11) & 0x1F;
        const auto sa = (raw >> 6) & 0x1F;
        const auto function = raw & 0x3F;

        if (opcode != 0) {
            return translate_immediate(
                raw, emitter);
        }

        constexpr auto source = RegisterLayout::SOURCE;
        constexpr auto target = RegisterLayout::TARGET;
        constexpr auto result = RegisterLayout::RESULT;

        switch (function) {
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x2A:
            case 0x2B: {
                if (sa != 0) {
                    return false;
                }

                if (rd == 0) {
                    return true;
                }

                if (!RegisterAccess::load64(
                        emitter, rs, source) ||
                    !RegisterAccess::load64(
                        emitter, rt, target)) {
                    return false;
                }

                bool ok = false;

                switch (function) {
                    case 0x24:
                        ok = emitter.emit_and_x(
                            result, source, target);
                        break;

                    case 0x25:
                        ok = emitter.emit_orr_x(
                            result, source, target);
                        break;

                    case 0x26:
                        ok = emitter.emit_eor_x(
                            result, source, target);
                        break;

                    case 0x27:
                        ok = emitter.emit_orr_x(
                            result, source, target) &&
                             emitter.emit_mvn_x(
                            result, result);
                        break;

                    case 0x2A:
                        ok = emitter.emit_cmp_x(
                            source, target) &&
                             emitter.emit_cset_lt_w(
                            result);
                        break;

                    case 0x2B:
                        ok = emitter.emit_cmp_x(
                            source, target) &&
                             emitter.emit_cset_lo_w(
                            result);
                        break;
                }

                return ok &&
                    RegisterAccess::store64(
                        emitter, rd, result);
            }

            case 0x21:
            case 0x23: {
                if (sa != 0) {
                    return false;
                }

                if (rd == 0) {
                    return true;
                }

                if (!RegisterAccess::load32(
                        emitter, rs, source) ||
                    !RegisterAccess::load32(
                        emitter, rt, target)) {
                    return false;
                }

                const bool ok = function == 0x21
                    ? emitter.emit_add_w(
                        result, source, target)
                    : emitter.emit_sub_w(
                        result, source, target);

                return ok &&
                    RegisterAccess::store32_signed(
                        emitter, rd, result);
            }

            case 0x00:
            case 0x02:
            case 0x03: {
                if (rs != 0) {
                    return false;
                }

                if (rd == 0) {
                    return true;
                }

                if (!RegisterAccess::load32(
                        emitter, rt, target)) {
                    return false;
                }

                bool ok = false;

                switch (function) {
                    case 0x00:
                        ok = emitter.emit_lsl_w(
                            result, target, sa);
                        break;

                    case 0x02:
                        ok = emitter.emit_lsr_w(
                            result, target, sa);
                        break;

                    case 0x03:
                        ok = emitter.emit_asr_w(
                            result, target, sa);
                        break;
                }

                return ok &&
                    RegisterAccess::store32_signed(
                        emitter, rd, result);
            }

            default:
                return false;
        }
    }
private:
    static bool translate_immediate(
        std::uint32_t raw,
        Arm64Emitter& emitter
    ) {
        const auto opcode = (raw >> 26) & 0x3F;
        const auto rs = (raw >> 21) & 0x1F;
        const auto rt = (raw >> 16) & 0x1F;

        const auto imm =
            static_cast<std::uint16_t>(raw);

        constexpr auto source = RegisterLayout::SOURCE;
        constexpr auto result = RegisterLayout::RESULT;
        constexpr auto temp = RegisterLayout::TEMP;

        switch (opcode) {
            case 0x09:
            case 0x0A:
            case 0x0B:
            case 0x0C:
            case 0x0D:
            case 0x0E:
                break;

            case 0x0F:
                if (rs != 0) {
                    return false;
                }
                break;

            default:
                return false;
        }

        if (rt == 0) {
            return true;
        }

        // LUI
        if (opcode == 0x0F) {
            return emitter.emit_movz_w_shifted(
                       result, imm, 16) &&
                   RegisterAccess::store32_signed(
                       emitter, rt, result);
        }

        // ADDIU
        if (opcode == 0x09) {
            if (!RegisterAccess::load32(
                    emitter, rs, source) ||
                !emitter.emit_movz_w(temp, imm)) {
                return false;
            }

            if ((imm & 0x8000u) != 0) {
                if (!emitter.emit_movk_w(
                        temp, 0xFFFF, 16)) {
                    return false;
                }
            }

            return emitter.emit_add_w(
                       result, source, temp) &&
                   RegisterAccess::store32_signed(
                       emitter, rt, result);
        }

        if (!RegisterAccess::load64(
                emitter, rs, source) ||
            !emitter.emit_movz_w(temp, imm)) {
            return false;
        }

        // SLTI and SLTIU
        if (opcode == 0x0A || opcode == 0x0B) {
            if ((imm & 0x8000u) != 0) {
                if (!emitter.emit_movk_w(
                        temp, 0xFFFF, 16) ||
                    !emitter.emit_sxtw(temp, temp)) {
                    return false;
                }
            }

            if (!emitter.emit_cmp_x(source, temp)) {
                return false;
            }

            const bool ok = opcode == 0x0A
                ? emitter.emit_cset_lt_w(result)
                : emitter.emit_cset_lo_w(result);

            return ok &&
                RegisterAccess::store64(
                    emitter, rt, result);
        }

        // ANDI, ORI and XORI
        bool ok = false;

        switch (opcode) {
            case 0x0C:
                ok = emitter.emit_and_x(
                    result, source, temp);
                break;

            case 0x0D:
                ok = emitter.emit_orr_x(
                    result, source, temp);
                break;

            case 0x0E:
                ok = emitter.emit_eor_x(
                    result, source, temp);
                break;
        }

        return ok &&
            RegisterAccess::store64(
                emitter, rt, result);
    }

};

} // namespace ps2::recompilation

#endif
