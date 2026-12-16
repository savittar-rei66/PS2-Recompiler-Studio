#include "../core/cpu/executor.h"
#include <cassert>
#include <cstdint>

using namespace ps2::cpu;
using namespace ps2::memory;

int main() {
    MainRam ram;
    CpuState state{};

    // Prepara um valor na memória.
    assert(ram.write32(0x100, 0x12345678));

    // Configura os registradores.
    state.registers.write_gpr(1, {0x100, 0});
    state.registers.write_gpr(2, {0xAABBCCDD, 0});

    // Testa SW.
    Instruction sw{0xAC220004};

    assert(
        Executor::execute(state, sw, ram) ==
        ExecutionResult::SUCCESS
    );

    std::uint32_t stored = 0;

    assert(ram.read32(0x104, stored));
    assert(stored == 0xAABBCCDD);

    // Testa LW.
    Instruction lw{0x8C230000};

    assert(
        Executor::execute(state, lw, ram) ==
        ExecutionResult::SUCCESS
    );

    assert(state.registers.read_gpr(3).low == 0x12345678);

    // Testa endereço inválido.
    Instruction bad_lw{0x8C230001};

    assert(
        Executor::execute(state, bad_lw, ram) ==
        ExecutionResult::MEMORY_ACCESS_FAILED
    );

    return 0;
}
