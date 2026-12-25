#include "../core/recompilation/aot_exporter.h"

#include <cassert>
#include <sstream>
#include <iostream>

using namespace ps2::recompilation;

int main() {
    Arm64Emitter emitter;
    std::ostringstream output;

    assert(!AotExporter::write_assembly(
        output, emitter));

    assert(output.str().empty());

    std::cout << "[OK] Empty block rejected\n";

    assert(emitter.emit_movz_w(0, 42));
    emitter.emit_ret();

    assert(AotExporter::write_assembly(
        output, emitter));

    const auto assembly = output.str();

    assert(assembly.find(".text\n") !=
           std::string::npos);

    std::cout << "[OK] Text section\n";

    assert(assembly.find(
        ".global ps2_native_block\n") !=
        std::string::npos);

    std::cout << "[OK] Global symbol\n";

    assert(assembly.find(
        ".inst 0x52800540\n") !=
        std::string::npos);

    std::cout << "[OK] MOVZ exported\n";

    assert(assembly.find(
        ".inst 0xd65f03c0\n") !=
        std::string::npos);

    std::cout << "[OK] RET exported\n";

    assert(assembly.find(
        ".size ps2_native_block") !=
        std::string::npos);

    std::cout << "[OK] Function size\n";

    std::cout << "\nTodos os testes AOT passaram!\n";

    return 0;
}
