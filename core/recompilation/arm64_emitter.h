
#ifndef PS2_RECOMPILER_STUDIO_ARM64_EMITTER_H
#define PS2_RECOMPILER_STUDIO_ARM64_EMITTER_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ps2::recompilation {

class Arm64Emitter {
public:
    bool emit_blr(std::uint8_t rn) {
        if (rn >= 31) {
            return false;
        }

        code.push_back(
            0xD63F0000u |
            (static_cast<std::uint32_t>(rn) << 5));

        return true;
    }

    void emit_save_state_and_lr() {
        // STP X0, X30, [SP, #-16]!
        code.push_back(0xA9BF7BE0u);
    }

    void emit_restore_state_and_lr() {
        // LDP X0, X30, [SP], #16
        code.push_back(0xA8C17BE0u);
    }

    bool emit_mov_x(
        std::uint8_t rd,
        std::uint8_t rm
    ) {
        if (rd >= 31 || rm >= 31) {
            return false;
        }

        code.push_back(
            0xAA0003E0u |
            (static_cast<std::uint32_t>(rm) << 16) |
            rd);

        return true;
    }

    bool emit_mov_w(
        std::uint8_t rd,
        std::uint8_t rm
    ) {
        if (rd >= 31 || rm >= 31) {
            return false;
        }

        code.push_back(
            0x2A0003E0u |
            (static_cast<std::uint32_t>(rm) << 16) |
            rd);

        return true;
    }

private:

public:
    void clear() {
        code.clear();
    }

    std::size_t size() const {
        return code.size();
    }

    const std::vector<std::uint32_t>& instructions() const {
        return code;
    }

    void emit_nop() {
        code.push_back(0xD503201F);
    }

    void emit_ret() {
        code.push_back(0xD65F03C0);
    }

    bool emit_movz_w(std::uint8_t rd, std::uint16_t immediate) {
        return emit_movz_w_shifted(rd, immediate, 0);
    }

    bool emit_movz_w_shifted(
        std::uint8_t rd,
        std::uint16_t immediate,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) ||
            (shift != 0 && shift != 16)) {
            return false;
        }

        const std::uint32_t hw = shift / 16;

        code.push_back(
            0x52800000u |
            (hw << 21) |
            (static_cast<std::uint32_t>(immediate) << 5) |
            rd
        );

        return true;
    }

    bool emit_movk_w(
        std::uint8_t rd,
        std::uint16_t immediate,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) ||
            (shift != 0 && shift != 16)) {
            return false;
        }

        const std::uint32_t hw = shift / 16;

        code.push_back(
            0x72800000u |
            (hw << 21) |
            (static_cast<std::uint32_t>(immediate) << 5) |
            rd
        );

        return true;
    }

    bool emit_add_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x0B000000u, rd, rn, rm);
    }

    bool emit_add_imm_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate,
        bool shift12 = false
    ) {
        return emit_immediate_operation(
            0x11000000u, rd, rn, immediate, shift12
        );
    }

    bool emit_sub_imm_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate,
        bool shift12 = false
    ) {
        return emit_immediate_operation(
            0x51000000u, rd, rn, immediate, shift12
        );
    }

    bool emit_sub_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x4B000000u, rd, rn, rm);
    }

    bool emit_and_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x0A000000u, rd, rn, rm);
    }

    bool emit_orr_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x2A000000u, rd, rn, rm);
    }

    bool emit_eor_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x4A000000u, rd, rn, rm);
    }

    bool emit_lsl_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn) || shift > 31) {
            return false;
        }

        const std::uint32_t immr = (32u - shift) & 31u;
        const std::uint32_t imms = 31u - shift;

        code.push_back(
            0x53000000u |
            (immr << 16) |
            (imms << 10) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    bool emit_lsr_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn) || shift > 31) {
            return false;
        }

        code.push_back(
            0x53007C00u |
            (static_cast<std::uint32_t>(shift) << 16) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    bool emit_asr_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn) || shift > 31) {
            return false;
        }

        code.push_back(
            0x13007C00u |
            (static_cast<std::uint32_t>(shift) << 16) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    bool emit_neg_w(
        std::uint8_t rd,
        std::uint8_t rm
    ) {
        if (!valid_register(rd) ||
            !valid_register(rm)) {
            return false;
        }

        code.push_back(
            0x4B0003E0u |
            (static_cast<std::uint32_t>(rm) << 16) |
            rd
        );

        return true;
    }

    bool emit_cmp_w(
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        if (rn > 31 || rm > 31) {
            return false;
        }

        code.push_back(
            0x6B00001Fu |
            (static_cast<std::uint32_t>(rm) << 16) |
            (static_cast<std::uint32_t>(rn) << 5)
        );

        return true;
    }

    bool emit_cset_lt_w(std::uint8_t rd) {
        if (!valid_register(rd)) {
            return false;
        }

        code.push_back(0x1A9FA7E0u | rd);
        return true;
    }

    bool emit_cset_lo_w(std::uint8_t rd) {
        if (!valid_register(rd)) {
            return false;
        }

        code.push_back(0x1A9F27E0u | rd);
        return true;
    }

    bool emit_ldr_w(
        std::uint8_t rt,
        std::uint8_t rn,
        std::uint32_t offset
    ) {
        return emit_memory_operation(
            0xB9400000u, rt, rn, offset, 4);
    }

    bool emit_ldr_x(
        std::uint8_t rt,
        std::uint8_t rn,
        std::uint32_t offset
    ) {
        return emit_memory_operation(
            0xF9400000u, rt, rn, offset, 8);
    }

    bool emit_str_w(
        std::uint8_t rt,
        std::uint8_t rn,
        std::uint32_t offset
    ) {
        return emit_memory_operation(
            0xB9000000u, rt, rn, offset, 4);
    }

    bool emit_str_x(
        std::uint8_t rt,
        std::uint8_t rn,
        std::uint32_t offset
    ) {
        return emit_memory_operation(
            0xF9000000u, rt, rn, offset, 8);
    }

    bool emit_sxtw(
        std::uint8_t rd,
        std::uint8_t rn
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn)) {
            return false;
        }

        code.push_back(
            0x93407C00u |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    bool emit_and_x(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        return emit_register_operation(
            0x8A000000u, rd, rn, rm);
    }

    bool emit_orr_x(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        return emit_register_operation(
            0xAA000000u, rd, rn, rm);
    }

    bool emit_eor_x(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        return emit_register_operation(
            0xCA000000u, rd, rn, rm);
    }

    bool emit_mvn_x(
        std::uint8_t rd,
        std::uint8_t rm
    ) {
        if (!valid_register(rd) ||
            !valid_register(rm)) {
            return false;
        }

        code.push_back(
            0xAA2003E0u |
            (static_cast<std::uint32_t>(rm) << 16) |
            rd
        );

        return true;
    }

    bool emit_cmp_x(
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        if (!valid_register(rn) ||
            !valid_register(rm)) {
            return false;
        }

        code.push_back(
            0xEB00001Fu |
            (static_cast<std::uint32_t>(rm) << 16) |
            (static_cast<std::uint32_t>(rn) << 5)
        );

        return true;
    }

    // AND Wd, Wn, #logical_immediate
    bool emit_and_imm_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate
    ) {
        return emit_logical_immediate(
            0x12000000u, rd, rn, immediate
        );
    }

    // ORR Wd, Wn, #logical_immediate
    bool emit_orr_imm_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate
    ) {
        return emit_logical_immediate(
            0x32000000u, rd, rn, immediate
        );
    }

    // EOR Wd, Wn, #logical_immediate
    bool emit_eor_imm_w(
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate
    ) {
        return emit_logical_immediate(
            0x52000000u, rd, rn, immediate
        );
    }

