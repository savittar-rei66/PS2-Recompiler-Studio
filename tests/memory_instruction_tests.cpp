#include "../core/recompilation/memory_instruction.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    MemoryInstruction instruction{};

    auto test = [&](const char* name,
                    std::uint32_t raw,
                    MemoryOperation expected) {

        assert(MemoryInstruction::decode(
            raw, instruction));

        assert(instruction.operation == expected);
        assert(instruction.rs == 1);
        assert(instruction.rt == 2);
        assert(instruction.immediate == 4);

        std::cout << "[OK] Decode "
                  << name << "\n";
    };

    test("LB",  0x80220004, MemoryOperation::LB);
    test("LBU", 0x90220004, MemoryOperation::LBU);
    test("LH",  0x84220004, MemoryOperation::LH);
    test("LHU", 0x94220004, MemoryOperation::LHU);
    test("LW",  0x8C220004, MemoryOperation::LW);
    test("SB",  0xA0220004, MemoryOperation::SB);
    test("SH",  0xA4220004, MemoryOperation::SH);
    test("SW",  0xAC220004, MemoryOperation::SW);

    assert(MemoryInstruction::decode(
        0x8C22FFFC, instruction));

    assert(instruction.immediate == 0xFFFC);

    std::cout << "[OK] Negative immediate preserved\n";

    assert(MemoryInstruction::decode(
        0x8C000000, instruction));

    assert(instruction.rs == 0);
    assert(instruction.rt == 0);

    std::cout << "[OK] Zero registers decoded\n";

    assert(MemoryInstruction::decode(
        0x8FFF0000, instruction));

    assert(instruction.rs == 31);
    assert(instruction.rt == 31);

    std::cout << "[OK] Maximum register indexes\n";

    assert(!MemoryInstruction::decode(
        0x24010007, instruction));

    std::cout << "[OK] Non-memory instruction rejected\n";

    assert(instruction.operation == MemoryOperation::LW);
    assert(instruction.rs == 31);
    assert(instruction.rt == 31);

    std::cout << "[OK] Previous decoded instruction preserved\n";

    std::cout << "\nMemory instruction tests passed!\n";

    return 0;
}
