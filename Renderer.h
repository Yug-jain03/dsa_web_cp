// Renderer.h
#pragma once
#include "ASTNode.h"

class Renderer {
public:
    Renderer() {}

    // The main function
    void render(ASTNode* root);
    
private:
    // A helper function to visit specific nodes recursively
    void visit(ASTNode* node);
};