#include "../../core/recompilation/native_memory_bridge.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using namespace ps2::cpu;
using ps2::memory::MainRam;

using Callback = void (*)(CpuState*);

extern "C" void ps2_native_call(
    CpuState* state,
    Callback callback
);

static unsigned calls = 0;

static void callback_test(CpuState* state) {
    ++calls;

    state->registers.write_gpr(
        3, {123, 456});
}

static void callback_store(CpuState* state) {
    NativeMemoryBridge::execute(
        *state, MemoryOperation::SW, 1, 2, 0);
}

static void callback_load(CpuState* state) {
    NativeMemoryBridge::execute(
        *state, MemoryOperation::LW, 1, 3, 0);
}

int main() {
    MainRam ram;
    CpuState state{};

    state.attach_ram(ram);

    ps2_native_call(&state, callback_test);

    assert(calls == 1);

    std::cout << "[OK] ARM64 callback executed\n";

    assert(state.registers.read_gpr(3).low == 123);
    assert(state.registers.read_gpr(3).high == 456);

    std::cout << "[OK] CPU state passed correctly\n";

    ps2_native_call(&state, callback_test);

    assert(calls == 2);

    std::cout << "[OK] Repeated native call\n";

    state.registers.write_gpr(1, {0x100, 0});
    state.registers.write_gpr(2, {0x80000001, 0});

    ps2_native_call(&state, callback_store);

    std::uint32_t word = 0;

    assert(ram.read32(0x100, word));
    assert(word == 0x80000001);

    std::cout << "[OK] ARM64 memory store callback\n";

    ps2_native_call(&state, callback_load);

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000001ULL);

    std::cout << "[OK] ARM64 signed memory load callback\n";

    assert(state.registers.read_gpr(3).high == 456);

    std::cout << "[OK] Upper register preserved\n";

    state.registers.write_gpr(1, {0x101, 0});

    ps2_native_call(&state, callback_load);

    assert(state.memory_fault ==
           MemoryFault::INVALID_READ);

    assert(state.fault_address == 0x101);

    std::cout << "[OK] Native callback memory fault\n";

    assert(state.registers.read_gpr(3).low ==
           0xFFFFFFFF80000001ULL);

    std::cout << "[OK] Failed callback preserves destination\n";

    state.clear_memory_fault();

    state.registers.write_gpr(1, {0x100, 0});

    ps2_native_call(&state, callback_load);

    assert(state.memory_fault == MemoryFault::NONE);

    std::cout << "[OK] Native callback fault recovery\n";

    std::cout << "\nNative ARM64 call tests passed!\n";

    return 0;
}
