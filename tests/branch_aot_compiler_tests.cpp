#include "../core/recompilation/branch_aot_compiler.h"

#include <cassert>
#include <iostream>
#include <sstream>

using namespace ps2::recompilation;

int main() {
    BlockMetadata metadata{};
    std::ostringstream assembly;

    assert(BranchAotCompiler::compile(
        0x100008,
        0x1420FFFE,
        0x24420001,
        "ps2_branch_loop",
        assembly,
        metadata));

    std::cout << "[OK] BNE AOT compilation\n";

    assert(metadata.start_pc == 0x100008);
    assert(metadata.end_pc == 0x100010);
    assert(metadata.instruction_count == 2);

    std::cout << "[OK] Branch and delay slot metadata\n";

    assert(metadata.dynamic_pc);

    std::cout << "[OK] Dynamic PC enabled\n";

    const auto code = assembly.str();

    assert(code.find("cmp x9, x10") !=
           std::string::npos);

    std::cout << "[OK] ARM64 64-bit comparison\n";

    assert(code.find("csel w13, w14, w15, ne") !=
           std::string::npos);

    std::cout << "[OK] Native BNE condition\n";

    assert(code.find("str w13, [x0") !=
           std::string::npos);

    std::cout << "[OK] Dynamic PC store\n";

    std::ostringstream beq;

    assert(BranchAotCompiler::compile(
        0x100000,
        0x10220002,
        0x00000000,
        "ps2_branch_equal",
        beq,
        metadata));

    assert(beq.str().find(
        "csel w13, w14, w15, eq") !=
        std::string::npos);

    std::cout << "[OK] Native BEQ condition\n";

    std::ostringstream invalid;

    assert(!BranchAotCompiler::compile(
        0x100000,
        0x24010007,
        0x00000000,
        "invalid_branch",
        invalid,
        metadata));

    std::cout << "[OK] Invalid branch rejected\n";

    assert(!BranchAotCompiler::compile(
        0x100000,
        0x10220002,
        0x8C220000,
        "invalid_delay",
        invalid,
        metadata));

    std::cout << "[OK] Unsupported memory delay rejected\n";

    assert(!BranchAotCompiler::compile(
        0x100000,
        0x10220002,
        0x14220001,
        "nested_branch",
        invalid,
        metadata));

    std::cout << "[OK] Nested branch rejected\n";

    assert(invalid.str().empty());
    assert(metadata.dynamic_pc);
    assert(metadata.start_pc == 0x100000);

    std::cout << "[OK] Previous metadata preserved\n";

    std::cout << "\nBranch AOT compiler tests passed!\n";

    return 0;
}
