#ifndef PS2_ADDRESSED_BLOCK_COMPILER_H
#define PS2_ADDRESSED_BLOCK_COMPILER_H

#include "block_compiler.h"
#include "block_metadata.h"

namespace ps2::recompilation {

enum class AddressedBlockStatus {
    SUCCESS,
    INVALID_ADDRESS_OR_SIZE,
    TRANSLATION_FAILED
};

struct AddressedBlock {
    BlockMetadata metadata{};
    Arm64Emitter emitter{};
};

class AddressedBlockCompiler {
public:
    static AddressedBlockStatus compile(
        std::uint32_t start_pc,
        const std::vector<std::uint32_t>& instructions,
        AddressedBlock& output
    ) {
        AddressedBlock temporary;

        if (!BlockMetadata::create(
                start_pc,
                instructions.size(),
                temporary.metadata)) {

            return AddressedBlockStatus::
                INVALID_ADDRESS_OR_SIZE;
        }

        const auto result =
            BlockCompiler::compile(
                instructions,
                temporary.emitter);

        if (!result.success()) {
            return AddressedBlockStatus::
                TRANSLATION_FAILED;
        }

        temporary.metadata.arm64_count =
            result.arm64_count;

        output = std::move(temporary);

        return AddressedBlockStatus::SUCCESS;
    }
};

} // namespace ps2::recompilation

#endif
