#ifndef PS2_NATIVE_BLOCK_DISPATCHER_H
#define PS2_NATIVE_BLOCK_DISPATCHER_H

#include "native_block_runtime.h"

#include <unordered_map>

namespace ps2::recompilation {

enum class DispatchStatus {
    SUCCESS,
    BLOCK_NOT_FOUND,
    CPU_HALTED,
    RUNTIME_ERROR,
    BLOCK_LIMIT_REACHED
};

struct DispatchResult {
    DispatchStatus status;
    std::size_t executed_blocks;
    NativeBlockStatus runtime_status =
        NativeBlockStatus::SUCCESS;
};

struct NativeBlockEntry {
    BlockMetadata metadata;
    NativeBlockFunction function;
};

class NativeBlockDispatcher {
private:
    std::unordered_map<
        std::uint32_t,
        NativeBlockEntry
    > blocks;

public:
    bool register_block(
        const BlockMetadata& metadata,
        NativeBlockFunction function
    ) {
        BlockMetadata validated{};

        if (function == nullptr ||
            !BlockMetadata::create(
                metadata.start_pc,
                metadata.instruction_count,
                validated) ||
            validated.end_pc != metadata.end_pc ||
            metadata.arm64_count == 0) {

            return false;
        }

        return blocks.emplace(
            metadata.start_pc,
            NativeBlockEntry{metadata, function}
        ).second;
    }

    bool contains(std::uint32_t pc) const {
        return blocks.find(pc) != blocks.end();
    }

    std::size_t size() const {
        return blocks.size();
    }

    void clear() {
        blocks.clear();
    }

    DispatchResult step(cpu::CpuState& state) const {
        if (state.halted) {
            return {DispatchStatus::CPU_HALTED, 0};
        }

        const auto entry =
            blocks.find(state.registers.pc);

        if (entry == blocks.end()) {
            return {
                DispatchStatus::BLOCK_NOT_FOUND, 0
            };
        }

        const auto status =
            NativeBlockRuntime::execute(
                state,
                entry->second.metadata,
                entry->second.function);

        if (status != NativeBlockStatus::SUCCESS) {
            return {
                DispatchStatus::RUNTIME_ERROR,
                0,
                status
            };
        }

        return {DispatchStatus::SUCCESS, 1};
    }

    DispatchResult run(
        cpu::CpuState& state,
        std::size_t max_blocks
    ) const {
        std::size_t executed = 0;

        while (executed < max_blocks) {
            auto result = step(state);

            if (result.status !=
                DispatchStatus::SUCCESS) {

                result.executed_blocks = executed;
                return result;
            }

            ++executed;
        }

        return {
            DispatchStatus::BLOCK_LIMIT_REACHED,
            executed
        };
    }
};

} // namespace ps2::recompilation

#endif
