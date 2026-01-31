#ifndef IR_H
#define IR_H

#include <string>
#include <vector>
#include <iostream>
#include "ast.h"

enum IROp {
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_ASSIGN, // result = arg1
    IR_PRINT   // print arg1
};

struct TACInstruction {
    IROp op;
    std::string arg1;
    std::string arg2;   // Empty for unary ops or assignments
    std::string result; // Target variable
    
    std::string toString() const;
};

class IRGenerator {
private:
    int tempCounter;
    std::vector<TACInstruction> instructions;
    
    std::string newTemp();
    
    // Helper to generate IR for expression and return the temp var holding result
    std::string genExpression(std::shared_ptr<Expression> expr);
    
public:
    IRGenerator();
    void generate(std::shared_ptr<Program> program);
    std::vector<TACInstruction> getInstructions() const;
    void printIR() const;
};

#endif // IR_H
