#ifndef PS2_CONTROL_FLOW_ANALYZER_H
#define PS2_CONTROL_FLOW_ANALYZER_H

#include "branch_instruction.h"
#include "memory_instruction.h"
#include "block_metadata.h"

#include <vector>
#include <set>
#include <utility>

namespace ps2::recompilation {

enum class FlowBlockKind {
    LINEAR,
    MEMORY,
    BRANCH
};

struct FlowBlock {
    std::uint32_t start_pc = 0;
    std::size_t first_index = 0;
    std::size_t instruction_count = 0;

    FlowBlockKind kind = FlowBlockKind::LINEAR;

    std::uint32_t target_pc = 0;
    std::uint32_t fallthrough_pc = 0;
};

struct ControlFlowAnalysis {
    std::vector<FlowBlock> blocks;
    std::set<std::uint32_t> internal_targets;
    std::set<std::uint32_t> external_targets;
};

class ControlFlowAnalyzer {
public:
    static bool analyze(
        std::uint32_t start_pc,
        const std::vector<std::uint32_t>& instructions,
        ControlFlowAnalysis& output
    ) {
        BlockMetadata program{};

        if (!BlockMetadata::create(
                start_pc,
                instructions.size(),
                program)) {
            return false;
        }

        ControlFlowAnalysis result{};

        std::set<std::size_t> leaders{0};
        std::set<std::size_t> delay_slots;

        const auto count = instructions.size();

        auto address_of = [&](std::size_t index) {
            return start_pc +
                static_cast<std::uint32_t>(index * 4u);
        };

        auto add_target = [&](std::uint32_t address) {
            if (address >= start_pc &&
                address < program.end_pc) {

                result.internal_targets.insert(address);

                leaders.insert(
                    (address - start_pc) / 4u);

            } else {
                result.external_targets.insert(address);
            }
        };

        // First pass: discover branches and memory blocks.

        for (std::size_t i = 0; i < count; ++i) {
            BranchInstruction branch{};
            MemoryInstruction memory{};

            if (BranchInstruction::decode(
                    instructions[i], branch)) {

                if (i + 1 >= count) {
                    return false;
                }

                BranchInstruction nested{};

                if (BranchInstruction::decode(
                        instructions[i + 1], nested)) {
                    return false;
                }

                if (MemoryInstruction::decode(
                        instructions[i + 1], memory)) {
                    return false;
                }

                leaders.insert(i);
                delay_slots.insert(i + 1);

                add_target(
                    branch.target(address_of(i)));

                add_target(
                    branch.fallthrough(address_of(i)));

                ++i;

            } else if (MemoryInstruction::decode(
                           instructions[i], memory)) {

                leaders.insert(i);

                if (i + 1 < count) {
                    leaders.insert(i + 1);
                }
            }
        }

        // Reject entry points inside delay slots.

        for (auto index : delay_slots) {
            if (leaders.count(index) != 0) {
                return false;
            }
        }

        // Second pass: build blocks.

        std::size_t index = 0;

        while (index < count) {
            FlowBlock block{};

            block.start_pc = address_of(index);
            block.first_index = index;

            BranchInstruction branch{};
            MemoryInstruction memory{};

            if (BranchInstruction::decode(
                    instructions[index], branch)) {

                block.kind = FlowBlockKind::BRANCH;
                block.instruction_count = 2;

                block.target_pc =
                    branch.target(block.start_pc);

                block.fallthrough_pc =
                    branch.fallthrough(block.start_pc);

            } else if (MemoryInstruction::decode(
                           instructions[index], memory)) {

                block.kind = FlowBlockKind::MEMORY;
                block.instruction_count = 1;

            } else {
                block.kind = FlowBlockKind::LINEAR;

                auto next = leaders.upper_bound(index);

                const auto end =
                    next == leaders.end()
                        ? count
                        : *next;

                block.instruction_count = end - index;
            }

            index += block.instruction_count;

            result.blocks.push_back(block);
        }

        output = std::move(result);

        return true;
    }
};

}

#endif
