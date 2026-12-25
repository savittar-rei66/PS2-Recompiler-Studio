#include "../core/recompilation/state_based_translator.h"

#include <cassert>
#include <iostream>
#include <initializer_list>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;

    auto test = [&](const char* name,
                    std::uint32_t raw,
                    std::initializer_list<
                        std::uint32_t> expected) {

        emitter.clear();

        ps2::cpu::Instruction instruction{};
        instruction.raw = raw;

        assert(StateBasedTranslator::translate(
            instruction, emitter));

        assert(emitter.size() == expected.size());

        std::size_t i = 0;

        for (auto word : expected) {
            assert(emitter.instructions()[i++] == word);
        }

        std::cout << "[OK] " << name << "\n";
    };

    test("State AND 64-bit", 0x00221824, {
        0xF9400809,
        0xF940100A,
        0x8A0A012B,
        0xF900180B
    });

    test("State OR 64-bit", 0x00221825, {
        0xF9400809,
        0xF940100A,
        0xAA0A012B,
        0xF900180B
    });

    test("State XOR 64-bit", 0x00221826, {
        0xF9400809,
        0xF940100A,
        0xCA0A012B,
        0xF900180B
    });

    test("State NOR 64-bit", 0x00221827, {
        0xF9400809,
        0xF940100A,
        0xAA0A012B,
        0xAA2B03EB,
        0xF900180B
    });

    test("State SLT 64-bit", 0x0022182A, {
        0xF9400809,
        0xF940100A,
        0xEB0A013F,
        0x1A9FA7EB,
        0xF900180B
    });

    test("State SLTU 64-bit", 0x0022182B, {
        0xF9400809,
        0xF940100A,
        0xEB0A013F,
        0x1A9F27EB,
        0xF900180B
    });

    test("State OR zero source", 0x00021825, {
        0x52800009,
        0xF940100A,
        0xAA0A012B,
        0xF900180B
    });

    test("State AND zero destination",
        0x00220024, {});

    test("State ADDIU positive", 0x24230007, {
        0xB9401009,
        0x528000EC,
        0x0B0C012B,
        0x93407D6B,
        0xF900180B
    });

    test("State ADDIU negative", 0x2423FFFF, {
        0xB9401009,
        0x529FFFEC,
        0x72BFFFEC,
        0x0B0C012B,
        0x93407D6B,
        0xF900180B
    });

    test("State LUI", 0x3C038000, {
        0x52B0000B,
        0x93407D6B,
        0xF900180B
    });

    test("State ANDI arbitrary", 0x30231234, {
        0xF9400809,
        0x5282468C,
        0x8A0C012B,
        0xF900180B
    });

    test("State ORI arbitrary", 0x34231234, {
        0xF9400809,
        0x5282468C,
        0xAA0C012B,
        0xF900180B
    });

    test("State XORI arbitrary", 0x38231234, {
        0xF9400809,
        0x5282468C,
        0xCA0C012B,
        0xF900180B
    });

    test("State SLTI positive", 0x28230007, {
        0xF9400809,
        0x528000EC,
        0xEB0C013F,
        0x1A9FA7EB,
        0xF900180B
    });

    test("State SLTIU negative", 0x2C23FFFF, {
        0xF9400809,
        0x529FFFEC,
        0x72BFFFEC,
        0x93407D8C,
        0xEB0C013F,
        0x1A9F27EB,
        0xF900180B
    });

    test("State ORI same register", 0x34211234, {
        0xF9400809,
        0x5282468C,
        0xAA0C012B,
        0xF900080B
    });

    test("State ADDIU zero destination",
        0x24200007, {});

    test("State ORI from zero", 0x34031234, {
        0x52800009,
        0x5282468C,
        0xAA0C012B,
        0xF900180B
    });

    test("State ADDU", 0x00221821, {
        0xB9401009,
        0xB940200A,
        0x0B0A012B,
        0x93407D6B,
        0xF900180B
    });

    test("State SUBU", 0x00221823, {
        0xB9401009,
        0xB940200A,
        0x4B0A012B,
        0x93407D6B,
        0xF900180B
    });

    test("State SLL", 0x00021900, {
        0xB940200A,
        0x531C6D4B,
        0x93407D6B,
        0xF900180B
    });

    test("State SRL", 0x00021902, {
        0xB940200A,
        0x53047D4B,
        0x93407D6B,
        0xF900180B
    });

    test("State SRA", 0x00021903, {
        0xB940200A,
        0x13047D4B,
        0x93407D6B,
        0xF900180B
    });

    test("State ADDU zero source", 0x00021821, {
        0x52800009,
        0xB940200A,
        0x0B0A012B,
        0x93407D6B,
        0xF900180B
    });

    test("State ADDU zero destination",
         0x00220021, {});

    test("State MIPS NOP", 0x00000000, {});

    emitter.clear();

    ps2::cpu::Instruction unsupported{};
    unsupported.raw = 0xFFFFFFFF;

    assert(!StateBasedTranslator::translate(
        unsupported, emitter));

    assert(emitter.size() == 0);

    std::cout << "[OK] Unsupported instruction\n";

    std::cout << "\nTodos os testes do novo tradutor passaram!\n";

    return 0;
}
