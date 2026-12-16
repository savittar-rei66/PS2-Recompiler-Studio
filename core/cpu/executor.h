
#ifndef PS2_RECOMPILER_STUDIO_CPU_EXECUTOR_H
#define PS2_RECOMPILER_STUDIO_CPU_EXECUTOR_H

#include <cstdint>

#include "cpu_state.h"
#include "../instruction.h"

namespace ps2::cpu {

enum class ExecutionResult {
    SUCCESS,
    UNSUPPORTED_INSTRUCTION
};

class Executor {
public:
    static ExecutionResult execute(
        CpuState& state,
        const Instruction& instruction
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

        std::uint32_t result = 0;

        if (opcode == 0x00) {
            switch (instruction.function()) {
                case 0x00: // SLL
                    result = target << shift;
                    break;

                case 0x02: // SRL
                    result = target >> shift;
                    break;

                case 0x03: // SRA
                    result = static_cast<std::uint32_t>(
                        static_cast<std::int32_t>(target) >> shift
                    );
                    break;

                case 0x21: // ADDU
                    result = source + target;
                    break;

                case 0x23: // SUBU
                    result = source - target;
                    break;

                case 0x24: // AND
                    result = source & target;
                    break;

                case 0x25: // OR
                    result = source | target;
                    break;

                case 0x26: // XOR
                    result = source ^ target;
                    break;

                case 0x2A: // SLT
                    result =
                        static_cast<std::int32_t>(source) <
                        static_cast<std::int32_t>(target) ? 1 : 0;
                    break;

                case 0x2B: // SLTU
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
            case 0x04: // BEQ
            case 0x05: { // BNE
                // Não permite agendar outro desvio
                // enquanto existe um delay slot pendente.
                if (state.branch_pending) {
                    return ExecutionResult::UNSUPPORTED_INSTRUCTION;
                }

                const bool equal = source == target;
                const bool taken =
                    (opcode == 0x04) ? equal : !equal;

                const auto signed_immediate =
                    static_cast<std::int16_t>(immediate);

                if (taken) {
                    const std::uint32_t offset =
                        static_cast<std::uint32_t>(
                            static_cast<std::int32_t>(signed_immediate)
                        ) << 2;

                    state.branch_target =
                        state.registers.pc + offset;
                } else {
                    // Continua normalmente após o delay slot.
                    state.branch_target =
                        state.registers.pc + 4;
                }

                state.branch_pending = true;
                return ExecutionResult::SUCCESS;
            }

            case 0x08: { // ADDI
                const auto signed_immediate =
                    static_cast<std::int16_t>(immediate);

                result = source +
                    static_cast<std::uint32_t>(
                        static_cast<std::int32_t>(signed_immediate)
                    );
                break;
            }

            case 0x09: { // ADDIU
                const auto signed_immediate =
                    static_cast<std::int16_t>(immediate);

                result = source +
                    static_cast<std::uint32_t>(
                        static_cast<std::int32_t>(signed_immediate)
                    );
                break;
            }

            case 0x0C: // ANDI
                result = source & immediate;
                break;

            case 0x0D: // ORI
                result = source | immediate;
                break;

            case 0x0E: // XORI
                result = source ^ immediate;
                break;

            case 0x0F: // LUI
                result = static_cast<std::uint32_t>(immediate) << 16;
                break;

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
