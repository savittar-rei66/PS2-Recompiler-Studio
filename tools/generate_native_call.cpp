#include "../core/recompilation/aot_exporter.h"

#include <fstream>
#include <iostream>

using namespace ps2::recompilation;

int main(int argc, char** argv) {
    if (argc != 2) {
        return 1;
    }

    Arm64Emitter emitter;

    emitter.emit_save_state_and_lr();

    if (!emitter.emit_mov_x(16, 1) ||
        !emitter.emit_blr(16)) {
        return 1;
    }

    emitter.emit_restore_state_and_lr();
    emitter.emit_ret();

    std::ofstream output(argv[1]);

    if (!AotExporter::write_assembly(
            output, emitter, "ps2_native_call")) {
        return 1;
    }

    output.flush();

    if (!output) {
        return 1;
    }

    std::cout << "[OK] Native call generated\n";

    std::cout << "ARM64 instructions: "
              << emitter.size() << "\n";

    return 0;
}
