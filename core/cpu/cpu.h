
#ifndef PS2_RECOMPILER_STUDIO_CPU_H
#define PS2_RECOMPILER_STUDIO_CPU_H

#include "cpu_state.h"
#include "../instruction.h"
#include "../memory/ram.h"

namespace ps2::cpu {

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

    // Conclui o delay slot e aplica o destino do desvio.
    // Deve ser chamado somente depois da execução da
    // instrução que ocupa o delay slot.
    bool complete_delay_slot() {
        if (!state.branch_pending) {
            return false;
        }

        state.registers.pc = state.branch_target;
        state.branch_pending = false;
        state.branch_target = 0;

        return true;
    }
};

} // namespace ps2::cpu

#endif
