#include "../core/recompilation/branch_instruction.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    BranchInstruction branch{};

    assert(BranchInstruction::decode(
        0x10220003, branch));

    assert(branch.operation ==
           BranchOperation::BEQ);

    assert(branch.rs == 1);
    assert(branch.rt == 2);
    assert(branch.immediate == 3);

    std::cout << "[OK] Decode BEQ\n";

    assert(branch.target(0x100000) ==
           0x100010);

    std::cout << "[OK] Forward branch target\n";

    assert(branch.fallthrough(0x100000) ==
           0x100008);

    std::cout << "[OK] Delay slot fallthrough\n";

    assert(branch.taken(7, 7));

    std::cout << "[OK] BEQ taken\n";

    assert(!branch.taken(7, 10));

    std::cout << "[OK] BEQ not taken\n";

    assert(!branch.taken(
        0x100000001ULL, 1));

    std::cout << "[OK] BEQ compares 64 bits\n";

    assert(BranchInstruction::decode(
        0x1422FFFC, branch));

    assert(branch.operation ==
           BranchOperation::BNE);

    assert(branch.immediate == 0xFFFC);

    std::cout << "[OK] Decode BNE\n";

    assert(branch.target(0x100010) ==
           0x100004);

    std::cout << "[OK] Backward branch target\n";

    assert(branch.taken(7, 10));

    std::cout << "[OK] BNE taken\n";

    assert(!branch.taken(7, 7));

    std::cout << "[OK] BNE not taken\n";

    assert(branch.taken(
        0x100000001ULL, 1));

    std::cout << "[OK] BNE compares 64 bits\n";

    assert(BranchInstruction::decode(
        0x10000000, branch));

    assert(branch.rs == 0);
    assert(branch.rt == 0);
    assert(branch.taken(0, 0));

    std::cout << "[OK] Zero register branch\n";

    assert(branch.target(0x100000) ==
           0x100004);

    std::cout << "[OK] Zero displacement\n";

    assert(BranchInstruction::decode(
        0x10007FFF, branch));

    assert(branch.target(0x100000) ==
           0x120000);

    std::cout << "[OK] Maximum positive displacement\n";

    assert(BranchInstruction::decode(
        0x10008000, branch));

    assert(branch.target(0x100000) ==
           0xE0004);

    std::cout << "[OK] Maximum negative displacement\n";

    assert(BranchInstruction::decode(
        0x10000001, branch));

    assert(branch.target(0xFFFFFFFC) == 4);

    std::cout << "[OK] Branch address wraparound\n";

    assert(!BranchInstruction::decode(
        0x24010007, branch));

    std::cout << "[OK] Non-branch instruction rejected\n";

    assert(branch.operation ==
           BranchOperation::BEQ);

    assert(branch.immediate == 1);

    std::cout << "[OK] Previous branch preserved\n";

    std::cout << "\nBranch instruction tests passed!\n";

    return 0;
}
