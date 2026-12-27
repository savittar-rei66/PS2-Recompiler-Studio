#include "native_memory_helper.h"
#include "native_memory_bridge.h"

using namespace ps2::recompilation;

extern "C" void ps2_memory_access(
    ps2::cpu::CpuState* state,
    std::uint32_t operation,
    std::uint32_t rs,
    std::uint32_t rt,
    std::uint32_t immediate
) {
    if (state == nullptr) {
        return;
    }

    NativeMemoryBridge::execute(
        *state,
        static_cast<MemoryOperation>(operation),
        rs,
        rt,
        static_cast<std::uint16_t>(immediate)
    );
}
