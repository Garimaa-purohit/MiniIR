#include "ir.h"
#include <sstream>

std::string TACInstruction::toString() const {
    std::string opStr;
    switch(op) {
        case IR_ADD: opStr = "+"; break;
        case IR_SUB: opStr = "-"; break;
        case IR_MUL: opStr = "*"; break;
        case IR_DIV: opStr = "/"; break;
        case IR_ASSIGN: return result + " = " + arg1;
        case IR_PRINT: return "print " + arg1;
    }
    return result + " = " + arg1 + " " + opStr + " " + arg2;
}

IRGenerator::IRGenerator() : tempCounter(1) {}

std::string IRGenerator::newTemp() {
    return "t" + std::to_string(tempCounter++);
}

std::vector<TACInstruction> IRGenerator::getInstructions() const {
    return instructions;
}

void IRGenerator::printIR() const {
    for (const auto& instr : instructions) {
        std::cout << instr.toString() << std::endl;
    }
}

std::string IRGenerator::genExpression(std::shared_ptr<Expression> expr) {
    if (expr->getType() == NODE_NUMBER) {
        return std::to_string(std::static_pointer_cast<Number>(expr)->value);
    }
    
    if (expr->getType() == NODE_VARIABLE) {
        return std::static_pointer_cast<Variable>(expr)->name;
    }
    
    if (expr->getType() == NODE_BINARY_OP) {
        auto binOp = std::static_pointer_cast<BinaryOp>(expr);
        std::string left = genExpression(binOp->left);
        std::string right = genExpression(binOp->right);
        std::string temp = newTemp();
        
        IROp opCode;
        if (binOp->op == "+") opCode = IR_ADD;
        else if (binOp->op == "-") opCode = IR_SUB;
        else if (binOp->op == "*") opCode = IR_MUL;
        else if (binOp->op == "/") opCode = IR_DIV;
        
        instructions.push_back({opCode, left, right, temp});
        return temp;
    }
    
    return ""; // Should not reach here
}

void IRGenerator::generate(std::shared_ptr<Program> program) {
    for (auto stmt : program->statements) {
        if (stmt->getType() == NODE_ASSIGN) {
            auto assign = std::static_pointer_cast<Assignment>(stmt);
            std::string rhs = genExpression(assign->expression);
            // Optimization: If RHS is just a variable or number, we can generate a direct assignment
            // But for structure, we might have an explicit ASSIGN op.
            // Let's generate explicit assignment: var = rhs
            instructions.push_back({IR_ASSIGN, rhs, "", assign->varName});
        }
        else if (stmt->getType() == NODE_PRINT) {
            auto printStmt = std::static_pointer_cast<PrintStmt>(stmt);
            instructions.push_back({IR_PRINT, printStmt->varName, "", ""});
        }
    }
}
