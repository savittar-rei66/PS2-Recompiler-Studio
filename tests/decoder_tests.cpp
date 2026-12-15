#include "../core/decoder.h"

using namespace ps2::cpu;

// Teste: instrução ADD
constexpr Instruction add{0x00000020u};

static_assert(
    decode_format(add) == InstructionFormat::SPECIAL,
    "ADD deve ser identificada como SPECIAL"
);

static_assert(
    decode_special(add) == SpecialFunction::ADD,
    "A funcao deve ser identificada como ADD"
);

// Teste: instrução SLL
constexpr Instruction sll{0x00000000u};

static_assert(
    decode_special(sll) == SpecialFunction::SLL,
    "A funcao deve ser identificada como SLL"
);

// Teste: instrução desconhecida
constexpr Instruction unknown{0x00000001u};

static_assert(
    decode_special(unknown) == SpecialFunction::UNKNOWN,
    "Instrucao desconhecida deve retornar UNKNOWN"
);

// Teste: formato JUMP
constexpr Instruction jump{0x08000000u};

static_assert(
    decode_format(jump) == InstructionFormat::JUMP,
    "JUMP deve ser identificada corretamente"
);

// Teste: formato IMMEDIATE
constexpr Instruction immediate{0x20000000u};

static_assert(
    decode_format(immediate) == InstructionFormat::IMMEDIATE,
    "IMMEDIATE deve ser identificada corretamente"
);int main() {
    return 0;
}
