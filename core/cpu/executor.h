
#ifndef PS2_RECOMPILER_STUDIO_CPU_EXECUTOR_H
#define PS2_RECOMPILER_STUDIO_CPU_EXECUTOR_H

#include <cstdint>

#include "cpu_state.h"
#include "../instruction.h"
#include "../memory/ram.h"

namespace ps2::cpu {

enum class ExecutionResult {
    SUCCESS,
    UNSUPPORTED_INSTRUCTION,
    MEMORY_ACCESS_FAILED
};

class Executor {
public:
    static ExecutionResult execute(
        CpuState& state,
        const Instruction& instruction,
        memory::MainRam& ram
    ) {
        const std::uint8_t opcode = instruction.opcode();
        const std::uint8_t rs = instruction.rs();
        const std::uint8_t rt = instruction.rt();
        const std::uint8_t rd = instruction.rd();
        const std::uint8_t shift = instruction.shift_amount();
        const std::uint16_t immediate = instruction.immediate();

        const std::uint32_t source =
            static_cast<std::uint32_t>(
                state.registers.read_gpr(rs).low
            );

        const std::uint32_t target =
            static_cast<std::uint32_t>(
                state.registers.read_gpr(rt).low
            );

        const auto signed_immediate =
            static_cast<std::int16_t>(immediate);

        const std::uint32_t address =
            source + static_cast<std::uint32_t>(
                static_cast<std::int32_t>(signed_immediate)
            );

        std::uint32_t result = 0;

        if (opcode == 0x00) {
            switch (instruction.function()) {
                case 0x00: result = target << shift; break;
                case 0x02: result = target >> shift; break;

                case 0x03:
                    result = static_cast<std::uint32_t>(
                        static_cast<std::int32_t>(target) >> shift
                    );
                    break;

                case 0x20: { // ADD
                    const std::int64_t sum =
                        static_cast<std::int64_t>(
                            static_cast<std::int32_t>(source)
                        ) +
                        static_cast<std::int64_t>(
                            static_cast<std::int32_t>(target)
                        );

                    if (sum < INT32_MIN || sum > INT32_MAX) {
                        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
                    }

                    result = static_cast<std::uint32_t>(sum);
                    break;
                }

                case 0x21: // ADDU
                    result = source + target;
                    break;

                case 0x22: { // SUB
                    const std::int64_t difference =
                        static_cast<std::int64_t>(
                            static_cast<std::int32_t>(source)
                        ) -
                        static_cast<std::int64_t>(
                            static_cast<std::int32_t>(target)
                        );

                    if (difference < INT32_MIN ||
                        difference > INT32_MAX) {
                        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
                    }

                    result = static_cast<std::uint32_t>(difference);
                    break;
                }

                case 0x23: // SUBU
                    result = source - target;
                    break;
                case 0x24: result = source & target; break;
                case 0x25: result = source | target; break;
                case 0x26: result = source ^ target; break;

                case 0x2A:
                    result =
                        static_cast<std::int32_t>(source) <
                        static_cast<std::int32_t>(target) ? 1 : 0;
                    break;

                case 0x2B:
                    result = source < target ? 1 : 0;
                    break;

                default:
                    return ExecutionResult::UNSUPPORTED_INSTRUCTION;
            }

            state.registers.write_gpr(
                rd,
                Register128{result, 0}
            );

            return ExecutionResult::SUCCESS;
        }

        switch (opcode) {
            case 0x04:
            case 0x05: {
                if (state.branch_pending) {
                    return ExecutionResult::UNSUPPORTED_INSTRUCTION;
                }

                const bool equal = source == target;
                const bool taken =
                    (opcode == 0x04) ? equal : !equal;

                if (taken) {
                    const std::uint32_t offset =
                        static_cast<std::uint32_t>(
                            static_cast<std::int32_t>(signed_immediate)
                        ) << 2;

                    state.branch_target =
                        state.registers.pc + offset;
                } else {
                    state.branch_target =
                        state.registers.pc + 4;
                }

                state.branch_pending = true;
                return ExecutionResult::SUCCESS;
            }

            case 0x08: { // ADDI
                const std::int64_t sum =
                    static_cast<std::int64_t>(
                        static_cast<std::int32_t>(source)
                    ) +
                    static_cast<std::int64_t>(signed_immediate);

                if (sum < INT32_MIN || sum > INT32_MAX) {
                    return ExecutionResult::UNSUPPORTED_INSTRUCTION;
                }

                result = static_cast<std::uint32_t>(sum);
                break;
            }

            case 0x09: // ADDIU
                result = address;
                break;

            case 0x0C: result = source & immediate; break;
            case 0x0D: result = source | immediate; break;
            case 0x0E: result = source ^ immediate; break;

            case 0x0F:
                result = static_cast<std::uint32_t>(immediate) << 16;
                break;

            case 0x20: { // LB
                std::uint8_t value = 0;

                if (!ram.read8(address, value)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                const std::int32_t signed_value =
                    static_cast<std::int8_t>(value);

                state.registers.write_gpr(
                    rt,
                    Register128{
                        static_cast<std::uint32_t>(signed_value), 0
                    }
                );

                return ExecutionResult::SUCCESS;
            }

            case 0x24: { // LBU
                std::uint8_t value = 0;

                if (!ram.read8(address, value)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                state.registers.write_gpr(
                    rt,
                    Register128{value, 0}
                );

                return ExecutionResult::SUCCESS;
            }

            case 0x21: { // LH
                std::uint16_t value = 0;

                if (!ram.read16(address, value)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                const std::int32_t signed_value =
                    static_cast<std::int16_t>(value);

                state.registers.write_gpr(
                    rt,
                    Register128{
                        static_cast<std::uint32_t>(signed_value), 0
                    }
                );

                return ExecutionResult::SUCCESS;
            }

            case 0x25: { // LHU
                std::uint16_t value = 0;

                if (!ram.read16(address, value)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                state.registers.write_gpr(
                    rt,
                    Register128{value, 0}
                );

                return ExecutionResult::SUCCESS;
            }

            case 0x23: { // LW
                if (!ram.read32(address, result)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                state.registers.write_gpr(
                    rt,
                    Register128{result, 0}
                );

                return ExecutionResult::SUCCESS;
            }

            case 0x28: { // SB
                if (!ram.write8(
                    address,
                    static_cast<std::uint8_t>(target)
                )) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                return ExecutionResult::SUCCESS;
            }

            case 0x29: { // SH
                if (!ram.write16(
                    address,
                    static_cast<std::uint16_t>(target)
                )) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                return ExecutionResult::SUCCESS;
            }

            case 0x2B: { // SW
                if (!ram.write32(address, target)) {
                    return ExecutionResult::MEMORY_ACCESS_FAILED;
                }

                return ExecutionResult::SUCCESS;
            }

            default:
                return ExecutionResult::UNSUPPORTED_INSTRUCTION;
        }

        state.registers.write_gpr(
            rt,
            Register128{result, 0}
        );

        return ExecutionResult::SUCCESS;
    }
};

} // namespace ps2::cpu

#endif
