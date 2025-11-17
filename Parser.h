// Parser.h
#pragma once
#include "Token.h"
#include "ASTNode.h"
#include <vector>
#include <stack> // <--- IMPORTANT: We are adding the Stack library

class Parser {
public:
    Parser(const std::vector<Token>& tokens);

    // The main function we will build
    DocumentNode* buildAST();

private:
    std::vector<Token> tokens;
    int currentPos;

    // --- Helper functions ---
    Token peek();           // Look at current token
    Token advance();        // Move to next token
    bool isAtEnd();         // Are we done?
    bool check(TokenType type); // Check if current matches type
};