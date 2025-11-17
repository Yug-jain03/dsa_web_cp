#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "Token.h"
#include "ASTNode.h"
#include "Lexer.h"
#include "Parser.h"
#include "Renderer.h"

std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        exit(1);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename.txt>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string fileContent = readFile(filename);

    Lexer lexer(fileContent);
    std::vector<Token> tokens = lexer.tokenize();

    Parser parser(tokens);
    DocumentNode* astRoot = parser.buildAST();

    Renderer renderer;
    renderer.render(astRoot);

    delete astRoot;
    std::cout << "\n--- Cleanup: AST memory freed. ---" << std::endl;

    return 0;
}