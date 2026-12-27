#include "../core/recompilation/memory_aot_compiler.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    std::ofstream output(argv[1]);

    struct TestCase {
        const char* symbol;
        std::uint32_t raw;
    };

    const TestCase cases[] = {
        {"ps2_mem_sb",  0xA0220000},
        {"ps2_mem_lb",  0x80230000},
        {"ps2_mem_lbu", 0x90240000},
        {"ps2_mem_sh",  0xA4220002},
        {"ps2_mem_lh",  0x84250002},
        {"ps2_mem_lhu", 0x94260002},
        {"ps2_mem_sw",  0xAC220004},
        {"ps2_mem_lw",  0x8C270004}
    };

    std::uint32_t pc = 0x100000;

    for (const auto& test : cases) {
        BlockMetadata metadata{};

        if (!MemoryAotCompiler::compile(
                pc,
                test.raw,
                test.symbol,
                output,
                metadata)) {
            return 1;
        }

        std::cout << "[OK] Generated "
                  << test.symbol
                  << " | ARM64: "
                  << metadata.arm64_count
                  << "\n";

        pc = metadata.end_pc;
    }

    output.flush();

    return output.good() ? 0 : 1;
}
