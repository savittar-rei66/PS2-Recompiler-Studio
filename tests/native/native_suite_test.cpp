#include "../../core/cpu/cpu_state.h"
#include "native_cases.h"

#include <cassert>
#include <iostream>

using ps2::cpu::CpuState;

#define DECLARE_CASE(N) \
    extern "C" void ps2_native_case_##N(CpuState*);

DECLARE_CASE(0)
DECLARE_CASE(1)
DECLARE_CASE(2)
DECLARE_CASE(3)
DECLARE_CASE(4)
DECLARE_CASE(5)
DECLARE_CASE(6)
DECLARE_CASE(7)
DECLARE_CASE(8)
DECLARE_CASE(9)
DECLARE_CASE(10)
DECLARE_CASE(11)
DECLARE_CASE(12)
DECLARE_CASE(13)
DECLARE_CASE(14)
DECLARE_CASE(15)
DECLARE_CASE(16)
DECLARE_CASE(17)
DECLARE_CASE(18)
DECLARE_CASE(19)

#undef DECLARE_CASE

using NativeFunction = void (*)(CpuState*);

static const NativeFunction functions[] = {
    ps2_native_case_0,
    ps2_native_case_1,
    ps2_native_case_2,
    ps2_native_case_3,
    ps2_native_case_4,
    ps2_native_case_5,
    ps2_native_case_6,
    ps2_native_case_7,
    ps2_native_case_8,
    ps2_native_case_9,
    ps2_native_case_10,
    ps2_native_case_11,
    ps2_native_case_12,
    ps2_native_case_13,
    ps2_native_case_14,
    ps2_native_case_15,
    ps2_native_case_16,
    ps2_native_case_17,
    ps2_native_case_18,
    ps2_native_case_19
};

static_assert(
    sizeof(functions) / sizeof(functions[0])
    == native_case_count
);

int main() {
    constexpr std::uint64_t marker =
        0x1122334455667788ULL;

    for (std::size_t i = 0;
         i < native_case_count; ++i) {

        const auto& test = native_cases[i];

        CpuState state{};

        state.registers.write_gpr(
            1, {test.rs, marker});

        state.registers.write_gpr(
            2, {test.rt, marker});

        state.registers.write_gpr(
            3, {0, marker});

        functions[i](&state);

        const auto result =
            state.registers.read_gpr(3);

        if (result.low != test.expected) {
            std::cerr << "[FAIL] "
                      << test.name
                      << "\nExpected: 0x"
                      << std::hex << test.expected
                      << "\nReceived: 0x"
                      << result.low << "\n";

            return 1;
        }

        assert(result.high == marker);

        assert(state.registers.read_gpr(1).low
               == test.rs);

        assert(state.registers.read_gpr(2).low
               == test.rt);

        assert(state.registers.read_gpr(1).high
               == marker);

        assert(state.registers.read_gpr(2).high
               == marker);

        assert(state.registers.read_gpr(0).low
               == 0);

        assert(state.registers.read_gpr(0).high
               == 0);

        std::cout << "[OK] Native "
                  << test.name << "\n";
    }

    std::cout << "\nNative cases passed: "
              << native_case_count
              << "/" << native_case_count
              << "\n";

    return 0;
}
