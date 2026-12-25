#ifndef PS2_AOT_EXPORTER_H
#define PS2_AOT_EXPORTER_H

#include "arm64_emitter.h"

#include <ostream>
#include <iomanip>
#include <string>

namespace ps2::recompilation {

class AotExporter {
private:
    static bool valid_symbol(
        const std::string& symbol
    ) {
        if (symbol.empty()) {
            return false;
        }

        auto valid_first = [](char c) {
            return (c >= 'a' && c <= 'z') ||
                   (c >= 'A' && c <= 'Z') ||
                   c == '_';
        };

        if (!valid_first(symbol[0])) {
            return false;
        }

        for (char c : symbol) {
            if (!valid_first(c) &&
                !(c >= '0' && c <= '9')) {
                return false;
            }
        }

        return true;
    }

public:
    static bool write_assembly(
        std::ostream& output,
        const Arm64Emitter& emitter,
        const std::string& symbol =
            "ps2_native_block"
    ) {
        if (emitter.size() == 0 ||
            !valid_symbol(symbol)) {
            return false;
        }

        output << ".text\n"
               << ".p2align 2\n"
               << ".global " << symbol << "\n"
               << ".type " << symbol
               << ", %function\n"
               << symbol << ":\n";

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

        output << ".size " << symbol
               << ", .-" << symbol << "\n";

        output << ".section .note.GNU-stack,"
               << "\"\",%progbits\n";

        return output.good();
    }
};

} // namespace ps2::recompilation

#endif
