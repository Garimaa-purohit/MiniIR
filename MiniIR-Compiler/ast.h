#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>

// Forward declarations of IR Generator (if strictly needed, but visitor pattern is better or simple virtual methods)
// For simplicity in this "toy" compiler, we might just store data in AST or have a simple traverse.
// We will use a virtual 'genIR' method or return data. But let's keep AST pure data first.

enum ASTNodeType {
    NODE_PROGRAM,
    NODE_ASSIGN,
    NODE_PRINT,
    NODE_BINARY_OP,
    NODE_NUMBER,
    NODE_VARIABLE
};

class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual ASTNodeType getType() const = 0;
};

// Expressions
class Expression : public ASTNode {};

class Number : public Expression {
public:
    int value;
    Number(int v) : value(v) {}
    ASTNodeType getType() const override { return NODE_NUMBER; }
};

class Variable : public Expression {
public:
    std::string name;
    Variable(const std::string& n) : name(n) {}
    ASTNodeType getType() const override { return NODE_VARIABLE; }
};

class BinaryOp : public Expression {
public:
    std::string op; // "+", "-", "*", "/"
    std::shared_ptr<Expression> left;
    std::shared_ptr<Expression> right;
    
    BinaryOp(std::string o, std::shared_ptr<Expression> l, std::shared_ptr<Expression> r)
        : op(o), left(l), right(r) {}
    ASTNodeType getType() const override { return NODE_BINARY_OP; }
};

// Statements
class Statement : public ASTNode {};

class Assignment : public Statement {
public:
    std::string varName;
    std::shared_ptr<Expression> expression;
    
    Assignment(std::string name, std::shared_ptr<Expression> expr)
        : varName(name), expression(expr) {}
    ASTNodeType getType() const override { return NODE_ASSIGN; }
};

class PrintStmt : public Statement {
public:
    std::string varName; // Simplification: print variable only as per spec "print c"
    
    PrintStmt(std::string name) : varName(name) {}
    ASTNodeType getType() const override { return NODE_PRINT; }
};

class Program : public ASTNode {
public:
    std::vector<std::shared_ptr<Statement>> statements;
    
    void addStatement(std::shared_ptr<Statement> stmt) {
        statements.push_back(stmt);
    }
    ASTNodeType getType() const override { return NODE_PROGRAM; }
};

#endif // AST_H
