#ifndef PS2_AOT_EXPORTER_H
#define PS2_AOT_EXPORTER_H

#include "arm64_emitter.h"

#include <ostream>
#include <iomanip>

namespace ps2::recompilation {

class AotExporter {
public:
    static bool write_assembly(
        std::ostream& output,
        const Arm64Emitter& emitter
    ) {
        if (emitter.size() == 0) {
            return false;
        }

        output << ".text\n";
        output << ".p2align 2\n";
        output << ".global ps2_native_block\n";
        output << ".type ps2_native_block, %function\n";
        output << "ps2_native_block:\n";

        const auto flags = output.flags();
        const auto fill = output.fill();

        for (auto word : emitter.instructions()) {
            output << "    .inst 0x"
                   << std::hex
                   << std::setw(8)
                   << std::setfill('0')
                   << word << "\n";
        }

        output.flags(flags);
        output.fill(fill);

        output << ".size ps2_native_block, "
                  ".-ps2_native_block\n";

        output << ".section .note.GNU-stack,"
                  "\"\",%progbits\n";

        return output.good();
    }
};

} // namespace ps2::recompilation

#endif
