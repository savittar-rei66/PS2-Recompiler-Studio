
#ifndef PS2_RECOMPILER_STUDIO_CPU_H
#define PS2_RECOMPILER_STUDIO_CPU_H

#include "cpu_state.h"
#include "executor.h"
#include "../instruction.h"
#include "../memory/ram.h"

namespace ps2::cpu {

enum class CpuStepResult {
    SUCCESS,
    HALTED,
    FETCH_FAILED,
    UNSUPPORTED_INSTRUCTION,
    MEMORY_ACCESS_FAILED
};

class Cpu {
public:
    CpuState state{};

    bool fetch_instruction(
        Instruction& instruction,
        const memory::MainRam& ram
    ) {
        std::uint32_t raw = 0;

        if (!ram.read32(state.registers.pc, raw)) {
            return false;
        }

        instruction.raw = raw;
        state.registers.pc += 4;
        state.instruction_count++;

        return true;
    }

    bool complete_delay_slot() {
        if (!state.branch_pending) {
            return false;
        }

        state.registers.pc = state.branch_target;
        state.branch_pending = false;
        state.branch_target = 0;

        return true;
    }

    CpuStepResult step(memory::MainRam& ram) {
        if (state.halted) {
            return CpuStepResult::HALTED;
        }

        const bool executing_delay_slot = state.branch_pending;

        Instruction instruction{};

        if (!fetch_instruction(instruction, ram)) {
            return CpuStepResult::FETCH_FAILED;
        }

        const ExecutionResult result =
            Executor::execute(state, instruction, ram);

        if (result == ExecutionResult::MEMORY_ACCESS_FAILED) {
            return CpuStepResult::MEMORY_ACCESS_FAILED;
        }

        if (result != ExecutionResult::SUCCESS) {
            return CpuStepResult::UNSUPPORTED_INSTRUCTION;
        }

        if (executing_delay_slot) {
            complete_delay_slot();
        }

        return CpuStepResult::SUCCESS;
    }
};

} // namespace ps2::cpu

#endif
