#pragma once

#include "ast.hpp"
#include "bytecode.hpp"

class Compiler : public ASTVisitor {
public:
    Bytecode compile(const std::vector<std::unique_ptr<Stmt>>& statements);

    void visit(NumberExpr* expr) override;
    void visit(BoolExpr* expr) override;
    void visit(VariableExpr* expr) override;
    void visit(BinaryExpr* expr) override;
    void visit(InputExpr* expr) override;

    void visit(PrintStmt* stmt) override;
    void visit(VarDeclStmt* stmt) override;
    void visit(AssignmentStmt* stmt) override;
    void visit(BlockStmt* stmt) override;
    void visit(IfStmt* stmt) override;
    void visit(WhileStmt* stmt) override;
    void visit(ExpressionStmt* stmt) override;

private:
    Bytecode bytecode;

    void emit(Opcode opcode);
    void emit(Opcode opcode, int operand);
    void emit(Opcode opcode, const std::string& operand);
    
    size_t emitJump(Opcode opcode);
    void patchJump(size_t offset);
};
