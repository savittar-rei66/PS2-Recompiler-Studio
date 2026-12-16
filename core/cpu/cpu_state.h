
#ifndef PS2_RECOMPILER_STUDIO_CPU_STATE_H
#define PS2_RECOMPILER_STUDIO_CPU_STATE_H

#include "registers.h"
#include <cstdint>

namespace ps2::cpu {

// Estado básico da CPU Emotion Engine.
class CpuState {
public:
    // Registradores da CPU.
    CpuRegisters registers{};

    // Indica se a CPU está parada.
    bool halted = false;

    // Contador de instruções executadas.
    std::uint64_t instruction_count = 0;

    // Reinicia o estado básico da CPU.
    constexpr void reset() {
        registers = CpuRegisters{};
        halted = false;
        instruction_count = 0;
    }
};

} // namespace ps2::cpu

#endif
