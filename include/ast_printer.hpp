#pragma once
#include "ast.hpp"
#include <iostream>

class ASTPrinter : public ASTVisitor {
public:
    void print(const std::vector<std::unique_ptr<Stmt>>& stmts) {
        for (const auto& stmt : stmts) {
            stmt->accept(*this);
            std::cout << "\n";
        }
    }

    void visit(NumberExpr* expr) override { std::cout << expr->value; }
    void visit(BoolExpr* expr) override { std::cout << (expr->value ? "true" : "false"); }
    void visit(VariableExpr* expr) override { std::cout << expr->name; }
    void visit(BinaryExpr* expr) override {
        std::cout << "(";
        expr->left->accept(*this);
        std::cout << " " << expr->op.lexeme << " ";
        expr->right->accept(*this);
        std::cout << ")";
    }
    void visit(InputExpr* expr) override { std::cout << "input()"; }

    void visit(PrintStmt* stmt) override {
        std::cout << "PrintStmt(";
        stmt->expr->accept(*this);
        std::cout << ")";
    }
    void visit(VarDeclStmt* stmt) override {
        std::cout << "VarDeclStmt(" << stmt->name << " = ";
        if (stmt->initializer) stmt->initializer->accept(*this);
        std::cout << ")";
    }
    void visit(AssignmentStmt* stmt) override {
        std::cout << "AssignmentStmt(" << stmt->name << " = ";
        stmt->expr->accept(*this);
        std::cout << ")";
    }
    void visit(BlockStmt* stmt) override {
        std::cout << "BlockStmt { ";
        for (const auto& s : stmt->statements) {
            s->accept(*this);
            std::cout << "; ";
        }
        std::cout << "}";
    }
    void visit(IfStmt* stmt) override {
        std::cout << "IfStmt(";
        stmt->condition->accept(*this);
        std::cout << ") { ";
        stmt->thenBranch->accept(*this);
        if (stmt->elseBranch) {
            std::cout << " } else { ";
            stmt->elseBranch->accept(*this);
        }
        std::cout << " }";
    }
    void visit(WhileStmt* stmt) override {
        std::cout << "WhileStmt(";
        stmt->condition->accept(*this);
        std::cout << ") { ";
        stmt->body->accept(*this);
        std::cout << " }";
    }
    void visit(ExpressionStmt* stmt) override {
        std::cout << "ExpressionStmt(";
        stmt->expr->accept(*this);
        std::cout << ")";
    }
};
