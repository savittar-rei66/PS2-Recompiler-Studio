#ifndef PS2_PROGRAM_AOT_COMPILER_H
#define PS2_PROGRAM_AOT_COMPILER_H

#include "unified_aot_compiler.h"

namespace ps2::recompilation {

class ProgramAotCompiler {
public:
    static bool compile(
        std::uint32_t start_pc,
        const std::vector<std::uint32_t>& instructions,
        std::vector<CompiledAotBlock>& output
    ) {
        BlockMetadata program{};

        if (!BlockMetadata::create(
                start_pc,
                instructions.size(),
                program)) {
            return false;
        }

        std::vector<CompiledAotBlock> blocks;

        std::size_t index = 0;
        std::uint32_t pc = start_pc;

        while (index < instructions.size()) {
            std::vector<std::uint32_t> group;

            MemoryInstruction memory{};

            if (MemoryInstruction::decode(
                    instructions[index], memory)) {

                group.push_back(
                    instructions[index++]);

            } else {
                while (index < instructions.size()) {
                    if (MemoryInstruction::decode(
                            instructions[index], memory)) {
                        break;
                    }

                    group.push_back(
                        instructions[index++]);
                }
            }

            CompiledAotBlock block{};

            const std::string symbol =
                "ps2_program_block_" +
                std::to_string(blocks.size());

            if (!UnifiedAotCompiler::compile(
                    pc, group, symbol, block)) {
                return false;
            }

            pc = block.metadata.end_pc;

            blocks.push_back(std::move(block));
        }

        if (pc != program.end_pc) {
            return false;
        }

        output = std::move(blocks);

        return true;
    }
};

}

#endif
