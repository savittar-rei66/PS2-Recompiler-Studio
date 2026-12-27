#include "../core/recompilation/program_aot_compiler.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    std::vector<CompiledAotBlock> blocks;

    const std::vector<std::uint32_t> program = {
        0x24010100,
        0x24020007,
        0x2403000A,
        0x00432021,
        0xAC240000,
        0x8C250000,
        0x00053080,
        0xAC260004,
        0x8C270004
    };

    assert(ProgramAotCompiler::compile(
        0x100000, program, blocks));

    std::cout << "[OK] Mixed program compiled\n";

    assert(blocks.size() == 6);

    std::cout << "[OK] Automatic block splitting\n";

    assert(!blocks[0].memory);
    assert(blocks[0].metadata.instruction_count == 4);

    std::cout << "[OK] Arithmetic instructions grouped\n";

    assert(blocks[1].memory);
    assert(blocks[2].memory);
    assert(!blocks[3].memory);
    assert(blocks[4].memory);
    assert(blocks[5].memory);

    std::cout << "[OK] Automatic compiler selection\n";

    std::uint32_t pc = 0x100000;
    std::size_t count = 0;

    for (const auto& block : blocks) {
        assert(block.metadata.start_pc == pc);

        pc = block.metadata.end_pc;
        count += block.metadata.instruction_count;

        assert(block.metadata.arm64_count > 0);
        assert(!block.assembly.empty());

        if (block.memory) {
            assert(block.metadata.instruction_count == 1);
        }
    }

    std::cout << "[OK] Continuous block addresses\n";
    std::cout << "[OK] Memory instructions isolated\n";
    std::cout << "[OK] Automatic block metadata\n";

    assert(count == program.size());
    assert(pc == 0x100024);

    std::cout << "[OK] Complete program coverage\n";

    for (std::size_t i = 0; i < blocks.size(); ++i) {
        assert(blocks[i].symbol ==
               "ps2_program_block_" +
               std::to_string(i));
    }

    std::cout << "[OK] Unique generated symbols\n";

    assert(!ProgramAotCompiler::compile(
        0x100000, {}, blocks));

    std::cout << "[OK] Empty program rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100001, program, blocks));

    std::cout << "[OK] Invalid address rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x24010007, 0xAC220000, 0xFFFFFFFF},
        blocks));

    std::cout << "[OK] Unsupported instruction rejected\n";

    assert(blocks.size() == 6);
    assert(blocks.front().metadata.start_pc == 0x100000);
    assert(blocks.back().metadata.end_pc == 0x100024);

    std::cout << "[OK] Previous program preserved\n";

    std::cout << "\nProgram AOT compiler tests passed!\n";

    return 0;
}
