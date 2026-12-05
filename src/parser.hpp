#pragma once

#include <cassert>
#include <variant>
#include "lexer.hpp"

struct NodeExpr {
    Token int_lit; // Holds the number token (e.g., "69")
};

struct NodeStmtExit {
    NodeExpr expr; // Holds the expression inside pushpak(...)
};

struct NodeStmt {
    std::variant<NodeStmtExit*> var; // Holds the statement (e.g., pushpak(69))
};

struct NodeProg {
    std::vector<NodeStmt*> stmts; // Holds all statements in the file
};

class Parser {
public:
    explicit Parser(std::vector<Token> tokens)
        : m_tokens(std::move(tokens)){

        }

    std::optional<NodeExpr> parse_expr()
    {
        if (peek().has_value() && peek().value().type == TokenType::int_lit) {
            return NodeExpr { .int_lit = consume() };
        }
        return {};
    }

    std::optional<NodeStmt*> parse_stmt() 
    {
        if (peek().has_value() && peek().value().type == TokenType::exit) {
            consume();                      //consume exit
            if (peek().has_value() && peek().value().type == TokenType::open_paren)
            {   
                consume();   
                if (peek().has_value() && peek().value().type == TokenType::close_paren)
                {   
                    consume();
                    NodeExpr expr {.int_lit = Token{.type = TokenType::int_lit, .line = peek(-2).value().line, .value = "0"}};
                    NodeStmtExit* stmnt = new NodeStmtExit{.expr = expr};
                    return new NodeStmt{.var = stmnt};
                }else if (peek().has_value() && peek().value().type == TokenType::int_lit )
                {
                    NodeExpr expr = parse_expr().value();
                    if (peek().has_value() && peek().value().type == TokenType::close_paren)
                    {
                        consume();
                        return new NodeStmt{.var = new NodeStmtExit{.expr = expr}};
                        //TODO: Check next tocken is end of file or newline
                    }else{
                        std::cerr<<"Invalid Expression in line"<<
                        peek().value().line << "\n"<<"expected ')' after a pushpak"<<std::endl;
                        exit(EXIT_FAILURE);
                    }
                }
                
                else{
                    std::cerr<<"Invalid Expression in line"<<
                    peek().value().line << "\n"<<"expected pushpak() or pushpak(anka)"<<std::endl;
                    exit(EXIT_FAILURE);
                }
                
            }
            else{
                std::cerr<<"Invalid Expression in line"<<
                    peek(-1).value().line << "\n"<<"expected '(' after a pushpak"<<std::endl;
                    exit(EXIT_FAILURE);
            }
            
        }

        return {};
    }

    std::optional<NodeProg> parse_prog()
    {
        NodeProg prog;
        while (peek().has_value()) {
            if (auto stmt = parse_stmt()) {
                prog.stmts.push_back(stmt.value());
            }
            else {
                std::cerr << "Syntax Error: Invalid statement\n";
                exit(EXIT_FAILURE);
            }
        }
        return prog;
    }
private:
    [[nodiscard]] std::optional<Token> peek(const size_t offset = 0) const
    {
        if (m_index + offset >= m_tokens.size()) {
            return {};
        }
        return m_tokens.at(m_index + offset);
    }

    Token consume()
    {
        return m_tokens.at(m_index++);
    }
    const std::vector<Token> m_tokens;
    size_t m_index = 0;
};