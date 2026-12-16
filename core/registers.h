
#ifndef PS2_RECOMPILER_STUDIO_CPU_REGISTERS_H
#define PS2_RECOMPILER_STUDIO_CPU_REGISTERS_H

#include <array>
#include <cstdint>

namespace ps2::cpu {

// Representa um valor de 128 bits.
struct Register128 {
    std::uint64_t low = 0;
    std::uint64_t high = 0;
};

// Estado dos registradores da CPU Emotion Engine.
class CpuRegisters {
public:
    static constexpr std::size_t GPR_COUNT = 32;

    // Registradores gerais.
    std::array<Register128, GPR_COUNT> gpr{};

    // Registradores especiais.
    Register128 hi{};
    Register128 lo{};

    // Contador de programa.
    std::uint32_t pc = 0;

    // Leitura de registrador geral.
    constexpr Register128 read_gpr(std::size_t index) const {
        if (index >= GPR_COUNT) {
            return {};
        }

        if (index == 0) {
            return {};
        }

        return gpr[index];
    }

    // Escrita de registrador geral.
    constexpr void write_gpr(
        std::size_t index,
        Register128 value
    ) {
        if (index == 0 || index >= GPR_COUNT) {
            return;
        }

        gpr[index] = value;
    }

    // Atualiza o contador de programa.
    constexpr void set_pc(std::uint32_t address) {
        pc = address;
    }
};

} // namespace ps2::cpu

#endif
