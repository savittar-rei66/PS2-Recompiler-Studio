#include "../core/decoder.h"

using namespace ps2::cpu;

// ADD
constexpr Instruction add{0x00000020u};

static_assert(
    decode_format(add) == InstructionFormat::SPECIAL,
    "ADD deve ser SPECIAL"
);

static_assert(
    decode_special(add) == SpecialFunction::ADD,
    "ADD deve ser identificada corretamente"
);

// SLL
constexpr Instruction sll{0x00000000u};

static_assert(
    decode_special(sll) == SpecialFunction::SLL,
    "SLL deve ser identificada corretamente"
);

// Funcao SPECIAL desconhecida
constexpr Instruction unknown_special{0x00000001u};

static_assert(
    decode_special(unknown_special) == SpecialFunction::UNKNOWN,
    "Funcao desconhecida deve retornar UNKNOWN"
);

// JUMP
constexpr Instruction jump{0x08000000u};

static_assert(
    decode_format(jump) == InstructionFormat::JUMP,
    "JUMP deve ser identificada corretamente"
);

// IMMEDIATE
constexpr Instruction immediate{0x20000000u};

static_assert(
    decode_format(immediate) == InstructionFormat::IMMEDIATE,
    "IMMEDIATE deve ser identificada corretamente"
);

// BRANCH
constexpr Instruction branch{0x10000000u};

static_assert(
    decode_format(branch) == InstructionFormat::BRANCH,
    "BRANCH deve ser identificada corretamente"
);

// LOAD
constexpr Instruction load{0x8C000000u};

static_assert(
    decode_format(load) == InstructionFormat::LOAD,
    "LOAD deve ser identificada corretamente"
);

// STORE
constexpr Instruction store{0xAC000000u};

static_assert(
    decode_format(store) == InstructionFormat::STORE,
    "STORE deve ser identificada corretamente"
);

// COPROCESSOR
constexpr Instruction coprocessor{0x40000000u};

static_assert(
    decode_format(coprocessor) == InstructionFormat::COPROCESSOR,
    "COPROCESSOR deve ser identificada corretamente"
);

// SPECIAL2
constexpr Instruction special2{0x70000000u};

static_assert(
    decode_format(special2) == InstructionFormat::SPECIAL2,
    "SPECIAL2 deve ser identificada corretamente"
);

// SPECIAL3
constexpr Instruction special3{0x7C000000u};

static_assert(
    decode_format(special3) == InstructionFormat::SPECIAL3,
    "SPECIAL3 deve ser identificada corretamente"
);

// Opcode desconhecido
constexpr Instruction unknown_format{0x74000000u};

static_assert(
    decode_format(unknown_format) == InstructionFormat::UNKNOWN,
    "Opcode desconhecido deve retornar UNKNOWN"
);

// CACHE deve permanecer UNKNOWN nesta classificacao inicial
constexpr Instruction cache{0xBC000000u};

static_assert(
    decode_format(cache) == InstructionFormat::UNKNOWN,
    "CACHE nao deve ser classificada como LOAD ou STORE"
);

// PREF deve permanecer UNKNOWN nesta classificacao inicial
constexpr Instruction pref{0xCC000000u};

static_assert(
    decode_format(pref) == InstructionFormat::UNKNOWN,
    "PREF nao deve ser classificada como LOAD ou STORE"
);

int main() {
    return 0;
}
