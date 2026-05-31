#pragma once

#include <string>
#include <unordered_map>

enum class TokenType {
    NUMBER, IDENTIFIER,
    LET, IF, ELSE, WHILE, PRINT, INPUT, TRUE_LITERAL, FALSE_LITERAL,
    PLUS, MINUS, STAR, SLASH,
    ASSIGN, EQ, NEQ, LT, GT, LTE, GTE,
    LPAREN, RPAREN, LBRACE, RBRACE, SEMICOLON,
    EOF_TOKEN
};

struct Token {
    TokenType type;
    std::string lexeme;
};

inline std::string TokenTypeToString(TokenType type) {
    switch(type) {
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::LET: return "LET";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";
        case TokenType::PRINT: return "PRINT";
        case TokenType::INPUT: return "INPUT";
        case TokenType::TRUE_LITERAL: return "TRUE_LITERAL";
        case TokenType::FALSE_LITERAL: return "FALSE_LITERAL";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::EQ: return "EQ";
        case TokenType::NEQ: return "NEQ";
        case TokenType::LT: return "LT";
        case TokenType::GT: return "GT";
        case TokenType::LTE: return "LTE";
        case TokenType::GTE: return "GTE";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::EOF_TOKEN: return "EOF_TOKEN";
    }
    return "UNKNOWN";
}
