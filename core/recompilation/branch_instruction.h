#ifndef PS2_BRANCH_INSTRUCTION_H
#define PS2_BRANCH_INSTRUCTION_H

#include <cstdint>

namespace ps2::recompilation {

enum class BranchOperation {
    BEQ,
    BNE
};

struct BranchInstruction {
    BranchOperation operation =
        BranchOperation::BEQ;

    std::uint8_t rs = 0;
    std::uint8_t rt = 0;
    std::uint16_t immediate = 0;

    static bool decode(
        std::uint32_t raw,
        BranchInstruction& output
    ) {
        BranchInstruction result{};

        switch ((raw >> 26) & 0x3F) {
            case 0x04:
                result.operation =
                    BranchOperation::BEQ;
                break;

            case 0x05:
                result.operation =
                    BranchOperation::BNE;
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

    constexpr std::uint32_t target(
        std::uint32_t pc
    ) const {
        const std::uint32_t offset =
            (immediate & 0x8000u)
                ? (0xFFFF0000u | immediate)
                : immediate;

        return pc + 4u + offset * 4u;
    }

    constexpr std::uint32_t fallthrough(
        std::uint32_t pc
    ) const {
        return pc + 8u;
    }

    constexpr bool taken(
        std::uint64_t source,
        std::uint64_t target_value
    ) const {
        return operation == BranchOperation::BEQ
            ? source == target_value
            : source != target_value;
    }
};

}

#endif
