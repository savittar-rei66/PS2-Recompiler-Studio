
#ifndef PS2_RECOMPILER_STUDIO_MEMORY_RAM_H
#define PS2_RECOMPILER_STUDIO_MEMORY_RAM_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ps2::memory {

class MainRam {
public:
    static constexpr std::size_t RAM_SIZE = 32 * 1024 * 1024;

    MainRam() : data(RAM_SIZE, 0) {}

    bool read8(std::uint32_t address, std::uint8_t& value) const {
        if (address >= RAM_SIZE) return false;

        value = data[address];
        return true;
    }

    bool write8(std::uint32_t address, std::uint8_t value) {
        if (address >= RAM_SIZE) return false;

        data[address] = value;
        return true;
    }

    bool read16(std::uint32_t address, std::uint16_t& value) const {
        if (address > RAM_SIZE - 2 || address % 2 != 0) {
            return false;
        }

        value =
            static_cast<std::uint16_t>(data[address]) |
            (static_cast<std::uint16_t>(data[address + 1]) << 8);

        return true;
    }

    bool write16(std::uint32_t address, std::uint16_t value) {
        if (address > RAM_SIZE - 2 || address % 2 != 0) {
            return false;
        }

        data[address] = static_cast<std::uint8_t>(value);
        data[address + 1] = static_cast<std::uint8_t>(value >> 8);

        return true;
    }

    bool read32(std::uint32_t address, std::uint32_t& value) const {
        if (address > RAM_SIZE - 4 || address % 4 != 0) {
            return false;
        }

        value =
            static_cast<std::uint32_t>(data[address]) |
            (static_cast<std::uint32_t>(data[address + 1]) << 8) |
            (static_cast<std::uint32_t>(data[address + 2]) << 16) |
            (static_cast<std::uint32_t>(data[address + 3]) << 24);

        return true;
    }

    bool write32(std::uint32_t address, std::uint32_t value) {
        if (address > RAM_SIZE - 4 || address % 4 != 0) {
            return false;
        }

        data[address] = static_cast<std::uint8_t>(value);
        data[address + 1] = static_cast<std::uint8_t>(value >> 8);
        data[address + 2] = static_cast<std::uint8_t>(value >> 16);
        data[address + 3] = static_cast<std::uint8_t>(value >> 24);

        return true;
    }

private:
    std::vector<std::uint8_t> data;
};

} // namespace ps2::memory

#endif
