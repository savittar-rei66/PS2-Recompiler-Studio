#ifndef PS2_NATIVE_MEMORY_HELPER_H
#define PS2_NATIVE_MEMORY_HELPER_H

#include "../cpu/cpu_state.h"
#include <cstdint>

extern "C" void ps2_memory_access(
    ps2::cpu::CpuState* state,
    std::uint32_t operation,
    std::uint32_t rs,
    std::uint32_t rt,
    std::uint32_t immediate
);

#endif
