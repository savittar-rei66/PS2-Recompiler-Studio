#include "../core/recompilation/arm64_emitter.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;

    auto check = [&](const char* name, std::uint32_t expected) {
        assert(emitter.size() == 1);
        assert(emitter.instructions()[0] == expected);
        emitter.clear();
        std::cout << "[OK] " << name << "\n";
    };

    assert(emitter.emit_lsl_w(2, 1, 4));
    check("LSL", 0x531C6C22);

    assert(emitter.emit_lsr_w(2, 1, 4));
    check("LSR", 0x53047C22);

    assert(emitter.emit_asr_w(2, 1, 4));
    check("ASR", 0x13047C22);

    assert(emitter.emit_lsl_w(2, 1, 0));
    check("LSL zero shift", 0x53007C22);

    assert(emitter.emit_lsl_w(2, 1, 31));
    check("LSL maximum shift", 0x53010022);

    assert(!emitter.emit_lsl_w(2, 1, 32));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid shift amount\n";

    assert(emitter.emit_neg_w(2, 1));
    check("NEG", 0x4B0103E2);

    assert(emitter.emit_cmp_w(0, 1));
    check("CMP", 0x6B01001F);

    assert(emitter.emit_cmp_w(31, 1));
    check("CMP WZR", 0x6B0103FF);

    assert(emitter.emit_cset_lt_w(2));
    check("CSET LT", 0x1A9FA7E2);

    assert(emitter.emit_cset_lo_w(2));
    check("CSET LO", 0x1A9F27E2);

    assert(emitter.emit_ldr_w(9, 0, 16));
    check("LDR W", 0xB9401009);

    assert(emitter.emit_ldr_x(9, 0, 16));
    check("LDR X", 0xF9400809);

    assert(emitter.emit_str_w(11, 0, 48));
    check("STR W", 0xB900300B);

    assert(emitter.emit_str_x(11, 0, 48));
    check("STR X", 0xF900180B);

    assert(emitter.emit_sxtw(11, 11));
    check("SXTW", 0x93407D6B);

    assert(emitter.emit_ldr_x(9, 0, 0));
    check("LDR zero offset", 0xF9400009);

    assert(emitter.emit_ldr_x(9, 0, 32760));
    check("LDR maximum offset", 0xF97FFC09);

    assert(!emitter.emit_ldr_x(9, 0, 3));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid alignment\n";

    assert(!emitter.emit_str_x(11, 0, 32768));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid memory offset\n";

    assert(!emitter.emit_ldr_x(32, 0, 16));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid memory register\n";

    assert(emitter.emit_and_x(11, 9, 10));
    check("AND X", 0x8A0A012B);

    assert(emitter.emit_orr_x(11, 9, 10));
    check("ORR X", 0xAA0A012B);

    assert(emitter.emit_eor_x(11, 9, 10));
    check("EOR X", 0xCA0A012B);

    assert(emitter.emit_mvn_x(11, 11));
    check("MVN X", 0xAA2B03EB);

    assert(emitter.emit_cmp_x(9, 10));
    check("CMP X", 0xEB0A013F);

    assert(!emitter.emit_and_x(32, 9, 10));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid X register\n";

    emitter.emit_nop();
    check("NOP", 0xD503201F);

    emitter.emit_ret();
    check("RET", 0xD65F03C0);

    assert(emitter.emit_movz_w(0, 42));
    check("MOVZ", 0x52800540);

    assert(emitter.emit_movz_w_shifted(0, 1, 16));
    check("MOVZ shifted", 0x52A00020);

    assert(emitter.emit_movk_w(0, 1, 16));
    check("MOVK", 0x72A00020);

    assert(emitter.emit_add_w(2, 0, 1));
    check("ADD register", 0x0B010002);

    assert(emitter.emit_sub_w(2, 0, 1));
    check("SUB register", 0x4B010002);

    assert(emitter.emit_and_w(2, 0, 1));
    check("AND register", 0x0A010002);

    assert(emitter.emit_orr_w(2, 0, 1));
    check("ORR register", 0x2A010002);

    assert(emitter.emit_eor_w(2, 0, 1));
    check("EOR register", 0x4A010002);

    assert(emitter.emit_add_imm_w(2, 0, 7));
    check("ADD immediate", 0x11001C02);

    assert(emitter.emit_sub_imm_w(2, 0, 7));
    check("SUB immediate", 0x51001C02);

    assert(emitter.emit_add_imm_w(2, 0, 1, true));
    check("ADD shifted immediate", 0x11400402);

    assert(emitter.emit_and_imm_w(2, 0, 0xFF));
    check("AND immediate", 0x12001C02);

    assert(emitter.emit_orr_imm_w(2, 0, 0xFF));
    check("ORR immediate", 0x32001C02);

    assert(emitter.emit_eor_imm_w(2, 0, 0xFF));
    check("EOR immediate", 0x52001C02);

    assert(!emitter.emit_add_w(31, 0, 1));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid register\n";

    assert(!emitter.emit_add_imm_w(0, 1, 4096));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid immediate\n";

    assert(!emitter.emit_movk_w(0, 1, 8));
    assert(emitter.size() == 0);
    std::cout << "[OK] Invalid shift\n";

    assert(!emitter.emit_and_imm_w(0, 1, 0x1234));
    assert(emitter.size() == 0);
    std::cout << "[OK] Unsupported logical immediate\n";

    std::cout << "\nTodos os testes ARM64 passaram!\n";

    return 0;
}
