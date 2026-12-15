#ifndef PS2_RECOMPILER_STUDIO_CPU_DECODER_H
#define PS2_RECOMPILER_STUDIO_CPU_DECODER_H

#include "../instruction.h"

namespace ps2::cpu {

enum class InstructionFormat {
    SPECIAL,
    JUMP,
    IMMEDIATE
};

// Identifica o formato básico da instrução MIPS.
constexpr InstructionFormat decode_format(const Instruction& instruction) {
    const auto op = instruction.opcode();

    if (op == 0) {
        return InstructionFormat::SPECIAL;
    }

    if (op == 2 || op == 3) {
        return InstructionFormat::JUMP;
    }

    return InstructionFormat::IMMEDIATE;
}

enum class SpecialFunction {
    SLL, SRL, SRA, SLLV, SRLV, SRAV,
    JR, JALR, SYSCALL, BREAK,
    MFHI, MTHI, MFLO, MTLO,
    MULT, MULTU, DIV, DIVU,
    ADD, ADDU, SUB, SUBU,
    AND, OR, XOR, NOR, SLT, SLTU,
    UNKNOWN
};

constexpr SpecialFunction decode_special(const Instruction& instruction) {
    switch (instruction.function()) {
        case 0x00: return SpecialFunction::SLL;
        case 0x02: return SpecialFunction::SRL;
        case 0x03: return SpecialFunction::SRA;
        case 0x04: return SpecialFunction::SLLV;
        case 0x06: return SpecialFunction::SRLV;
        case 0x07: return SpecialFunction::SRAV;
        case 0x08: return SpecialFunction::JR;
        case 0x09: return SpecialFunction::JALR;
        case 0x0C: return SpecialFunction::SYSCALL;
        case 0x0D: return SpecialFunction::BREAK;
        case 0x10: return SpecialFunction::MFHI;
        case 0x11: return SpecialFunction::MTHI;
        case 0x12: return SpecialFunction::MFLO;
        case 0x13: return SpecialFunction::MTLO;
        case 0x18: return SpecialFunction::MULT;
        case 0x19: return SpecialFunction::MULTU;
        case 0x1A: return SpecialFunction::DIV;
        case 0x1B: return SpecialFunction::DIVU;
        case 0x20: return SpecialFunction::ADD;
        case 0x21: return SpecialFunction::ADDU;
        case 0x22: return SpecialFunction::SUB;
        case 0x23: return SpecialFunction::SUBU;
        case 0x24: return SpecialFunction::AND;
        case 0x25: return SpecialFunction::OR;
        case 0x26: return SpecialFunction::XOR;
        case 0x27: return SpecialFunction::NOR;
        case 0x2A: return SpecialFunction::SLT;
        case 0x2B: return SpecialFunction::SLTU;
        default: return SpecialFunction::UNKNOWN;
    }
}} // namespace ps2::cpu

#endif
