#ifndef PS2_RECOMPILER_STUDIO_CPU_STATE_H
#define PS2_RECOMPILER_STUDIO_CPU_STATE_H

#include "registers.h"
#include <cstdint>

namespace ps2::memory {
class MainRam;
}

namespace ps2::cpu {

enum class MemoryFault : std::uint32_t {
    NONE,
    RAM_NOT_ATTACHED,
    INVALID_READ,
    INVALID_WRITE
};

class CpuState {
public:
    CpuRegisters registers{};

    bool halted = false;

    std::uint64_t instruction_count = 0;

    bool branch_pending = false;
    std::uint32_t branch_target = 0;

    memory::MainRam* ram = nullptr;

    MemoryFault memory_fault = MemoryFault::NONE;
    std::uint32_t fault_address = 0;

    void attach_ram(memory::MainRam& memory) {
        ram = &memory;
    }

    void detach_ram() {
        ram = nullptr;
    }

    constexpr void clear_memory_fault() {
        memory_fault = MemoryFault::NONE;
        fault_address = 0;
    }

    constexpr void reset() {
        registers = CpuRegisters{};
        halted = false;
        instruction_count = 0;
        branch_pending = false;
        branch_target = 0;

        clear_memory_fault();
    }
};

} // namespace ps2::cpu

#endif
