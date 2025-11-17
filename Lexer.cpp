// Lexer.cpp
#include "Lexer.h"
#include <iostream> 
Lexer::Lexer(const std::string& source) 
    : source(source), currentPos(0), atLineStart(true) {
    
    if (source.empty()) {
        currentChar = '\0'; 
    } else {
        currentChar = source[currentPos];
    }
}

bool Lexer::isAtEnd() {
    return currentPos >= source.length();
}

void Lexer::advance() {
    currentPos++;
    if (!isAtEnd()) {
        currentChar = source[currentPos];
    } else {
        currentChar = '\0'; 
    }
}

char Lexer::peek() {
    return currentChar;
}

Token Lexer::readTextToken() {
    std::string textValue;
    while (!isAtEnd() && 
           peek() != '*' && 
           peek() != '_' && 
           peek() != '#' && 
           peek() != '\n') 
    {
        textValue += peek();
        advance();
    }
    return Token(TokenType::TEXT, textValue);
}


std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    std::cout << "--- REAL Lexer: Tokenizing input... ---" << std::endl; 

    while (!isAtEnd()) {
        char c = peek();

        if (c == ' ' || c == '\t' || c == '\r') {
            advance();
            continue;
        }

        if (c == '#' && atLineStart) {
            tokens.push_back(Token(TokenType::HEADING));
            advance();
            atLineStart = false; 
            continue;
        }

        if (c == '*') {
            tokens.push_back(Token(TokenType::STAR));
            advance();
            atLineStart = false;
            continue;
        }

       
        if (c == '_') {
            tokens.push_back(Token(TokenType::UNDERSCORE));
            advance();
            atLineStart = false;
            continue;
        }

  
        if (c == '\n') {
            tokens.push_back(Token(TokenType::NEWLINE));
            advance();
            atLineStart = true; 
            continue;
        }

        tokens.push_back(readTextToken());
        atLineStart = false;
    }
    tokens.push_back(Token(TokenType::END_OF_FILE));
    
    for (const auto& token : tokens) {
        if (token.type == TokenType::TEXT) {
            std::cout << "  Token(TEXT, \"" << token.value << "\")" << std::endl;
        } else if (token.type == TokenType::NEWLINE) {
            std::cout << "  Token(NEWLINE)" << std::endl;
        } else if (token.type == TokenType::STAR) {
            std::cout << "  Token(STAR)" << std::endl;
        } else if (token.type == TokenType::HEADING) {
            std::cout << "  Token(HEADING)" << std::endl;
        }
    }
    
    return tokens;
}