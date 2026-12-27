#include "../core/recompilation/native_memory.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;
using ps2::memory::MainRam;

int main() {
    MainRam ram;
    std::uint64_t result = 0;

    assert(NativeMemory::store(
        ram, MemoryOperation::SB, 0x100, 0x180));

    std::cout << "[OK] SB\n";

    assert(NativeMemory::load(
        ram, MemoryOperation::LB, 0x100, result));

    assert(result == 0xFFFFFFFFFFFFFF80ULL);

    std::cout << "[OK] LB signed extension\n";

    assert(NativeMemory::load(
        ram, MemoryOperation::LBU, 0x100, result));

    assert(result == 0x80);

    std::cout << "[OK] LBU zero extension\n";

    assert(NativeMemory::store(
        ram, MemoryOperation::SH, 0x102, 0x18001));

    std::cout << "[OK] SH\n";

    assert(NativeMemory::load(
        ram, MemoryOperation::LH, 0x102, result));

    assert(result == 0xFFFFFFFFFFFF8001ULL);

    std::cout << "[OK] LH signed extension\n";

    assert(NativeMemory::load(
        ram, MemoryOperation::LHU, 0x102, result));

    assert(result == 0x8001);

    std::cout << "[OK] LHU zero extension\n";

    assert(NativeMemory::store(
        ram, MemoryOperation::SW, 0x104,
        0x1234567880000001ULL));

    std::cout << "[OK] SW\n";

    assert(NativeMemory::load(
        ram, MemoryOperation::LW, 0x104, result));

    assert(result == 0xFFFFFFFF80000001ULL);

    std::cout << "[OK] LW signed extension\n";

    std::uint8_t byte = 0;

    assert(ram.read8(0x104, byte));
    assert(byte == 0x01);

    assert(ram.read8(0x107, byte));
    assert(byte == 0x80);

    std::cout << "[OK] Little-endian memory\n";

    assert(NativeMemory::effective_address(
        0x100, 4) == 0x104);

    std::cout << "[OK] Positive offset\n";

    assert(NativeMemory::effective_address(
        0x100, 0xFFFC) == 0xFC);

    std::cout << "[OK] Negative offset\n";

    assert(NativeMemory::effective_address(
        0xFFFFFFFF, 1) == 0);

    std::cout << "[OK] Address wraparound\n";

    assert(NativeMemory::effective_address(
        0x1234567800000100ULL, 4) == 0x104);

    std::cout << "[OK] 32-bit effective address\n";

    assert(!NativeMemory::load(
        ram, MemoryOperation::LW, 0x101, result));

    std::cout << "[OK] Unaligned load rejected\n";

    assert(!NativeMemory::store(
        ram, MemoryOperation::SH, 0x101, 0xFFFF));

    std::cout << "[OK] Unaligned store rejected\n";

    assert(!NativeMemory::load(
        ram, MemoryOperation::LBU,
        MainRam::RAM_SIZE, result));

    std::cout << "[OK] Out-of-range load rejected\n";

    assert(!NativeMemory::store(
        ram, MemoryOperation::SW,
        MainRam::RAM_SIZE, 123));

    std::cout << "[OK] Out-of-range store rejected\n";

    result = 0x1122334455667788ULL;

    assert(!NativeMemory::load(
        ram, MemoryOperation::LW, 1, result));

    assert(result == 0x1122334455667788ULL);

    std::cout << "[OK] Failed load preserves output\n";

    assert(NativeMemory::store(
        ram, MemoryOperation::SB,
        MainRam::RAM_SIZE - 1, 0xFF));

    assert(NativeMemory::load(
        ram, MemoryOperation::LBU,
        MainRam::RAM_SIZE - 1, result));

    assert(result == 0xFF);

    std::cout << "[OK] Last RAM byte accessible\n";

    assert(!NativeMemory::load(
        ram, MemoryOperation::SW, 0, result));

    assert(!NativeMemory::store(
        ram, MemoryOperation::LW, 0, 0));

    std::cout << "[OK] Invalid operation rejected\n";

    std::cout << "\nTodos os testes de memoria nativa passaram!\n";

    return 0;
}
