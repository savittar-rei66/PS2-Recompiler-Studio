#ifndef PS2_BLOCK_METADATA_H
#define PS2_BLOCK_METADATA_H

#include <cstddef>
#include <cstdint>
#include <limits>

namespace ps2::recompilation {

struct BlockMetadata {
    std::uint32_t start_pc = 0;
    std::uint32_t end_pc = 0;
    std::size_t instruction_count = 0;
    std::size_t arm64_count = 0;
    bool dynamic_pc = false;

    static bool create(
        std::uint32_t start,
        std::size_t count,
        BlockMetadata& output
    ) {
        if ((start & 3u) != 0 || count == 0) {
            return false;
        }

        constexpr auto maximum =
            std::numeric_limits<std::uint32_t>::max();

        if (count > (maximum - start) / 4u) {
            return false;
        }

        BlockMetadata metadata{};

        metadata.start_pc = start;
        metadata.end_pc = start +
            static_cast<std::uint32_t>(count * 4u);

        metadata.instruction_count = count;

        output = metadata;

        return true;
    }
};

} // namespace ps2::recompilation

#endif
