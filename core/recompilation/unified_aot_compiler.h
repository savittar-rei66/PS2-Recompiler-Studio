#ifndef PS2_UNIFIED_AOT_COMPILER_H
#define PS2_UNIFIED_AOT_COMPILER_H

#include "memory_aot_compiler.h"
#include "branch_aot_compiler.h"
#include "addressed_block_compiler.h"
#include "aot_exporter.h"

#include <vector>
#include <string>
#include <sstream>
#include <utility>

namespace ps2::recompilation {

struct CompiledAotBlock {
    BlockMetadata metadata{};
    std::string symbol;
    std::string assembly;

    bool memory = false;
    bool branch = false;
};

class UnifiedAotCompiler {
public:
    static bool compile(
        std::uint32_t pc,
        const std::vector<std::uint32_t>& instructions,
        const std::string& symbol,
        CompiledAotBlock& output
    ) {
        if (instructions.empty()) {
            return false;
        }

        CompiledAotBlock result{};
        result.symbol = symbol;

        std::ostringstream assembly;

        MemoryInstruction memory{};
        BranchInstruction branch{};

        if (BranchInstruction::decode(
                instructions.front(), branch)) {

            if (instructions.size() != 2) {
                return false;
            }

            if (!BranchAotCompiler::compile(
                    pc,
                    instructions[0],
                    instructions[1],
                    symbol,
                    assembly,
                    result.metadata)) {
                return false;
            }

            result.branch = true;

        } else if (MemoryInstruction::decode(
                       instructions.front(), memory)) {

            if (instructions.size() != 1) {
                return false;
            }

            if (!MemoryAotCompiler::compile(
                    pc,
                    instructions.front(),
                    symbol,
                    assembly,
                    result.metadata)) {
                return false;
            }

            result.memory = true;

        } else {
            AddressedBlock block{};

            if (AddressedBlockCompiler::compile(
                    pc,
                    instructions,
                    block) !=
                AddressedBlockStatus::SUCCESS) {
                return false;
            }

            if (!AotExporter::write_assembly(
                    assembly,
                    block.emitter,
                    symbol)) {
                return false;
            }

            result.metadata = block.metadata;
        }

        result.assembly = assembly.str();

        output = std::move(result);

        return true;
    }
};

}

#endif
