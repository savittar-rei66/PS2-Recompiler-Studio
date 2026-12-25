#ifndef PS2_NATIVE_CASES_H
#define PS2_NATIVE_CASES_H

#include <cstdint>

struct NativeCase {
    const char* name;
    std::uint32_t instruction;
    std::uint64_t rs;
    std::uint64_t rt;
    std::uint64_t expected;
};

inline constexpr NativeCase native_cases[] = {
    {"ADDU", 0x00221821, 7, 10, 17},
    {"SUBU", 0x00221823, 7, 10,
        0xFFFFFFFFFFFFFFFDULL},

    {"SLL", 0x00021900, 0, 3, 48},
    {"SRL", 0x00021902, 0,
        0x80000000ULL, 0x08000000ULL},
    {"SRA", 0x00021903, 0,
        0x80000000ULL, 0xFFFFFFFFF8000000ULL},

    {"AND", 0x00221824,
        0xFF00FF00FF00FF00ULL,
        0x0F0F0F0F0F0F0F0FULL,
        0x0F000F000F000F00ULL},

    {"OR", 0x00221825,
        0x8000000000000000ULL, 1,
        0x8000000000000001ULL},

    {"XOR", 0x00221826,
        0xFFFFFFFFFFFFFFFFULL,
        0xFFFF0000FFFF0000ULL,
        0x0000FFFF0000FFFFULL},

    {"NOR", 0x00221827, 0, 0,
        0xFFFFFFFFFFFFFFFFULL},

    {"SLT", 0x0022182A,
        0xFFFFFFFFFFFFFFFFULL, 1, 1},

    {"SLTU", 0x0022182B,
        0xFFFFFFFFFFFFFFFFULL, 1, 0},

    {"ADDIU", 0x24230007, 10, 0, 17},
    {"ADDIU negative", 0x2423FFFF, 0, 0,
        0xFFFFFFFFFFFFFFFFULL},

    {"LUI", 0x3C038000, 0, 0,
        0xFFFFFFFF80000000ULL},

    {"ANDI", 0x30231234,
        0xFFFFFFFFFFFFFFFFULL, 0, 0x1234},

    {"ORI", 0x34231234,
        0x8000000000000000ULL, 0,
        0x8000000000001234ULL},

    {"XORI", 0x3823FFFF,
        0xFFFFFFFFFFFFFFFFULL, 0,
        0xFFFFFFFFFFFF0000ULL},

    {"SLTI", 0x28230007,
        0xFFFFFFFFFFFFFFFFULL, 0, 1},

    {"SLTIU", 0x2C23FFFF,
        0xFFFFFFFFFFFFFFFEULL, 0, 1},

    {"SLTIU equal", 0x2C23FFFF,
        0xFFFFFFFFFFFFFFFFULL, 0, 0}
};

inline constexpr auto native_case_count =
    sizeof(native_cases) / sizeof(native_cases[0]);

#endif
