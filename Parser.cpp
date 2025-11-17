// Parser.cpp
#include "Parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), currentPos(0) {}

Token Parser::peek() {
    return tokens[currentPos];
}

bool Parser::isAtEnd() {
    return peek().type == TokenType::END_OF_FILE;
}

Token Parser::advance() {
    if (!isAtEnd()) currentPos++;
    return tokens[currentPos - 1]; // Return the one we just passed
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) return false;
    return peek().type == type;
}

DocumentNode* Parser::buildAST() {
    std::cout << "--- REAL Parser: Building AST with Stack... ---" << std::endl;


    DocumentNode* document = new DocumentNode();

  
    std::stack<ASTNode*> nodeStack;
    nodeStack.push(document);

    while (!isAtEnd()) {
        Token currentToken = peek();

   
        if (currentToken.type == TokenType::HEADING) {
            advance(); // Consume '#'
            
        
            HeadingNode* heading = new HeadingNode(1);
       
            nodeStack.top()->children.push_back(heading);
            

            nodeStack.push(heading);
            continue;
        }

 
        if (currentToken.type == TokenType::NEWLINE) {
            advance(); // Consume '\n'
            
           
            
            // Keep popping until we hit the Document (Node type 0)
            while (nodeStack.top()->type != NodeType::Document) {
                nodeStack.pop();
            }
            continue;
        }

        // --- CASE 3: BOLD (*) ---
        if (currentToken.type == TokenType::STAR) {
            advance(); // Consume '*'

            // Check: Are we already inside a Bold section?
            if (nodeStack.top()->type == NodeType::Bold) {
                // Yes -> This is the CLOSING star. Pop it (Close it).
                nodeStack.pop();
            } else {
    
                if (nodeStack.top()->type == NodeType::Document) {
                    ParagraphNode* p = new ParagraphNode();
                    nodeStack.top()->children.push_back(p);
                    nodeStack.push(p);
                }
                
                // Create BoldNode, add to parent, and Push it (Open it).
                BoldNode* bold = new BoldNode();
                nodeStack.top()->children.push_back(bold);
                nodeStack.push(bold);
            }
            continue;
        }

        // --- CASE 4: ITALIC (_) ---
        if (currentToken.type == TokenType::UNDERSCORE) {
            advance(); // Consume '_'
            
            // Same logic as Bold
            if (nodeStack.top()->type == NodeType::Italic) {
                nodeStack.pop(); // Close it
            } else {
                if (nodeStack.top()->type == NodeType::Document) {
                    ParagraphNode* p = new ParagraphNode();
                    nodeStack.top()->children.push_back(p);
                    nodeStack.push(p);
                }
                ItalicNode* italic = new ItalicNode();
                nodeStack.top()->children.push_back(italic);
                nodeStack.push(italic);
            }
            continue;
        }

        // --- CASE 5: PLAIN TEXT ---
        if (currentToken.type == TokenType::TEXT) {
            Token t = advance(); // Consume text
            
            // If we are currently just inside the Document, text shouldn't float loosely.
            // Wrap it in a Paragraph.
            if (nodeStack.top()->type == NodeType::Document) {
                ParagraphNode* p = new ParagraphNode();
                nodeStack.top()->children.push_back(p);
                nodeStack.push(p);
            }

            // Add the text to whatever is on top of the stack
            // (Could be a Paragraph, a Heading, a BoldNode, etc.)
            TextNode* textNode = new TextNode(t.value);
            nodeStack.top()->children.push_back(textNode);
            continue;
        }

        // Fallback: If we don't know what it is, just skip it (safety)
        advance();
    }

    return document;
}