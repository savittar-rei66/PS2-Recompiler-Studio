#include "../core/recompilation/aot_exporter.h"
#include "../core/recompilation/state_based_translator.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    Arm64Emitter emitter;

    ps2::cpu::Instruction instruction{};
    instruction.raw = 0x00221821;

    if (!StateBasedTranslator::translate(
            instruction, emitter)) {
        return 1;
    }

    emitter.emit_ret();

    std::ofstream output(argv[1]);

    if (!AotExporter::write_assembly(
            output, emitter)) {
        return 1;
    }

    std::cout << "[OK] MIPS instruction translated\n";
    std::cout << "[OK] Native block generated\n";
    std::cout << "ARM64 instructions: "
              << emitter.size() << "\n";

    return 0;
}
