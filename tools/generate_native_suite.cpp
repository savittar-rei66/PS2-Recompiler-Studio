#include "../core/recompilation/aot_exporter.h"
#include "../core/recompilation/state_based_translator.h"
#include "../tests/native/native_cases.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    std::ofstream output(argv[1]);

    if (!output) {
        return 1;
    }

    for (std::size_t i = 0;
         i < native_case_count; ++i) {

        Arm64Emitter emitter;

        ps2::cpu::Instruction instruction{};
        instruction.raw =
            native_cases[i].instruction;

        if (!StateBasedTranslator::translate(
                instruction, emitter)) {

            std::cerr << "Translation failed: "
                      << native_cases[i].name
                      << "\n";

            return 1;
        }

        emitter.emit_ret();

        std::ostringstream assembly;

        if (!AotExporter::write_assembly(
                assembly, emitter)) {
            return 1;
        }

        std::string text = assembly.str();

        const std::string original =
            "ps2_native_block";

        const std::string symbol =
            "ps2_native_case_" +
            std::to_string(i);

        std::size_t position = 0;

        while ((position = text.find(
                    original, position))
                    != std::string::npos) {

            text.replace(
                position,
                original.size(),
                symbol);

            position += symbol.size();
        }

        output << text << "\n";

        std::cout << "[OK] Generated "
                  << native_cases[i].name
                  << "\n";
    }

    output.flush();

    if (!output) {
        return 1;
    }

    std::cout << "Native functions: "
              << native_case_count << "\n";

    return 0;
}
