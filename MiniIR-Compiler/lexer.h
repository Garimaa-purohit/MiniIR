#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum TokenType {
    TOKEN_ID,       // Variable names
    TOKEN_NUMBER,   // Integers
    TOKEN_ASSIGN,   // =
    TOKEN_PLUS,     // +
    TOKEN_MINUS,    // -
    TOKEN_MUL,      // *
    TOKEN_DIV,      // /
    TOKEN_PRINT,    // print keyword
    TOKEN_EOF,      // End of file
    TOKEN_UNKNOWN   // Error
};

struct Token {
    TokenType type;
    std::string text;
    int line;
    
    std::string toString() const;
};

class Lexer {
private:
    std::string source;
    size_t pos;
    int line;
    
    char peek() const;
    char advance();
    bool isAtEnd() const;
    void skipWhitespace();
    
public:
    Lexer(const std::string& src);
    std::vector<Token> tokenize();
};

#endif // LEXER_H
