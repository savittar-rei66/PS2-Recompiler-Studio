#ifndef PS2_NATIVE_BLOCK_RUNTIME_H
#define PS2_NATIVE_BLOCK_RUNTIME_H

#include "block_metadata.h"
#include "../cpu/cpu_state.h"

namespace ps2::recompilation {

using NativeBlockFunction =
    void (*)(cpu::CpuState*);

enum class NativeBlockStatus {
    SUCCESS,
    INVALID_FUNCTION,
    INVALID_METADATA,
    CPU_HALTED,
    PC_MISMATCH,
    PENDING_BRANCH,
    COUNTER_OVERFLOW,
    MEMORY_ACCESS_FAILED
};

class NativeBlockRuntime {
public:
    static NativeBlockStatus execute(
        cpu::CpuState& state,
        const BlockMetadata& metadata,
        NativeBlockFunction function
    ) {
        if (function == nullptr) {
            return NativeBlockStatus::INVALID_FUNCTION;
        }

        BlockMetadata validated{};

        if (!BlockMetadata::create(
                metadata.start_pc,
                metadata.instruction_count,
                validated) ||
            validated.end_pc != metadata.end_pc ||
            metadata.arm64_count == 0) {

            return NativeBlockStatus::INVALID_METADATA;
        }

        if (state.halted) {
            return NativeBlockStatus::CPU_HALTED;
        }

        if (state.memory_fault != cpu::MemoryFault::NONE) {
            return NativeBlockStatus::MEMORY_ACCESS_FAILED;
        }

        if (state.branch_pending) {
            return NativeBlockStatus::PENDING_BRANCH;
        }

        if (state.registers.pc != metadata.start_pc) {
            return NativeBlockStatus::PC_MISMATCH;
        }

        constexpr auto maximum =
            std::numeric_limits<std::uint64_t>::max();

        if (metadata.instruction_count >
            maximum - state.instruction_count) {

            return NativeBlockStatus::COUNTER_OVERFLOW;
        }

        function(&state);

        if (state.memory_fault != cpu::MemoryFault::NONE) {
            return NativeBlockStatus::MEMORY_ACCESS_FAILED;
        }

        if (!metadata.dynamic_pc) {
            state.registers.pc = metadata.end_pc;
        }

        state.instruction_count +=
            metadata.instruction_count;

        return NativeBlockStatus::SUCCESS;
    }
};

} // namespace ps2::recompilation

#endif
