#include "lexer.hpp"
#include <cctype>

Lexer::Lexer(const std::string& source) : source(source), pos(0) {}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return source[pos];
}

char Lexer::advance() {
    return source[pos++];
}

bool Lexer::isAtEnd() const {
    return pos >= source.length();
}

bool Lexer::match(char expected) {
    if (isAtEnd() || source[pos] != expected) return false;
    pos++;
    return true;
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (c == ' ' || c == '\r' || c == '\t' || c == '\n') {
            advance();
        } else {
            break;
        }
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!isAtEnd()) {
        skipWhitespace();
        if (isAtEnd()) break;

        char c = advance();

        if (std::isdigit(c)) {
            std::string num(1, c);
            while (!isAtEnd() && std::isdigit(peek())) {
                num += advance();
            }
            tokens.push_back({TokenType::NUMBER, num});
        }
        else if (std::isalpha(c) || c == '_') {
            std::string ident(1, c);
            while (!isAtEnd() && (std::isalnum(peek()) || peek() == '_')) {
                ident += advance();
            }

            if (ident == "let") tokens.push_back({TokenType::LET, ident});
            else if (ident == "if") tokens.push_back({TokenType::IF, ident});
            else if (ident == "else") tokens.push_back({TokenType::ELSE, ident});
            else if (ident == "while") tokens.push_back({TokenType::WHILE, ident});
            else if (ident == "print") tokens.push_back({TokenType::PRINT, ident});
            else if (ident == "input") tokens.push_back({TokenType::INPUT, ident});
            else if (ident == "true") tokens.push_back({TokenType::TRUE_LITERAL, ident});
            else if (ident == "false") tokens.push_back({TokenType::FALSE_LITERAL, ident});
            else tokens.push_back({TokenType::IDENTIFIER, ident});
        }
        else {
            switch (c) {
                case '+': tokens.push_back({TokenType::PLUS, "+"}); break;
                case '-': tokens.push_back({TokenType::MINUS, "-"}); break;
                case '*': tokens.push_back({TokenType::STAR, "*"}); break;
                case '/': tokens.push_back({TokenType::SLASH, "/"}); break;
                case '(': tokens.push_back({TokenType::LPAREN, "("}); break;
                case ')': tokens.push_back({TokenType::RPAREN, ")"}); break;
                case '{': tokens.push_back({TokenType::LBRACE, "{"}); break;
                case '}': tokens.push_back({TokenType::RBRACE, "}"}); break;
                case ';': tokens.push_back({TokenType::SEMICOLON, ";"}); break;
                case '=':
                    if (match('=')) tokens.push_back({TokenType::EQ, "=="});
                    else tokens.push_back({TokenType::ASSIGN, "="});
                    break;
                case '!':
                    if (match('=')) tokens.push_back({TokenType::NEQ, "!="});
                    break;
                case '<':
                    if (match('=')) tokens.push_back({TokenType::LTE, "<="});
                    else tokens.push_back({TokenType::LT, "<"});
                    break;
                case '>':
                    if (match('=')) tokens.push_back({TokenType::GTE, ">="});
                    else tokens.push_back({TokenType::GT, ">"});
                    break;
                default:
                    // Ignore unknown characters for now
                    break;
            }
        }
    }

    tokens.push_back({TokenType::EOF_TOKEN, ""});
    return tokens;
}
