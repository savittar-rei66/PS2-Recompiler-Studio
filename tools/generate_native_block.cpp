#include "../core/recompilation/aot_exporter.h"
#include "../core/recompilation/register_access.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    Arm64Emitter emitter;

    if (!RegisterAccess::load32(emitter, 1, 9) ||
        !RegisterAccess::load32(emitter, 2, 10) ||
        !emitter.emit_add_w(11, 9, 10) ||
        !RegisterAccess::store32_signed(
            emitter, 3, 11)) {
        return 1;
    }

    emitter.emit_ret();

    std::ofstream output(argv[1]);

    if (!AotExporter::write_assembly(
        output, emitter)) {
        return 1;
    }

    std::cout << "[OK] Native block generated\n";
    std::cout << "ARM64 instructions: "
              << emitter.size() << "\n";

    return 0;
}
