#ifndef PS2_BRANCH_AOT_COMPILER_H
#define PS2_BRANCH_AOT_COMPILER_H

#include "branch_instruction.h"
#include "block_metadata.h"
#include "state_based_translator.h"
#include "register_access.h"

#include <cstddef>
#include <iomanip>
#include <sstream>
#include <string>

namespace ps2::recompilation {

class BranchAotCompiler {
public:
    static bool compile(
        std::uint32_t pc,
        std::uint32_t raw,
        std::uint32_t delay_raw,
        const std::string& symbol,
        std::ostream& output,
        BlockMetadata& metadata
    ) {
        BranchInstruction branch{};
        BlockMetadata result{};

        if (!BranchInstruction::decode(raw, branch) ||
            !BlockMetadata::create(pc, 2, result)) {
            return false;
        }

        if (symbol.empty() ||
            symbol.find_first_not_of(
                "abcdefghijklmnopqrstuvwxyz"
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                "0123456789_") != std::string::npos ||
            (symbol.front() >= '0' &&
             symbol.front() <= '9')) {
            return false;
        }

        Arm64Emitter comparison;

        if (!RegisterAccess::load64(
                comparison, branch.rs, 9) ||
            !RegisterAccess::load64(
                comparison, branch.rt, 10)) {
            return false;
        }

        Arm64Emitter delay;

        cpu::Instruction instruction{};
        instruction.raw = delay_raw;

        if (!StateBasedTranslator::translate(
                instruction, delay)) {
            return false;
        }

        std::ostringstream assembly;

        assembly
            << ".text\n"
            << ".p2align 2\n"
            << ".global " << symbol << "\n"
            << ".type " << symbol << ", %function\n"
            << symbol << ":\n";

        auto emit_words = [&](const Arm64Emitter& emitter) {
            for (auto word : emitter.instructions()) {
                assembly
                    << ".inst 0x"
                    << std::hex
                    << std::setw(8)
                    << std::setfill('0')
                    << word
                    << std::dec << "\n";
            }
        };

        auto emit_address = [&](unsigned reg,
                                std::uint32_t address) {
            assembly
                << "movz w" << reg
                << ", #" << (address & 0xFFFFu)
                << "\n"
                << "movk w" << reg
                << ", #" << (address >> 16)
                << ", lsl #16\n";
        };

        emit_words(comparison);

        emit_address(14, branch.target(pc));
        emit_address(15, branch.fallthrough(pc));

        assembly
            << "cmp x9, x10\n"
            << "csel w13, w14, w15, "
            << (branch.operation == BranchOperation::BEQ
                ? "eq" : "ne")
            << "\n";

        // Execute the delay slot after selecting the PC.
        emit_words(delay);

        constexpr std::size_t pc_offset =
            offsetof(cpu::CpuState, registers) +
            offsetof(cpu::CpuRegisters, pc);

        assembly
            << "str w13, [x0, #"
            << pc_offset << "]\n"
            << "ret\n"
            << ".size " << symbol
            << ", .-" << symbol << "\n"
            << ".section .note.GNU-stack,\"\",%progbits\n";

        output << assembly.str();

        if (!output.good()) {
            return false;
        }

        result.arm64_count =
            comparison.size() + delay.size() + 8;

        result.dynamic_pc = true;

        metadata = result;

        return true;
    }
};

}

#endif
