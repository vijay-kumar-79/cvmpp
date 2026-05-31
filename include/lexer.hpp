#pragma once

#include "token.hpp"
#include <vector>
#include <string>

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t pos;

    char peek() const;
    char advance();
    bool isAtEnd() const;
    bool match(char expected);
    void skipWhitespace();
};
