#pragma once

#include "token.hpp"
#include <string>
#include <memory>
#include <vector>

class ASTVisitor;

class Expr {
public:
    virtual ~Expr() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

// Expressions
class NumberExpr : public Expr {
public:
    int value;
    NumberExpr(int val) : value(val) {}
    void accept(ASTVisitor& visitor) override;
};

class BoolExpr : public Expr {
public:
    bool value;
    BoolExpr(bool val) : value(val) {}
    void accept(ASTVisitor& visitor) override;
};

class VariableExpr : public Expr {
public:
    std::string name;
    VariableExpr(const std::string& n) : name(n) {}
    void accept(ASTVisitor& visitor) override;
};

class BinaryExpr : public Expr {
public:
    std::unique_ptr<Expr> left;
    Token op;
    std::unique_ptr<Expr> right;

    BinaryExpr(std::unique_ptr<Expr> l, Token o, std::unique_ptr<Expr> r)
        : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}
    void accept(ASTVisitor& visitor) override;
};

class InputExpr : public Expr {
public:
    InputExpr() {}
    void accept(ASTVisitor& visitor) override;
};

// Statements
class PrintStmt : public Stmt {
public:
    std::unique_ptr<Expr> expr;
    PrintStmt(std::unique_ptr<Expr> e) : expr(std::move(e)) {}
    void accept(ASTVisitor& visitor) override;
};

class VarDeclStmt : public Stmt {
public:
    std::string name;
    std::unique_ptr<Expr> initializer;

    VarDeclStmt(const std::string& n, std::unique_ptr<Expr> init)
        : name(n), initializer(std::move(init)) {}
    void accept(ASTVisitor& visitor) override;
};

class AssignmentStmt : public Stmt {
public:
    std::string name;
    std::unique_ptr<Expr> expr;

    AssignmentStmt(const std::string& n, std::unique_ptr<Expr> e)
        : name(n), expr(std::move(e)) {}
    void accept(ASTVisitor& visitor) override;
};

class BlockStmt : public Stmt {
public:
    std::vector<std::unique_ptr<Stmt>> statements;
    BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts) : statements(std::move(stmts)) {}
    void accept(ASTVisitor& visitor) override;
};

class IfStmt : public Stmt {
public:
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> thenBranch;
    std::unique_ptr<Stmt> elseBranch; // Can be null

    IfStmt(std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> thenB, std::unique_ptr<Stmt> elseB)
        : condition(std::move(cond)), thenBranch(std::move(thenB)), elseBranch(std::move(elseB)) {}
    void accept(ASTVisitor& visitor) override;
};

class WhileStmt : public Stmt {
public:
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> body;

    WhileStmt(std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> b)
        : condition(std::move(cond)), body(std::move(b)) {}
    void accept(ASTVisitor& visitor) override;
};

class ExpressionStmt : public Stmt {
public:
    std::unique_ptr<Expr> expr;
    ExpressionStmt(std::unique_ptr<Expr> e) : expr(std::move(e)) {}
    void accept(ASTVisitor& visitor) override;
};

// Visitor Interface
class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(NumberExpr* expr) = 0;
    virtual void visit(BoolExpr* expr) = 0;
    virtual void visit(VariableExpr* expr) = 0;
    virtual void visit(BinaryExpr* expr) = 0;
    virtual void visit(InputExpr* expr) = 0;

    virtual void visit(PrintStmt* stmt) = 0;
    virtual void visit(VarDeclStmt* stmt) = 0;
    virtual void visit(AssignmentStmt* stmt) = 0;
    virtual void visit(BlockStmt* stmt) = 0;
    virtual void visit(IfStmt* stmt) = 0;
    virtual void visit(WhileStmt* stmt) = 0;
    virtual void visit(ExpressionStmt* stmt) = 0;
};

inline void NumberExpr::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void BoolExpr::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void VariableExpr::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void BinaryExpr::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void InputExpr::accept(ASTVisitor& visitor) { visitor.visit(this); }

inline void PrintStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void VarDeclStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void AssignmentStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void BlockStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void IfStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void WhileStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }
inline void ExpressionStmt::accept(ASTVisitor& visitor) { visitor.visit(this); }

