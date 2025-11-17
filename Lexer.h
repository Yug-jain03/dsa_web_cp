// Lexer.h
#pragma once
#include "Token.h"
#include <string>
#include <vector>

class Lexer {
public:
    Lexer(const std::string& source);
    
    std::vector<Token> tokenize(); 

private:
    std::string source;
    int currentPos;
    char currentChar;      
    bool atLineStart;      

    // Helper functions
    void advance();       
    char peek();      
    bool isAtEnd();      
    Token readTextToken(); 
};