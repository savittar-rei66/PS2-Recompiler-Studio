#ifndef PS2_REGISTER_ACCESS_H
#define PS2_REGISTER_ACCESS_H

#include "register_layout.h"
#include "arm64_emitter.h"

namespace ps2::recompilation {

class RegisterAccess {
public:
    static constexpr bool valid_temp(
        std::uint8_t reg
    ) {
        return reg == RegisterLayout::SOURCE ||
               reg == RegisterLayout::TARGET ||
               reg == RegisterLayout::RESULT ||
               reg == RegisterLayout::TEMP;
    }

    static bool load32(
        Arm64Emitter& emitter,
        std::size_t mips,
        std::uint8_t arm
    ) {
        if (!RegisterLayout::valid_gpr(mips) ||
            !valid_temp(arm)) {
            return false;
        }

        if (mips == 0) {
            return emitter.emit_movz_w(arm, 0);
        }

        return emitter.emit_ldr_w(
            arm,
            RegisterLayout::STATE,
            RegisterLayout::low_offset(mips)
        );
    }

    static bool load64(
        Arm64Emitter& emitter,
        std::size_t mips,
        std::uint8_t arm
    ) {
        if (!RegisterLayout::valid_gpr(mips) ||
            !valid_temp(arm)) {
            return false;
        }

        if (mips == 0) {
            return emitter.emit_movz_w(arm, 0);
        }

        return emitter.emit_ldr_x(
            arm,
            RegisterLayout::STATE,
            RegisterLayout::low_offset(mips)
        );
    }

    static bool store64(
        Arm64Emitter& emitter,
        std::size_t mips,
        std::uint8_t arm
    ) {
        if (!RegisterLayout::valid_gpr(mips) ||
            !valid_temp(arm)) {
            return false;
        }

        if (mips == 0) {
            return true;
        }

        return emitter.emit_str_x(
            arm,
            RegisterLayout::STATE,
            RegisterLayout::low_offset(mips)
        );
    }

    static bool store32_signed(
        Arm64Emitter& emitter,
        std::size_t mips,
        std::uint8_t arm
    ) {
        if (!RegisterLayout::valid_gpr(mips) ||
            !valid_temp(arm)) {
            return false;
        }

        if (mips == 0) {
            return true;
        }

        if (!emitter.emit_sxtw(arm, arm)) {
            return false;
        }

        return store64(emitter, mips, arm);
    }
};

} // namespace ps2::recompilation

#endif
