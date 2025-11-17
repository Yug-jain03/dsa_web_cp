// # at the start of a line is a Heading (level 1).
// * (asterisk) toggles Bold.
// _ (underscore) toggles Italic.
// All other text is plain text.
// A newline is a NEWLINE.

#pragma once 

#include <string>
#include <vector>



enum class TokenType {
    HEADING,    
    STAR,       
    UNDERSCORE, 
    TEXT,     
    NEWLINE,   
    END_OF_FILE 
};

struct Token {
    TokenType type;
    std::string value; 

    Token(TokenType t, std::string v) : type(t), value(v) {}

    Token(TokenType t) : type(t), value("") {}
};
