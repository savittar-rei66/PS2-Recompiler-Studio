
#ifndef PS2_RECOMPILER_STUDIO_ARM64_EMITTER_H
#define PS2_RECOMPILER_STUDIO_ARM64_EMITTER_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ps2::recompilation {

class Arm64Emitter {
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

    // MOVZ Wd, #imm16
    bool emit_movz_w(std::uint8_t rd, std::uint16_t immediate) {
        return emit_movz_w_shifted(rd, immediate, 0);
    }

    // MOVZ Wd, #imm16, LSL #shift
    bool emit_movz_w_shifted(
        std::uint8_t rd,
        std::uint16_t immediate,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) || (shift != 0 && shift != 16)) {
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

    // MOVK Wd, #imm16, LSL #shift
    bool emit_movk_w(
        std::uint8_t rd,
        std::uint16_t immediate,
        std::uint8_t shift
    ) {
        if (!valid_register(rd) || (shift != 0 && shift != 16)) {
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

    // ADD Wd, Wn, Wm
    bool emit_add_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x0B000000u, rd, rn, rm);
    }

    // ADD Wd, Wn, #imm12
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

    // SUB Wd, Wn, #imm12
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

    // SUB Wd, Wn, Wm
    bool emit_sub_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x4B000000u, rd, rn, rm);
    }

    // AND Wd, Wn, Wm
    bool emit_and_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x0A000000u, rd, rn, rm);
    }

    // ORR Wd, Wn, Wm
    bool emit_orr_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x2A000000u, rd, rn, rm);
    }

    // EOR Wd, Wn, Wm
    bool emit_eor_w(std::uint8_t rd, std::uint8_t rn, std::uint8_t rm) {
        return emit_register_operation(0x4A000000u, rd, rn, rm);
    }

private:
    std::vector<std::uint32_t> code;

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
};

} // namespace ps2::recompilation

#endif
