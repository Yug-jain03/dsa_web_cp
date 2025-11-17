// ASTNode.h
#pragma once

#include <string>
#include <vector>
#include <memory> 

enum class NodeType {
    Document,
    Heading,
    Paragraph,
    Bold,
    Italic,
    Text
};


class ASTNode {
public:
    NodeType type;
    std::vector<ASTNode*> children; 

    ASTNode(NodeType t) : type(t) {}

   
    virtual ~ASTNode() {
       
        for (ASTNode* child : children) {
            delete child;
        }
    }
};

class DocumentNode : public ASTNode {
public:
    DocumentNode() : ASTNode(NodeType::Document) {}
};


class TextNode : public ASTNode {
public:
    std::string text;
    TextNode(std::string t) : ASTNode(NodeType::Text), text(t) {}
};

class HeadingNode : public ASTNode {
public:
    int level; 
    HeadingNode(int l) : ASTNode(NodeType::Heading), level(l) {}
};

class BoldNode : public ASTNode {
public:
   
    BoldNode() : ASTNode(NodeType::Bold) {}
};

class ItalicNode : public ASTNode {
public:
    
    ItalicNode() : ASTNode(NodeType::Italic) {}
};


class ParagraphNode : public ASTNode {
public:

    ParagraphNode() : ASTNode(NodeType::Paragraph) {}
};