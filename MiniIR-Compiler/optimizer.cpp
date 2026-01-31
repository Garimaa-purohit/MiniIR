#include "optimizer.h"
#include <map>
#include <set>
#include <algorithm>
#include <iostream>

Optimizer::Optimizer(const std::vector<TACInstruction>& instrs) : instructions(instrs) {}

std::vector<TACInstruction> Optimizer::getInstructions() const {
    return instructions;
}

void Optimizer::printIR() const {
    for (const auto& instr : instructions) {
        std::cout << instr.toString() << std::endl;
    }
}

bool Optimizer::isNumber(const std::string& s) {
    if (s.empty()) return false;
    return std::all_of(s.begin(), s.end(), ::isdigit);
}

void Optimizer::optimize() {
    bool changed = true;
    while (changed) {
        changed = false;
        changed |= constantFolding();
        changed |= constantPropagation();
        changed |= algebraicSimplification();
        changed |= deadCodeElimination();
    }
}

bool Optimizer::constantFolding() {
    bool changed = false;
    for (auto& instr : instructions) {
        if (instr.op == IR_ADD || instr.op == IR_SUB || instr.op == IR_MUL || instr.op == IR_DIV) {
            if (isNumber(instr.arg1) && isNumber(instr.arg2)) {
                int v1 = std::stoi(instr.arg1);
                int v2 = std::stoi(instr.arg2);
                int result = 0;
                
                if (instr.op == IR_ADD) result = v1 + v2;
                else if (instr.op == IR_SUB) result = v1 - v2;
                else if (instr.op == IR_MUL) result = v1 * v2;
                else if (instr.op == IR_DIV) result = (v2 != 0) ? v1 / v2 : 0; // Avoid div by zero crash
                
                // Replace with assignment: result = val
                instr.op = IR_ASSIGN;
                instr.arg1 = std::to_string(result);
                instr.arg2 = "";
                changed = true;
            }
        }
    }
    return changed;
}

bool Optimizer::constantPropagation() {
    bool changed = false;
    std::map<std::string, std::string> constants;
    
    // Forward scan to find constants
    for (const auto& instr : instructions) {
        if (instr.op == IR_ASSIGN && isNumber(instr.arg1)) {
            // Only propagate if we are sure the variable doesn't change later?
            // For correct propagation in a single pass of basic blocks (which this is basically one block),
            // we can track current constant values.
            // Simpler approach for this loop-based optimizer: 
            // If we see CONSTANT ASSIGNMENT, we can replace all subsequent USES until redefinition.
            // But this function iterates all instructions.
            // Let's do a more robust approach: Single Pass Propagation
        }
    }
    
    // Better simple approach: 
    // 1. Find all variables that are assigned a constant ONCE or track their current known constant value.
    // 2. Since we don't handle control flow (loops/ifs), we can just proceed linearly.
    
    std::map<std::string, std::string> currentConstants;
    
    for (auto& instr : instructions) {
        // Replace args with constants if known
        if (!instr.arg1.empty() && currentConstants.count(instr.arg1)) {
            instr.arg1 = currentConstants[instr.arg1];
            changed = true;
        }
        if (!instr.arg2.empty() && currentConstants.count(instr.arg2)) {
            instr.arg2 = currentConstants[instr.arg2];
            changed = true;
        }
        
        // Update knowledge
        if (instr.op == IR_ASSIGN && isNumber(instr.arg1)) {
            currentConstants[instr.result] = instr.arg1;
        } else if (!instr.result.empty()) {
            // Variable modified by non-constant, remove from known constants
            currentConstants.erase(instr.result);
        }
    }
    
    return changed;
}

bool Optimizer::algebraicSimplification() {
    bool changed = false;
    for (auto& instr : instructions) {
        // x + 0 = x
        if (instr.op == IR_ADD) {
            if (instr.arg2 == "0") {
                instr.op = IR_ASSIGN;
                // instr.arg1 remains x
                instr.arg2 = "";
                changed = true;
            } else if (instr.arg1 == "0") {
                instr.op = IR_ASSIGN;
                instr.arg1 = instr.arg2;
                instr.arg2 = "";
                changed = true;
            }
        }
        // x * 1 = x
        else if (instr.op == IR_MUL) {
             if (instr.arg2 == "1") {
                instr.op = IR_ASSIGN;
                instr.arg2 = "";
                changed = true;
            } else if (instr.arg1 == "1") {
                instr.op = IR_ASSIGN;
                instr.arg1 = instr.arg2;
                instr.arg2 = "";
                changed = true;
            }
        }
    }
    return changed;
}

bool Optimizer::deadCodeElimination() {
    // 1. Mark useful variables
    // - Used in PRINT
    // - Used in computation of other useful variables
    
    std::set<std::string> useful;
    bool changed = false;
    
    // Iterate backwards
    for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
        if (it->op == IR_PRINT) {
            useful.insert(it->arg1);
        } else if (!it->result.empty()) {
            // Is the result useful?
            if (useful.count(it->result)) {
                if (!it->arg1.empty() && !isNumber(it->arg1)) useful.insert(it->arg1);
                if (!it->arg2.empty() && !isNumber(it->arg2)) useful.insert(it->arg2);
            } else {
                // Not useful! Mark for deletion
            }
        }
    }
    
    // Remove useless instructions
    auto originalSize = instructions.size();
    std::vector<TACInstruction> newInstrs;
    useful.clear(); // Re-calculate forward or just filter based on the set we built? 
    // The set built backwards is sufficient? 
    // Example: a = 1; b = a; print b
    // Backwards:
    // print b -> b useful
    // b = a -> b useful, so a useful. Keep.
    // a = 1 -> a useful. Keep.
    
    // Example: a = 1; b = 2; print a
    // Backwards:
    // print a -> a useful
    // b = 2 -> b NOT useful (not in set). REMOVE.
    // a = 1 -> a useful. Keep. 
    
    // We need to re-run the backward pass to actually filter, or just run it once to build the set? 
    // Actually, we need to be careful. 
    // Let's just do it in one pass: build set backwards, then filter.
    
    useful.clear();
    for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
        if (it->op == IR_PRINT) {
            useful.insert(it->arg1);
        } else if (!it->result.empty()) {
            if (useful.count(it->result)) {
                if (!it->arg1.empty() && !isNumber(it->arg1)) useful.insert(it->arg1);
                if (!it->arg2.empty() && !isNumber(it->arg2)) useful.insert(it->arg2);
            }
        }
    }
    
    std::vector<TACInstruction> filtered;
    for (const auto& instr : instructions) {
        if (instr.op == IR_PRINT) {
            filtered.push_back(instr);
        } else if (useful.count(instr.result)) {
            filtered.push_back(instr);
        } else {
            // It's dead code
            changed = true;
        }
    }
    
    if (changed) {
        instructions = filtered;
    }
    
    return changed;
}
