#include "../core/recompilation/addressed_block_compiler.h"
#include "../core/recompilation/aot_exporter.h"

#include <fstream>
#include <iostream>
#include <vector>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 3) {
        return 1;
    }

    std::ofstream assembly(argv[1]);
    std::ofstream metadata(argv[2]);

    if (!assembly || !metadata) {
        return 1;
    }

    const std::vector<std::vector<std::uint32_t>> blocks = {
        {0x24010007, 0x2402000A},
        {0x00221821, 0x00032080},
        {0x00812823, 0x34A50100}
    };

    metadata << "#pragma once\n";
    metadata << "inline constexpr "
             << "ps2::recompilation::BlockMetadata "
             << "chain_metadata[] = {\n";

    std::uint32_t pc = 0x100000;

    for (std::size_t i = 0; i < blocks.size(); ++i) {
        AddressedBlock block;

        if (AddressedBlockCompiler::compile(
                pc, blocks[i], block) !=
            AddressedBlockStatus::SUCCESS) {
            return 1;
        }

        const auto symbol =
            "ps2_chain_" + std::to_string(i);

        if (!AotExporter::write_assembly(
                assembly, block.emitter, symbol)) {
            return 1;
        }

        const auto& m = block.metadata;

        metadata << "    {"
                 << m.start_pc << ", "
                 << m.end_pc << ", "
                 << m.instruction_count << ", "
                 << m.arm64_count << "},\n";

        std::cout << "[OK] Generated " << symbol
                  << " | PC: 0x" << std::hex << pc
                  << std::dec
                  << " | ARM64: " << m.arm64_count
                  << "\n";

        pc = m.end_pc;
    }

    metadata << "};\n";

    assembly.flush();
    metadata.flush();

    if (!assembly || !metadata) {
        return 1;
    }

    std::cout << "Native blocks generated: 3\n";

    return 0;
}
