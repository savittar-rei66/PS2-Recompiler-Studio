#include "../core/recompilation/register_access.h"

#include <cassert>
#include <iostream>
#include <initializer_list>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;

    auto check = [&](const char* name,
        std::initializer_list<std::uint32_t> expected) {

        assert(emitter.size() == expected.size());

        std::size_t i = 0;

        for (auto word : expected) {
            assert(emitter.instructions()[i++] == word);
        }

        emitter.clear();

        std::cout << "[OK] " << name << "\n";
    };

    assert(RegisterAccess::load32(emitter, 1, 9));
    check("Load MIPS 32-bit", {0xB9401009});

    assert(RegisterAccess::load64(emitter, 1, 9));
    check("Load MIPS 64-bit", {0xF9400809});

    assert(RegisterAccess::load32(emitter, 0, 9));
    check("Load zero 32-bit", {0x52800009});

    assert(RegisterAccess::load64(emitter, 0, 9));
    check("Load zero 64-bit", {0x52800009});

    assert(RegisterAccess::store64(emitter, 3, 11));
    check("Store MIPS 64-bit", {0xF900180B});

    assert(RegisterAccess::store32_signed(
        emitter, 3, 11));

    check("Store signed 32-bit",
        {0x93407D6B, 0xF900180B});

    assert(RegisterAccess::store64(emitter, 0, 11));
    check("Protect MIPS zero", {});

    assert(RegisterAccess::store32_signed(
        emitter, 0, 11));

    check("Protect zero signed store", {});

    assert(!RegisterAccess::load64(emitter, 32, 9));
    check("Invalid MIPS register", {});

    assert(!RegisterAccess::load64(emitter, 1, 0));
    check("Protect CPU state pointer", {});

    assert(!RegisterAccess::load64(emitter, 1, 18));
    check("Protect Android X18", {});

    assert(!RegisterAccess::store64(emitter, 1, 30));
    check("Protect link register", {});

    assert(RegisterAccess::load64(emitter, 31, 9));
    check("Load last MIPS register", {0xF940F809});

    assert(RegisterAccess::store64(emitter, 31, 11));
    check("Store last MIPS register", {0xF900F80B});

    std::cout << "\nTodos os testes de acesso passaram!\n";

    return 0;
}
