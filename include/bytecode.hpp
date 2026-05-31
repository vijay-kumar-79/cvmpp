#pragma once

#include <vector>
#include <string>
#include <variant>

enum class Opcode {
    PUSH_CONST,
    LOAD_VAR,
    STORE_VAR,
    ADD,
    SUB,
    MUL,
    DIV,
    CMP_EQ,
    CMP_NEQ,
    CMP_LT,
    CMP_GT,
    CMP_LTE,
    CMP_GTE,
    JUMP,
    JUMP_IF_FALSE,
    PRINT,
    INPUT,
    HALT
};

struct Instruction {
    Opcode opcode;
    // Operands can be integer (for JUMP, PUSH_CONST) or string (for variables)
    // We'll use a variant to hold them. For jump addresses, it's size_t but int is fine.
    std::variant<std::monostate, int, std::string> operand;

    Instruction(Opcode op) : opcode(op), operand(std::monostate{}) {}
    Instruction(Opcode op, int val) : opcode(op), operand(val) {}
    Instruction(Opcode op, const std::string& val) : opcode(op), operand(val) {}
};

using Bytecode = std::vector<Instruction>;

inline std::string OpcodeToString(Opcode op) {
    switch(op) {
        case Opcode::PUSH_CONST: return "PUSH_CONST";
        case Opcode::LOAD_VAR: return "LOAD_VAR";
        case Opcode::STORE_VAR: return "STORE_VAR";
        case Opcode::ADD: return "ADD";
        case Opcode::SUB: return "SUB";
        case Opcode::MUL: return "MUL";
        case Opcode::DIV: return "DIV";
        case Opcode::CMP_EQ: return "CMP_EQ";
        case Opcode::CMP_NEQ: return "CMP_NEQ";
        case Opcode::CMP_LT: return "CMP_LT";
        case Opcode::CMP_GT: return "CMP_GT";
        case Opcode::CMP_LTE: return "CMP_LTE";
        case Opcode::CMP_GTE: return "CMP_GTE";
        case Opcode::JUMP: return "JUMP";
        case Opcode::JUMP_IF_FALSE: return "JUMP_IF_FALSE";
        case Opcode::PRINT: return "PRINT";
        case Opcode::INPUT: return "INPUT";
        case Opcode::HALT: return "HALT";
    }
    return "UNKNOWN";
}
