#include "compiler.hpp"
#include <iostream>

Bytecode Compiler::compile(const std::vector<std::unique_ptr<Stmt>>& statements) {
    for (const auto& stmt : statements) {
        stmt->accept(*this);
    }
    emit(Opcode::HALT);
    return bytecode;
}

void Compiler::emit(Opcode opcode) {
    bytecode.push_back(Instruction(opcode));
}

void Compiler::emit(Opcode opcode, int operand) {
    bytecode.push_back(Instruction(opcode, operand));
}

void Compiler::emit(Opcode opcode, const std::string& operand) {
    bytecode.push_back(Instruction(opcode, operand));
}

size_t Compiler::emitJump(Opcode opcode) {
    emit(opcode, 0); // Placeholder
    return bytecode.size() - 1;
}

void Compiler::patchJump(size_t offset) {
    // Patch the jump instruction with the current bytecode size
    bytecode[offset].operand = static_cast<int>(bytecode.size());
}

void Compiler::visit(NumberExpr* expr) {
    emit(Opcode::PUSH_CONST, expr->value);
}

void Compiler::visit(BoolExpr* expr) {
    emit(Opcode::PUSH_CONST, expr->value ? 1 : 0);
}

void Compiler::visit(VariableExpr* expr) {
    emit(Opcode::LOAD_VAR, expr->name);
}

void Compiler::visit(BinaryExpr* expr) {
    expr->left->accept(*this);
    expr->right->accept(*this);

    switch (expr->op.type) {
        case TokenType::PLUS: emit(Opcode::ADD); break;
        case TokenType::MINUS: emit(Opcode::SUB); break;
        case TokenType::STAR: emit(Opcode::MUL); break;
        case TokenType::SLASH: emit(Opcode::DIV); break;
        case TokenType::EQ: emit(Opcode::CMP_EQ); break;
        case TokenType::NEQ: emit(Opcode::CMP_NEQ); break;
        case TokenType::LT: emit(Opcode::CMP_LT); break;
        case TokenType::GT: emit(Opcode::CMP_GT); break;
        case TokenType::LTE: emit(Opcode::CMP_LTE); break;
        case TokenType::GTE: emit(Opcode::CMP_GTE); break;
        default: break;
    }
}

void Compiler::visit(InputExpr* expr) {
    emit(Opcode::INPUT);
}

void Compiler::visit(PrintStmt* stmt) {
    stmt->expr->accept(*this);
    emit(Opcode::PRINT);
}

void Compiler::visit(VarDeclStmt* stmt) {
    if (stmt->initializer) {
        stmt->initializer->accept(*this);
    } else {
        emit(Opcode::PUSH_CONST, 0); // Default to 0
    }
    emit(Opcode::STORE_VAR, stmt->name);
}

void Compiler::visit(AssignmentStmt* stmt) {
    stmt->expr->accept(*this);
    emit(Opcode::STORE_VAR, stmt->name);
}

void Compiler::visit(BlockStmt* stmt) {
    for (const auto& s : stmt->statements) {
        s->accept(*this);
    }
}

void Compiler::visit(IfStmt* stmt) {
    stmt->condition->accept(*this);
    
    size_t jumpIfFalse = emitJump(Opcode::JUMP_IF_FALSE);
    
    stmt->thenBranch->accept(*this);
    
    if (stmt->elseBranch) {
        size_t jumpEnd = emitJump(Opcode::JUMP);
        patchJump(jumpIfFalse);
        stmt->elseBranch->accept(*this);
        patchJump(jumpEnd);
    } else {
        patchJump(jumpIfFalse);
    }
}

void Compiler::visit(WhileStmt* stmt) {
    size_t loopStart = bytecode.size();
    
    stmt->condition->accept(*this);
    
    size_t jumpIfFalse = emitJump(Opcode::JUMP_IF_FALSE);
    
    stmt->body->accept(*this);
    
    emit(Opcode::JUMP, static_cast<int>(loopStart));
    
    patchJump(jumpIfFalse);
}

void Compiler::visit(ExpressionStmt* stmt) {
    stmt->expr->accept(*this);
    // In a stack machine, we might want to pop the value of the expression,
    // but the spec doesn't have a POP instruction. Assuming it's fine for MVP.
}
