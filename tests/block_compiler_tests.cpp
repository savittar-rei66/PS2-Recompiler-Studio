#include "../core/recompilation/block_compiler.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;

    auto result = BlockCompiler::compile(
        {}, emitter);

    assert(result.status ==
           BlockStatus::EMPTY_BLOCK);

    assert(emitter.size() == 0);

    std::cout << "[OK] Empty block rejected\n";

    result = BlockCompiler::compile(
        {0x00221821}, emitter);

    assert(result.success());
    assert(result.translated_count == 1);
    assert(result.arm64_count == 6);

    std::cout << "[OK] Single instruction block\n";

    result = BlockCompiler::compile({
        0x24010007,
        0x2402000A,
        0x00221821
    }, emitter);

    assert(result.success());
    assert(result.translated_count == 3);
    assert(result.arm64_count == 16);

    std::cout << "[OK] Multiple instruction block\n";

    assert(emitter.instructions().back() ==
           0xD65F03C0);

    std::cout << "[OK] Block return instruction\n";

    const auto previous = emitter.instructions();

    result = BlockCompiler::compile({
        0x00221821,
        0xFFFFFFFF,
        0x00221823
    }, emitter);

    assert(!result.success());

    assert(result.status ==
           BlockStatus::UNSUPPORTED_INSTRUCTION);

    assert(result.translated_count == 1);
    assert(result.arm64_count == 0);

    std::cout << "[OK] Unsupported instruction rejected\n";

    assert(emitter.instructions() == previous);

    std::cout << "[OK] Previous block preserved\n";

    result = BlockCompiler::compile(
        {0x00000000, 0x00000000},
        emitter);

    assert(result.success());
    assert(result.translated_count == 2);
    assert(emitter.size() == 1);

    std::cout << "[OK] NOP-only block\n";

    result = BlockCompiler::compile(
        {0x00220021}, emitter);

    assert(result.success());
    assert(emitter.size() == 1);

    std::cout << "[OK] Zero destination block\n";

    std::cout << "\nTodos os testes do BlockCompiler passaram!\n";

    return 0;
}
