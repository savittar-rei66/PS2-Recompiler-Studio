
#include "../core/cpu/registers.h"

using namespace ps2::cpu;

// Teste de leitura e escrita.
constexpr bool test_register_read_write() {
    CpuRegisters cpu;

    cpu.write_gpr(1, {0x12345678u, 0xABCDEF00u});

    const Register128 value = cpu.read_gpr(1);

    return value.low == 0x12345678u &&
           value.high == 0xABCDEF00u;
}

static_assert(
    test_register_read_write(),
    "Falha na leitura ou escrita do registrador"
);

// O registrador zero deve permanecer zerado.
constexpr bool test_zero_register() {
    CpuRegisters cpu;

    cpu.write_gpr(0, {123, 456});

    const Register128 value = cpu.read_gpr(0);

    return value.low == 0 && value.high == 0;
}

static_assert(
    test_zero_register(),
    "O registrador zero foi alterado"
);

// Índices inválidos devem ser ignorados.
constexpr bool test_invalid_register() {
    CpuRegisters cpu;

    cpu.write_gpr(32, {123, 456});

    const Register128 value = cpu.read_gpr(32);

    return value.low == 0 && value.high == 0;
}

static_assert(
    test_invalid_register(),
    "Falha na protecao de indice invalido"
);

// Teste do contador de programa.
constexpr bool test_program_counter() {
    CpuRegisters cpu;

    cpu.set_pc(0x00100000u);

    return cpu.pc == 0x00100000u;
}

static_assert(
    test_program_counter(),
    "Falha ao atualizar o PC"
);

int main() {
    return 0;
}
