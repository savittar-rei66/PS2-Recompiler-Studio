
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
        const std::uint16_t immediate = instruction.immediate();

        const std::uint32_t source =
            static_cast<std::uint32_t>(
                state.registers.read_gpr(rs).low
            );

        std::uint32_t result = 0;

        switch (opcode) {
            case 0x08: { // ADDI
                const auto signed_immediate =
                    static_cast<std::int16_t>(immediate);

                result = source +
                    static_cast<std::uint32_t>(
                        static_cast<std::int32_t>(signed_immediate)
                    );
                break;
            }

            case 0x0D: { // ORI
                result = source | immediate;
                break;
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
