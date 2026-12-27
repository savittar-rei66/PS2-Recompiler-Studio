#ifndef PS2_PROGRAM_AOT_COMPILER_H
#define PS2_PROGRAM_AOT_COMPILER_H

#include "unified_aot_compiler.h"
#include "control_flow_analyzer.h"

namespace ps2::recompilation {

class ProgramAotCompiler {
public:
    static bool compile(
        std::uint32_t start_pc,
        const std::vector<std::uint32_t>& instructions,
        std::vector<CompiledAotBlock>& output
    ) {
        ControlFlowAnalysis analysis{};

        if (!ControlFlowAnalyzer::analyze(
                start_pc,
                instructions,
                analysis)) {
            return false;
        }

        std::vector<CompiledAotBlock> blocks;

        blocks.reserve(analysis.blocks.size());

        for (const auto& flow : analysis.blocks) {
            const auto first =
                instructions.begin() +
                flow.first_index;

            const auto last =
                first + flow.instruction_count;

            std::vector<std::uint32_t> group(
                first, last);

            CompiledAotBlock block{};

            const std::string symbol =
                "ps2_program_block_" +
                std::to_string(blocks.size());

            if (!UnifiedAotCompiler::compile(
                    flow.start_pc,
                    group,
                    symbol,
                    block)) {
                return false;
            }

            if (block.metadata.instruction_count !=
                flow.instruction_count) {
                return false;
            }

            if (block.branch !=
                (flow.kind == FlowBlockKind::BRANCH)) {
                return false;
            }

            if (block.memory !=
                (flow.kind == FlowBlockKind::MEMORY)) {
                return false;
            }

            blocks.push_back(std::move(block));
        }

        output = std::move(blocks);

        return true;
    }
};

}

#endif
