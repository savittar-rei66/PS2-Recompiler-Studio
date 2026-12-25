#include "../core/recompilation/mips_to_arm64.h"

#include <cassert>
#include <iostream>
#include <initializer_list>

using namespace ps2::recompilation;
using ps2::cpu::Instruction;

int main() {
    Arm64Emitter emitter;

    auto test = [&](
        const char* name,
        std::uint32_t mips,
        std::initializer_list<std::uint32_t> expected
    ) {
        emitter.clear();

        assert(
            MipsToArm64Translator::translate(
                Instruction{mips}, emitter
            ) == TranslationResult::SUCCESS
        );

        assert(emitter.size() == expected.size());

        std::size_t index = 0;

        for (auto value : expected) {
            assert(emitter.instructions()[index++] == value);
        }

        std::cout << "[OK] " << name << "\n";
    };

    test("SLL", 0x00021900, {0x531C6C22});
    test("SRL", 0x00021902, {0x53047C22});
    test("SRA", 0x00021903, {0x13047C22});

    test("SLL zero shift",
         0x00021800, {0x53007C22});

    test("SLL maximum shift",
         0x00021FC0, {0x53010022});

    test("SLL from zero",
         0x00001900, {0x52800002});

    test("MIPS NOP",
         0x00000000, {0xD503201F});

    test("ADDU zero source",
         0x00021821, {0x11000022});

    test("ADDU zero target",
         0x00201821, {0x11000002});

    test("ADDU both zero",
         0x00001821, {0x52800002});

    test("SUBU zero target",
         0x00201823, {0x11000002});

    test("AND zero source",
         0x00021824, {0x52800002});

    test("OR zero source",
         0x00021825, {0x11000022});

    test("XOR zero target",
         0x00201826, {0x11000002});

    test("SUBU zero source",
         0x00021823, {0x4B0103E2});

    test("SUBU zero source same destination",
         0x00021023, {0x4B0103E1});

    test("SLT",
         0x0022182A, {0x6B01001F, 0x1A9FA7E2});

    test("SLTU",
         0x0022182B, {0x6B01001F, 0x1A9F27E2});

    test("SLT zero source",
         0x0002182A, {0x6B0103FF, 0x1A9FA7E2});

    test("SLTU zero target",
         0x0020182B, {0x6B1F001F, 0x1A9F27E2});

    test("SLT zero destination",
         0x0022002A, {0xD503201F});

    test("ADDU", 0x00221821, {0x0B010002});
    test("SUBU", 0x00221823, {0x4B010002});
    test("AND",  0x00221824, {0x0A010002});
    test("OR",   0x00221825, {0x2A010002});
    test("XOR",  0x00221826, {0x4A010002});

    test("ADDIU positive",
         0x24230007, {0x11001C02});

    test("ADDIU negative",
         0x2423FFF9, {0x51001C02});

    test("ADDIU zero immediate",
         0x24230000, {0x11000002});

    test("ADDIU large immediate",
         0x24231001, {0x11400402, 0x11000442});

    test("ADDIU from zero",
         0x2403002A, {0x52800542});

    test("ADDIU negative from zero",
         0x2403FFFF, {0x529FFFE2, 0x72BFFFE2});

    test("ANDI", 0x302300FF, {0x12001C02});
    test("ORI",  0x342300FF, {0x32001C02});
    test("XORI", 0x382300FF, {0x52001C02});

    test("LUI", 0x3C030001, {0x52A00022});

    test("ANDI zero immediate",
         0x30230000, {0x52800002});

    test("ORI from zero",
         0x34031234, {0x52824682});

    test("Write to zero",
         0x24200007, {0xD503201F});

    emitter.clear();

    assert(
        MipsToArm64Translator::translate(
            Instruction{0xFFFFFFFF}, emitter
        ) == TranslationResult::UNSUPPORTED_INSTRUCTION
    );

    assert(emitter.size() == 0);

    std::cout << "[OK] Unsupported instruction\n";

    std::cout << "\nTodos os testes do tradutor passaram!\n";

    return 0;
}
