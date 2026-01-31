#include "lexer.h"
#include <cctype>
#include <iostream>

std::string Token::toString() const {
    switch(type) {
        case TOKEN_ID: return "ID(" + text + ")";
        case TOKEN_NUMBER: return "NUM(" + text + ")";
        case TOKEN_ASSIGN: return "ASSIGN";
        case TOKEN_PLUS: return "PLUS";
        case TOKEN_MINUS: return "MINUS";
        case TOKEN_MUL: return "MUL";
        case TOKEN_DIV: return "DIV";
        case TOKEN_PRINT: return "PRINT";
        case TOKEN_EOF: return "EOF";
        default: return "UNKNOWN";
    }
}

Lexer::Lexer(const std::string& src) : source(src), pos(0), line(1) {}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return source[pos];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    return source[pos++];
}

bool Lexer::isAtEnd() const {
    return pos >= source.length();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (c == ' ' || c == '\r' || c == '\t') {
            advance();
        } else if (c == '\n') {
            line++;
            advance();
        } else {
            break;
        }
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (!isAtEnd()) {
        skipWhitespace();
        if (isAtEnd()) break;
        
        char c = peek();
        
        if (isalpha(c)) {
            // Identifier or Keyword
            std::string text;
            while (isalnum(peek()) || peek() == '_') {
                text += advance();
            }
            
            if (text == "print") {
                tokens.push_back({TOKEN_PRINT, text, line});
            } else {
                tokens.push_back({TOKEN_ID, text, line});
            }
        } else if (isdigit(c)) {
            // Number
            std::string text;
            while (isdigit(peek())) {
                text += advance();
            }
            tokens.push_back({TOKEN_NUMBER, text, line});
        } else {
            // Operators and Symbols
            advance(); // consume the char
            switch (c) {
                case '+': tokens.push_back({TOKEN_PLUS, "+", line}); break;
                case '-': tokens.push_back({TOKEN_MINUS, "-", line}); break;
                case '*': tokens.push_back({TOKEN_MUL, "*", line}); break;
                case '/': tokens.push_back({TOKEN_DIV, "/", line}); break;
                case '=': tokens.push_back({TOKEN_ASSIGN, "=", line}); break;
                default:
                    std::cerr << "Lexer Error: Unknown character '" << c << "' at line " << line << std::endl;
                    // Usually we might throw or exit, but let's just ignore for toy compiler
            }
        }
    }
    
    tokens.push_back({TOKEN_EOF, "", line});
    return tokens;
}
