#ifndef PS2_MEMORY_AOT_COMPILER_H
#define PS2_MEMORY_AOT_COMPILER_H

#include "memory_instruction.h"
#include "block_metadata.h"

#include <ostream>
#include <sstream>
#include <string>

namespace ps2::recompilation {

class MemoryAotCompiler {
private:
    static bool valid_symbol(
        const std::string& symbol
    ) {
        if (symbol.empty()) {
            return false;
        }

        for (std::size_t i = 0;
             i < symbol.size(); ++i) {

            const char c = symbol[i];

            const bool letter =
                (c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z') ||
                c == '_';

            const bool digit =
                c >= '0' && c <= '9';

            if (!letter && !(i > 0 && digit)) {
                return false;
            }
        }

        return true;
    }

public:
    static bool compile(
        std::uint32_t pc,
        std::uint32_t raw,
        const std::string& symbol,
        std::ostream& output,
        BlockMetadata& metadata
    ) {
        MemoryInstruction instruction{};
        BlockMetadata result{};

        if (!valid_symbol(symbol) ||
            !MemoryInstruction::decode(
                raw, instruction) ||
            !BlockMetadata::create(
                pc, 1, result)) {
            return false;
        }

        std::ostringstream assembly;

        assembly
            << ".text\n"
            << ".p2align 2\n"
            << ".global " << symbol << "\n"
            << ".type " << symbol
            << ", %function\n"
            << symbol << ":\n"

            << "stp x0, x30, [sp, #-16]!\n"

            << "movz w1, #"
            << static_cast<unsigned>(
                instruction.operation) << "\n"

            << "movz w2, #"
            << static_cast<unsigned>(
                instruction.rs) << "\n"

            << "movz w3, #"
            << static_cast<unsigned>(
                instruction.rt) << "\n"

            << "movz w4, #"
            << instruction.immediate << "\n"

            << "bl ps2_memory_access\n"

            << "ldp x0, x30, [sp], #16\n"
            << "ret\n"

            << ".size " << symbol
            << ", .-" << symbol << "\n"

            << ".section .note.GNU-stack,"
            << "\"\",%progbits\n";

        output << assembly.str();

        if (!output.good()) {
            return false;
        }

        result.arm64_count = 8;
        metadata = result;

        return true;
    }
};

}

#endif
