#include "../core/recompilation/program_aot_compiler.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 3) {
        return 1;
    }

    const std::vector<std::uint32_t> program = {
        0x24010003,
        0x24020000,
        0x2421FFFF,
        0x1420FFFE,
        0x24420001,
        0xAC020100,
        0x8C030100
    };

    std::vector<CompiledAotBlock> blocks;

    if (!ProgramAotCompiler::compile(
            0x100000, program, blocks)) {
        return 1;
    }

    std::ofstream assembly(argv[1]);
    std::ofstream header(argv[2]);

    if (!assembly || !header) {
        return 1;
    }

    header << "#pragma once\n";

    for (const auto& block : blocks) {
        assembly << block.assembly << "\n";

        header << "extern \"C\" void "
               << block.symbol
               << "(ps2::cpu::CpuState*);\n";

        std::cout
            << "[OK] Generated "
            << block.symbol
            << " | MIPS: "
            << block.metadata.instruction_count
            << " | ARM64: "
            << block.metadata.arm64_count
            << " | Dynamic PC: "
            << (block.metadata.dynamic_pc
                ? "yes" : "no")
            << "\n";
    }

    header
        << "inline constexpr "
        << "ps2::recompilation::BlockMetadata "
        << "flow_metadata[] = {\n";

    for (const auto& block : blocks) {
        const auto& m = block.metadata;

        header << "    {"
               << m.start_pc << ", "
               << m.end_pc << ", "
               << m.instruction_count << ", "
               << m.arm64_count << ", "
               << (m.dynamic_pc ? "true" : "false")
               << "},\n";
    }

    header << "};\n";

    header
        << "inline constexpr "
        << "ps2::recompilation::NativeBlockFunction "
        << "flow_functions[] = {\n";

    for (const auto& block : blocks) {
        header << "    "
               << block.symbol << ",\n";
    }

    header << "};\n";

    assembly.flush();
    header.flush();

    if (!assembly.good() || !header.good()) {
        return 1;
    }

    std::cout
        << "MIPS instructions: "
        << program.size() << "\n"
        << "Native blocks: "
        << blocks.size() << "\n";

    return 0;
}
