#include "../core/recompilation/program_aot_compiler.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    const std::vector<std::uint32_t> program = {
        0x24010003,
        0x24020000,
        0x2421FFFF,
        0x1420FFFE,
        0x24420001,
        0xAC020100
    };

    std::vector<CompiledAotBlock> blocks;

    assert(ProgramAotCompiler::compile(
        0x100000, program, blocks));

    std::cout << "[OK] Automatic control flow compilation\n";

    assert(blocks.size() == 4);

    std::cout << "[OK] Four native blocks generated\n";

    assert(blocks[0].metadata.start_pc ==
           0x100000);

    assert(blocks[0].metadata.instruction_count == 2);

    std::cout << "[OK] Initialization block compiled\n";

    assert(blocks[1].metadata.start_pc ==
           0x100008);

    assert(blocks[1].metadata.instruction_count == 1);

    std::cout << "[OK] Loop entry compiled\n";

    assert(blocks[2].branch);
    assert(!blocks[2].memory);
    assert(blocks[2].metadata.dynamic_pc);

    std::cout << "[OK] Automatic branch compiler selected\n";

    assert(blocks[2].metadata.start_pc ==
           0x10000C);

    assert(blocks[2].metadata.instruction_count == 2);

    std::cout << "[OK] Delay slot compiled with branch\n";

    assert(blocks[2].assembly.find(
        "csel w13, w14, w15, ne") !=
        std::string::npos);

    std::cout << "[OK] Native conditional code generated\n";

    assert(blocks[3].memory);
    assert(!blocks[3].branch);

    assert(blocks[3].metadata.start_pc ==
           0x100014);

    std::cout << "[OK] Memory compiler selected\n";

    std::size_t total = 0;

    for (std::size_t i = 0; i < blocks.size(); ++i) {
        const auto& block = blocks[i];

        assert(!block.assembly.empty());
        assert(block.metadata.arm64_count > 0);

        assert(block.symbol ==
            "ps2_program_block_" +
            std::to_string(i));

        total += block.metadata.instruction_count;
    }

    assert(total == program.size());

    std::cout << "[OK] Complete program compiled\n";

    std::vector<CompiledAotBlock> external;

    assert(ProgramAotCompiler::compile(
        0x200000,
        {0x10000010, 0x00000000},
        external));

    assert(external.size() == 1);
    assert(external[0].branch);
    assert(external[0].metadata.dynamic_pc);

    std::cout << "[OK] External branch compiled\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x14200001},
        blocks));

    std::cout << "[OK] Missing delay slot rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x14200001, 0x8C220000},
        blocks));

    std::cout << "[OK] Memory delay slot rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x14200001, 0xFFFFFFFF},
        blocks));

    std::cout << "[OK] Unsupported delay slot rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x24010003, 0xFFFFFFFF},
        blocks));

    std::cout << "[OK] Unsupported linear instruction rejected\n";

    assert(!ProgramAotCompiler::compile(
        0x100000,
        {0x10000000, 0x00000000},
        blocks));

    std::cout << "[OK] Invalid delay slot entry rejected\n";

    assert(blocks.size() == 4);
    assert(blocks[2].branch);

    std::cout << "[OK] Previous compiled program preserved\n";

    std::cout << "\nProgram control flow tests passed!\n";

    return 0;
}
