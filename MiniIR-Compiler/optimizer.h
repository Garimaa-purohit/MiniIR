#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "ir.h"
#include <vector>

class Optimizer {
private:
    std::vector<TACInstruction> instructions;
    
    bool constantFolding();
    bool constantPropagation();
    bool algebraicSimplification();
    bool deadCodeElimination();
    
    bool isNumber(const std::string& s);
    
public:
    Optimizer(const std::vector<TACInstruction>& instrs);
    void optimize();
    std::vector<TACInstruction> getInstructions() const;
    void printIR() const;
};

#endif // OPTIMIZER_H
