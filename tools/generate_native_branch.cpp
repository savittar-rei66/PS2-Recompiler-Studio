#include "../core/recompilation/branch_aot_compiler.h"
#include "../core/recompilation/addressed_block_compiler.h"
#include "../core/recompilation/aot_exporter.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 3) {
        return 1;
    }

    std::ofstream assembly(argv[1]);
    std::ofstream header(argv[2]);

    if (!assembly || !header) {
        return 1;
    }

    AddressedBlock init{};
    AddressedBlock decrement{};

    BlockMetadata loop{};
    BlockMetadata equal{};

    if (AddressedBlockCompiler::compile(
            0x100000,
            {0x24010003, 0x24020000},
            init) != AddressedBlockStatus::SUCCESS) {
        return 1;
    }

    if (AddressedBlockCompiler::compile(
            0x100008,
            {0x2421FFFF},
            decrement) != AddressedBlockStatus::SUCCESS) {
        return 1;
    }

    if (!AotExporter::write_assembly(
            assembly, init.emitter,
            "ps2_loop_init") ||
        !AotExporter::write_assembly(
            assembly, decrement.emitter,
            "ps2_loop_decrement")) {
        return 1;
    }

    if (!BranchAotCompiler::compile(
            0x10000C,
            0x1420FFFE,
            0x24420001,
            "ps2_loop_branch",
            assembly,
            loop)) {
        return 1;
    }

    if (!BranchAotCompiler::compile(
            0x200000,
            0x10220003,
            0x24210001,
            "ps2_equal_branch",
            assembly,
            equal)) {
        return 1;
    }

    const BlockMetadata metadata[] = {
        init.metadata,
        decrement.metadata,
        loop,
        equal
    };

    const char* symbols[] = {
        "ps2_loop_init",
        "ps2_loop_decrement",
        "ps2_loop_branch",
        "ps2_equal_branch"
    };

    header << "#pragma once\n";

    for (const auto* symbol : symbols) {
        header << "extern \"C\" void "
               << symbol
               << "(ps2::cpu::CpuState*);\n";
    }

    header
        << "inline constexpr "
        << "ps2::recompilation::BlockMetadata "
        << "branch_metadata[] = {\n";

    for (const auto& m : metadata) {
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
        << "branch_functions[] = {\n";

    for (const auto* symbol : symbols) {
        header << "    " << symbol << ",\n";
    }

    header << "};\n";

    assembly.flush();
    header.flush();

    if (!assembly.good() || !header.good()) {
        return 1;
    }

    std::cout << "Native branch blocks generated: 4\n";

    return 0;
}
