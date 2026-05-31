#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"
#include "ast_printer.hpp"

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + path);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: cvm++ <file.cvm> [--tokens] [--ast] [--bytecode]" << std::endl;
        return 1;
    }

    std::string filePath = argv[1];
    bool printTokens = false;
    bool printAST = false;
    bool printBytecode = false;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--tokens") printTokens = true;
        else if (arg == "--ast") printAST = true;
        else if (arg == "--bytecode") printBytecode = true;
    }

    try {
        std::string source = readFile(filePath);

        // 1. Lexer
        Lexer lexer(source);
        std::vector<Token> tokens = lexer.tokenize();

        if (printTokens) {
            std::cout << "=== TOKENS ===" << std::endl;
            for (const auto& token : tokens) {
                std::cout << TokenTypeToString(token.type) << " ('" << token.lexeme << "')" << std::endl;
            }
            std::cout << std::endl;
        }

        // 2. Parser
        Parser parser(tokens);
        std::vector<std::unique_ptr<Stmt>> ast = parser.parse();

        if (printAST) {
            std::cout << "=== AST ===" << std::endl;
            ASTPrinter printer;
            printer.print(ast);
            std::cout << std::endl;
        }

        // 3. Compiler
        Compiler compiler;
        Bytecode bytecode = compiler.compile(ast);

        if (printBytecode) {
            std::cout << "=== BYTECODE ===" << std::endl;
            for (size_t i = 0; i < bytecode.size(); ++i) {
                const auto& instr = bytecode[i];
                std::cout << i << ": " << OpcodeToString(instr.opcode);
                if (std::holds_alternative<int>(instr.operand)) {
                    std::cout << " " << std::get<int>(instr.operand);
                } else if (std::holds_alternative<std::string>(instr.operand)) {
                    std::cout << " " << std::get<std::string>(instr.operand);
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
        }

        // 4. Virtual Machine
        VM vm;
        vm.execute(bytecode);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
