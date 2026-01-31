#include <iostream>
#include "utils.h"
#include "lexer.h"
#include "parser.h"
#include "ir.h"
#include "optimizer.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: MiniIR <source_file>" << std::endl;
        return 1;
    }
    
    std::string sourcePath = argv[1];
    std::string source = Utils::readFile(sourcePath);
    
    std::cout << "Compiling: " << sourcePath << std::endl;
    
    // 1. Lexical Analysis
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    
    // 2. Parsing
    Parser parser(tokens);
    std::shared_ptr<Program> program = parser.parseProgram();


    
    // 3. IR Generation
    IRGenerator irGen;
    irGen.generate(program);
    
    std::cout << "\n--- IR BEFORE OPTIMIZATION ---\n";
    irGen.printIR();
    
    // 4. Optimization
    Optimizer optimizer(irGen.getInstructions());
    optimizer.optimize();
    
    std::cout << "\n--- IR AFTER OPTIMIZATION ---\n";
    optimizer.printIR();
    
    return 0;
}
