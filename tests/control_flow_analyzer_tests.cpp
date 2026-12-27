#include "../core/recompilation/control_flow_analyzer.h"

#include <cassert>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    ControlFlowAnalysis analysis{};

    const std::vector<std::uint32_t> program = {
        0x24010003,
        0x24020000,
        0x2421FFFF,
        0x1420FFFE,
        0x24420001,
        0xAC020100
    };

    assert(ControlFlowAnalyzer::analyze(
        0x100000, program, analysis));

    std::cout << "[OK] Mixed control flow analyzed\n";

    assert(analysis.blocks.size() == 4);

    std::cout << "[OK] Four blocks discovered\n";

    const auto& init = analysis.blocks[0];

    assert(init.kind == FlowBlockKind::LINEAR);
    assert(init.instruction_count == 2);
    assert(init.start_pc == 0x100000);

    std::cout << "[OK] Initialization block\n";

    const auto& loop = analysis.blocks[1];

    assert(loop.kind == FlowBlockKind::LINEAR);
    assert(loop.start_pc == 0x100008);
    assert(loop.instruction_count == 1);

    std::cout << "[OK] Loop entry discovered\n";

    const auto& branch = analysis.blocks[2];

    assert(branch.kind == FlowBlockKind::BRANCH);
    assert(branch.start_pc == 0x10000C);
    assert(branch.instruction_count == 2);

    std::cout << "[OK] Branch and delay slot grouped\n";

    assert(branch.target_pc == 0x100008);

    std::cout << "[OK] Backward target discovered\n";

    assert(branch.fallthrough_pc == 0x100014);

    std::cout << "[OK] Fallthrough discovered\n";

    const auto& memory = analysis.blocks[3];

    assert(memory.kind == FlowBlockKind::MEMORY);
    assert(memory.start_pc == 0x100014);
    assert(memory.instruction_count == 1);

    std::cout << "[OK] Memory block isolated\n";

    assert(analysis.internal_targets.count(
        0x100008) == 1);

    assert(analysis.internal_targets.count(
        0x100014) == 1);

    std::cout << "[OK] Internal targets recorded\n";

    std::size_t total = 0;

    for (const auto& block : analysis.blocks) {
        assert(block.first_index == total);
        total += block.instruction_count;
    }

    assert(total == program.size());

    std::cout << "[OK] Complete instruction coverage\n";

    ControlFlowAnalysis external{};

    assert(ControlFlowAnalyzer::analyze(
        0x200000,
        {0x10000010, 0x00000000},
        external));

    assert(external.external_targets.count(
        0x200044) == 1);

    assert(external.external_targets.count(
        0x200008) == 1);

    std::cout << "[OK] External targets recorded\n";

    ControlFlowAnalysis linear{};

    assert(ControlFlowAnalyzer::analyze(
        0x100000,
        {0x24010007, 0x2402000A},
        linear));

    assert(linear.blocks.size() == 1);
    assert(linear.blocks[0].instruction_count == 2);

    std::cout << "[OK] Linear program preserved\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100000, {}, analysis));

    std::cout << "[OK] Empty program rejected\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100001, program, analysis));

    std::cout << "[OK] Unaligned program rejected\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100000,
        {0x14200001},
        analysis));

    std::cout << "[OK] Missing delay slot rejected\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100000,
        {0x14200001, 0x10200001},
        analysis));

    std::cout << "[OK] Nested branch rejected\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100000,
        {0x14200001, 0x8C220000},
        analysis));

    std::cout << "[OK] Memory delay slot rejected\n";

    assert(!ControlFlowAnalyzer::analyze(
        0x100000,
        {0x10000000, 0x00000000},
        analysis));

    std::cout << "[OK] Delay slot entry rejected\n";

    assert(analysis.blocks.size() == 4);

    assert(analysis.blocks[2].target_pc ==
           0x100008);

    std::cout << "[OK] Previous analysis preserved\n";

    std::cout << "\nControl flow analyzer tests passed!\n";

    return 0;
}
