#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"
#include <vector>
#include <memory>

class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    
    Token peek() const;
    Token advance();
    bool match(TokenType type);
    Token consume(TokenType type, const std::string& message);
    bool isAtEnd() const;
    
public:
    Parser(const std::vector<Token>& tokens);
    std::shared_ptr<Program> parseProgram();
    
    // Recursive Descent Methods
    std::shared_ptr<Statement> parseStatement();
    std::shared_ptr<Expression> parseExpression();
    std::shared_ptr<Expression> parseTerm();
    std::shared_ptr<Expression> parseFactor();
};

#endif // PARSER_H