private:
    std::vector<std::uint32_t> code;

    bool emit_memory_operation(
        std::uint32_t opcode,
        std::uint8_t rt,
        std::uint8_t rn,
        std::uint32_t offset,
        std::uint32_t scale
    ) {
        if (!valid_register(rt) ||
            !valid_register(rn) ||
            offset % scale != 0 ||
            offset / scale > 4095) {
            return false;
        }

        code.push_back(
            opcode |
            ((offset / scale) << 10) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rt
        );

        return true;
    }



    static constexpr bool valid_register(std::uint8_t reg) {
        return reg < 31;
    }

    bool emit_register_operation(
        std::uint32_t opcode,
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint8_t rm
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn) ||
            !valid_register(rm)) {
            return false;
        }

        code.push_back(
            opcode |
            (static_cast<std::uint32_t>(rm) << 16) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    bool emit_immediate_operation(
        std::uint32_t opcode,
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate,
        bool shift12
    ) {
        if (!valid_register(rd) ||
            !valid_register(rn) ||
            immediate > 4095) {
            return false;
        }

        code.push_back(
            opcode |
            (static_cast<std::uint32_t>(shift12) << 22) |
            (static_cast<std::uint32_t>(immediate) << 10) |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }

    static std::uint32_t rotate_right(
        std::uint32_t value,
        unsigned rotation,
        unsigned width
    ) {
       const std::uint32_t mask =
    width == 32
        ? 0xFFFFFFFFu
        : (std::uint32_t{1} << width) - 1u;

        rotation %= width;
        value &= mask;

        if (rotation == 0) {
            return value;
        }

        return ((value >> rotation) |
                (value << (width - rotation))) & mask;
    }

    static bool encode_logical_immediate(
        std::uint16_t immediate,
        std::uint32_t& encoded
    ) {
        const std::uint32_t value = immediate;

        for (unsigned width = 2; width <= 32; width *= 2) {
            for (unsigned ones = 1; ones < width; ++ones) {
                const std::uint32_t element =
                    (std::uint32_t{1} << ones) - 1u;

                for (unsigned rotation = 0;
                     rotation < width;
                     ++rotation) {

                    const std::uint32_t pattern =
                        rotate_right(element, rotation, width);

                    std::uint32_t expanded = 0;

                    for (unsigned position = 0;
                         position < 32;
                         position += width) {
                        expanded |= pattern << position;
                    }

                    if (expanded == value) {
                        const std::uint32_t imms =
                            ((~(width - 1u) << 1u) |
                             (ones - 1u)) & 0x3Fu;

                        encoded =
                            (rotation << 16) |
                            (imms << 10);

                        return true;
                    }
                }
            }
        }

        return false;
    }

    bool emit_logical_immediate(
        std::uint32_t opcode,
        std::uint8_t rd,
        std::uint8_t rn,
        std::uint16_t immediate
    ) {
        if (!valid_register(rd) || !valid_register(rn)) {
            return false;
        }

        std::uint32_t fields = 0;

        if (!encode_logical_immediate(immediate, fields)) {
            return false;
        }

        code.push_back(
            opcode |
            fields |
            (static_cast<std::uint32_t>(rn) << 5) |
            rd
        );

        return true;
    }
};

} // namespace ps2::recompilation

#endif
