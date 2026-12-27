#ifndef PS2_NATIVE_MEMORY_BRIDGE_H
#define PS2_NATIVE_MEMORY_BRIDGE_H

#include "native_memory.h"
#include "../cpu/cpu_state.h"

namespace ps2::recompilation {

class NativeMemoryBridge {
public:
    static bool execute(
        cpu::CpuState& state,
        MemoryOperation operation,
        std::uint32_t rs,
        std::uint32_t rt,
        std::uint16_t immediate
    ) {
        if (state.halted ||
            state.memory_fault != cpu::MemoryFault::NONE ||
            rs >= 32 || rt >= 32) {
            return false;
        }

        bool is_load = false;

        switch (operation) {
            case MemoryOperation::LB:
            case MemoryOperation::LBU:
            case MemoryOperation::LH:
            case MemoryOperation::LHU:
            case MemoryOperation::LW:
                is_load = true;
                break;

            case MemoryOperation::SB:
            case MemoryOperation::SH:
            case MemoryOperation::SW:
                break;

            default:
                return false;
        }

        const auto address =
            NativeMemory::effective_address(
                state.registers.read_gpr(rs).low,
                immediate);

        if (state.ram == nullptr) {
            state.memory_fault =
                cpu::MemoryFault::RAM_NOT_ATTACHED;

            state.fault_address = address;
            return false;
        }

        if (is_load) {
            std::uint64_t value = 0;

            if (!NativeMemory::load(
                    *state.ram,
                    operation,
                    address,
                    value)) {

                state.memory_fault =
                    cpu::MemoryFault::INVALID_READ;

                state.fault_address = address;
                return false;
            }

            auto destination =
                state.registers.read_gpr(rt);

            destination.low = value;

            state.registers.write_gpr(
                rt, destination);

            return true;
        }

        const auto value =
            state.registers.read_gpr(rt).low;

        if (!NativeMemory::store(
                *state.ram,
                operation,
                address,
                value)) {

            state.memory_fault =
                cpu::MemoryFault::INVALID_WRITE;

            state.fault_address = address;
            return false;
        }

        return true;
    }
};

} // namespace ps2::recompilation

#endif
