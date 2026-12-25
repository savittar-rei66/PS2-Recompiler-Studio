#include "../core/recompilation/aot_exporter.h"

#include <cassert>
#include <iostream>
#include <sstream>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;
    emitter.emit_ret();

    std::ostringstream output;

    assert(AotExporter::write_assembly(
        output, emitter, "ps2_block_1"));

    assert(output.str().find(
        ".global ps2_block_1") != std::string::npos);

    std::cout << "[OK] Custom AOT symbol\n";

    assert(AotExporter::write_assembly(
        output, emitter, "ps2_block_2"));

    assert(output.str().find(
        ".global ps2_block_2") != std::string::npos);

    std::cout << "[OK] Multiple AOT functions\n";

    const auto previous = output.str();

    assert(!AotExporter::write_assembly(
        output, emitter, ""));

    std::cout << "[OK] Empty symbol rejected\n";

    assert(!AotExporter::write_assembly(
        output, emitter, "123block"));

    std::cout << "[OK] Invalid symbol prefix rejected\n";

    assert(!AotExporter::write_assembly(
        output, emitter, "invalid symbol"));

    std::cout << "[OK] Invalid symbol rejected\n";

    assert(!AotExporter::write_assembly(
        output, emitter, "block\n.text"));

    std::cout << "[OK] Invalid assembly symbol rejected\n";

    assert(output.str() == previous);

    std::cout << "[OK] Previous output preserved\n";

    std::cout << "\nTodos os testes de simbolos passaram!\n";

    return 0;
}
