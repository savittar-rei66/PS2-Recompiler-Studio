#ifndef PS2_BLOCK_COMPILER_H
#define PS2_BLOCK_COMPILER_H

#include "state_based_translator.h"

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace ps2::recompilation {

enum class BlockStatus {
    SUCCESS,
    EMPTY_BLOCK,
    UNSUPPORTED_INSTRUCTION
};

struct BlockResult {
    BlockStatus status;
    std::size_t translated_count;
    std::size_t arm64_count;

    bool success() const {
        return status == BlockStatus::SUCCESS;
    }
};

class BlockCompiler {
public:
    static BlockResult compile(
        const std::vector<std::uint32_t>& instructions,
        Arm64Emitter& output
    ) {
        if (instructions.empty()) {
            return {
                BlockStatus::EMPTY_BLOCK, 0, 0
            };
        }

        Arm64Emitter temporary;

        for (std::size_t i = 0;
             i < instructions.size(); ++i) {

            cpu::Instruction instruction{};
            instruction.raw = instructions[i];

            if (!StateBasedTranslator::translate(
                    instruction, temporary)) {

                return {
                    BlockStatus::UNSUPPORTED_INSTRUCTION,
                    i,
                    0
                };
            }
        }

        temporary.emit_ret();

        const auto count = temporary.size();

        output = std::move(temporary);

        return {
            BlockStatus::SUCCESS,
            instructions.size(),
            count
        };
    }
};

} // namespace ps2::recompilation

#endif
