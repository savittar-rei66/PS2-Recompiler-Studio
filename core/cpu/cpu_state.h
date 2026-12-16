
#ifndef PS2_RECOMPILER_STUDIO_CPU_STATE_H
#define PS2_RECOMPILER_STUDIO_CPU_STATE_H

#include "registers.h"
#include <cstdint>

namespace ps2::cpu {

class CpuState {
public:
    CpuRegisters registers{};

    bool halted = false;

    std::uint64_t instruction_count = 0;

    // Controle de desvios e delay slot.
    bool branch_pending = false;
    std::uint32_t branch_target = 0;

    constexpr void reset() {
        registers = CpuRegisters{};
        halted = false;
        instruction_count = 0;
        branch_pending = false;
        branch_target = 0;
    }
};

} // namespace ps2::cpu

#endif
