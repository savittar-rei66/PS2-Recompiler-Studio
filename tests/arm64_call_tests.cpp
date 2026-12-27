#include "../core/recompilation/arm64_emitter.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;

    assert(emitter.emit_blr(1));
    assert(emitter.instructions().back()
           == 0xD63F0020u);

    std::cout << "[OK] BLR X1\n";

    assert(emitter.emit_blr(16));
    assert(emitter.instructions().back()
           == 0xD63F0200u);

    std::cout << "[OK] BLR X16\n";

    const auto previous = emitter.size();

    assert(!emitter.emit_blr(31));
    assert(!emitter.emit_blr(255));
    assert(emitter.size() == previous);

    std::cout << "[OK] Invalid BLR register rejected\n";

    emitter.emit_save_state_and_lr();

    assert(emitter.instructions().back()
           == 0xA9BF7BE0u);

    std::cout << "[OK] Save state and link register\n";

    emitter.emit_restore_state_and_lr();

    assert(emitter.instructions().back()
           == 0xA8C17BE0u);

    std::cout << "[OK] Restore state and link register\n";

    assert(emitter.emit_mov_x(16, 1));

    assert(emitter.instructions().back()
           == 0xAA0103F0u);

    std::cout << "[OK] MOV X16, X1\n";

    assert(emitter.emit_mov_w(2, 3));

    assert(emitter.instructions().back()
           == 0x2A0303E2u);

    std::cout << "[OK] MOV W2, W3\n";

    assert(!emitter.emit_mov_x(31, 1));
    assert(!emitter.emit_mov_x(1, 31));
    assert(!emitter.emit_mov_w(31, 1));
    assert(!emitter.emit_mov_w(1, 31));

    std::cout << "[OK] Invalid MOV registers rejected\n";

    std::cout << "\nARM64 call tests passed!\n";

    return 0;
}
