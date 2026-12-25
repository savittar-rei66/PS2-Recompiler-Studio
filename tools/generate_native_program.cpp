#include "../core/recompilation/block_compiler.h"
#include "../core/recompilation/aot_exporter.h"

#include <fstream>
#include <iostream>
#include <vector>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    const std::vector<std::uint32_t> program = {
        0x24010007,
        0x2402000A,
        0x00221821,
        0x00032080,
        0x00812823,
        0x34A50100,
        0x38A600FF,
        0x24C6FFFF,
        0x00220021,
        0x2407002A,
        0x3C088000,
        0x0100482A
    };

    Arm64Emitter emitter;

    const auto result =
        BlockCompiler::compile(program, emitter);

    if (!result.success()) {
        std::cerr << "Block compilation failed\n";
        return 1;
    }

    std::ofstream output(argv[1]);

    if (!AotExporter::write_assembly(
            output, emitter)) {
        return 1;
    }

    output.flush();

    if (!output) {
        return 1;
    }

    std::cout << "[OK] MIPS program compiled\n";

    std::cout << "MIPS instructions: "
              << result.translated_count << "\n";

    std::cout << "ARM64 instructions: "
              << result.arm64_count << "\n";

    return 0;
}
