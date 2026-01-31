#include "parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), current(0) {}

Token Parser::peek() const {
    if (current >= tokens.size()) return tokens.back();
    return tokens[current];
}

Token Parser::advance() {
    if (!isAtEnd()) current++;
    return tokens[current - 1];
}

bool Parser::match(TokenType type) {
    if (isAtEnd()) return false;
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (peek().type == type) return advance();
    std::cout << "Parser Error: " << message << " at line " << peek().line << std::endl;
    exit(1);
}

bool Parser::isAtEnd() const {
    return peek().type == TOKEN_EOF;
}

std::shared_ptr<Program> Parser::parseProgram() {
    auto program = std::make_shared<Program>();
    
    while (!isAtEnd()) {
        program->addStatement(parseStatement());
    }
    return program;
}

std::shared_ptr<Statement> Parser::parseStatement() {
    // Statement -> ID = Expression | print ID
    
    if (match(TOKEN_PRINT)) {
        Token varToken = consume(TOKEN_ID, "Expect variable name after 'print'.");
        return std::make_shared<PrintStmt>(varToken.text);
    } else {
        Token varToken = consume(TOKEN_ID, "Expect variable name for assignment.");
        consume(TOKEN_ASSIGN, "Expect '=' after variable.");
        auto expr = parseExpression();
        return std::make_shared<Assignment>(varToken.text, expr);
    }
}

std::shared_ptr<Expression> Parser::parseExpression() {
    // Expression -> Term ( ( + | - ) Term )*
    auto expr = parseTerm();
    
    while (peek().type == TOKEN_PLUS || peek().type == TOKEN_MINUS) {
        std::string op = peek().type == TOKEN_PLUS ? "+" : "-";
        advance();
        auto right = parseTerm();
        expr = std::make_shared<BinaryOp>(op, expr, right);
    }
    return expr;
}

std::shared_ptr<Expression> Parser::parseTerm() {
    // Term -> Factor ( ( * | / ) Factor )*
    auto expr = parseFactor();
    
    while (peek().type == TOKEN_MUL || peek().type == TOKEN_DIV) {
        std::string op = peek().type == TOKEN_MUL ? "*" : "/";
        advance();
        auto right = parseFactor();
        expr = std::make_shared<BinaryOp>(op, expr, right);
    }
    return expr;

}

std::shared_ptr<Expression> Parser::parseFactor() {
    // Factor -> NUMBER | ID | ( Expression )
    
    if (match(TOKEN_NUMBER)) {
        return std::make_shared<Number>(std::stoi(tokens[current - 1].text));
    }
    
    if (match(TOKEN_ID)) {
        return std::make_shared<Variable>(tokens[current - 1].text);
    }
    
    // Parenthesis handling could be added here if language supported it:
    // if (match(TOKEN_LPAREN)) { auto expr = parseExpression(); consume(TOKEN_RPAREN, ".."); return expr; }
    
    std::cerr << "Parser Error: Unexpected token " << peek().toString() << " at line " << peek().line << std::endl;
    exit(1);
    return nullptr;
}
