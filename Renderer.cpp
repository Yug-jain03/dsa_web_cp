// Renderer.cpp
#include "Renderer.h"
#include <iostream>

void Renderer::render(ASTNode* root) {
    std::cout << "--- REAL Renderer: Walking the AST... ---" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    visit(root);
    std::cout << "\n----------------------------------------" << std::endl;
}

void Renderer::visit(ASTNode* node) {
    if (!node) return;

    // 1. Handle the Start of a Node (Pre-order)
    //    Set colors, print newlines, or start styling.
    
    switch (node->type) {
        case NodeType::Document:
            // Do nothing specific for the document root
            break;
            
        case NodeType::Heading:
            // Cyan color + Bold + Underline for headings
            std::cout << "\n\n\033[1;4;36m"; 
            // (Note: On some Windows terminals, colors might look different)
            break;
            
        case NodeType::Paragraph:
            std::cout << "\n"; // Paragraphs start on a new line
            break;
            
        case NodeType::Bold:
            // ANSI Code for Bold (Bright White)
            std::cout << "\033[1m";
            break;
            
        case NodeType::Italic:
            // ANSI Code for Italic (Use Yellow text as a fallback for visibility)
            std::cout << "\033[33m"; 
            break;
            
        case NodeType::Text:
            // Cast the generic ASTNode* to a TextNode* to access the .text field
            TextNode* t = static_cast<TextNode*>(node);
            std::cout << t->text;
            break;
    }

    // 2. Recursively Visit Children (The "Traversal")
    for (ASTNode* child : node->children) {
        visit(child);
    }

    // 3. Handle the End of a Node (Post-order)
    //    Reset colors or formatting.
    
    switch (node->type) {
        case NodeType::Heading:
            // Reset all formatting (\033[0m)
            std::cout << "\033[0m\n";
            break;
            
        case NodeType::Bold:
            std::cout << "\033[0m";
            break;
            
        case NodeType::Italic:
            std::cout << "\033[0m";
            break;
            
        case NodeType::Paragraph:
            std::cout << "\n";
            break;
            
        default:
            break;
    }
}