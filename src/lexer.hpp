#pragma once
#include <optional>
#include <string>
#include <vector>
#include <iostream>
#include "arena-allocator.hpp"

enum class TokenType {
    exit,
    ident,
    int_lit,
    open_paren,
    close_paren,
    space,
    tab,
    eq,
    let,
    eof,
    eol,
    plus,
    mult,
    minus,
    div,
};

struct Token {
    TokenType type;
    int line;
    std::optional<std::string> value {};
};

class Lexer {
public:
    explicit Lexer(std::string src)
        : m_src(std::move(src)){

        }

    std::vector<Token> tokenize(){
        std::vector<Token> tokens;
        std::string buf;
        int line_count = 1;
        while (peek().has_value()) {
            if (std::isalpha(peek().value())) {
                buf.push_back(consume());
                while (peek().has_value() && std::isalnum(peek().value())) {        // consume until a non alphabric or a non number comes
                    buf.push_back(consume());
                }
                if (buf == "pushpak") {
                    tokens.push_back({ TokenType::exit, line_count });
                    buf.clear();
                }else if (buf == "patra") {
                    tokens.push_back({ TokenType::let, line_count });
                    buf.clear();
                }
                else {
                    tokens.push_back({ TokenType::ident, line_count, buf });
                    buf.clear();
                }
            }
            else if (std::isdigit(peek().value())) {
                buf.push_back(consume());
                while (peek().has_value() && std::isdigit(peek().value())) {
                    buf.push_back(consume());
                }
                tokens.push_back({ TokenType::int_lit, line_count, buf });
                buf.clear();
            }
            else if (peek().value() == '(') {
                consume();
                tokens.push_back({ TokenType::open_paren, line_count });
            }
            else if (peek().value() == ')') {
                consume();
                tokens.push_back({ TokenType::close_paren, line_count });
            }
            else if (peek().value() == '\n') {
                consume();
                tokens.push_back({ TokenType::eol, line_count });
                line_count++;
            }
            else if(peek().value() == ' '){
                consume();
                // tokens.push_back({ TokenType::space, line_count, " " });
            }
            else if(peek().value() == '\t'){
                consume();
                tokens.push_back({ TokenType::tab, line_count, "\t" });
            }
            else if(peek().value() == '='){
                consume();
                tokens.push_back({ TokenType::eq, line_count, "=" });
            }else if (peek().value() == '+') {
                consume();
                tokens.push_back({ TokenType::plus, line_count });
            }
            else if (peek().value() == '*') {
                consume();
                tokens.push_back({ TokenType::mult, line_count });
            }
            else if (peek().value() == '-') {
                consume();
                tokens.push_back({ TokenType::minus, line_count });
            }
            else if (peek().value() == '/') {
                consume();
                tokens.push_back({ TokenType::div, line_count });
            }
            else {
                std::cerr << "Unexpected character: " << peek().value() << " at line: " << line_count << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        tokens.push_back({ TokenType::eof, line_count });
        return tokens;

    }

private:
    [[nodiscard]] std::optional<char> peek(const size_t offset = 0) const
    {
        // if (m_index  == m_src.length()) {
        //     return {};
        // }
        if (m_index + offset >= m_src.length()) {
            return {};
        }
        return m_src.at(m_index + offset);
    }

    char consume()
    {
        return m_src.at(m_index++);
    }
    const std::string m_src;
    size_t m_index = 0;
};