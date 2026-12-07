#pragma once

#include <cassert>
#include <variant>
#include "lexer.hpp"




struct NodeTermIntLit {
    Token int_lit; // Holds the number token (e.g., "69")
};

struct NodeTerm {
    std::variant<NodeTermIntLit*> var;
};

struct NodeExpr {
    std::variant<NodeTerm*> var;
};

struct NodeStmtExit {
    NodeExpr expr; // Holds the expression inside pushpak(...)
};

struct NodeStmtLet {
    Token ident;
    NodeExpr expr;
};

struct NodeStmt {
    std::variant<NodeStmtExit*,NodeStmtLet*> var; // Holds the statement (e.g., pushpak(69))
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
            NodeTermIntLit* term_int_lit = new NodeTermIntLit{.int_lit = consume()};
            NodeTerm* term = new NodeTerm{.var = term_int_lit};
            return NodeExpr{.var = term};
        }
        return {};
    }

    void error_expected(const std::string& msg) const
    {
        std::cerr << "[Parse Error] Expected " << msg << " on line " << peek(-1).value().line << std::endl;
        exit(EXIT_FAILURE);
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
                    Token expr_token = Token{.type = TokenType::int_lit, .line = peek(-2).value().line, .value = "0"};
                    NodeTermIntLit* term_int_lit = new NodeTermIntLit{.int_lit = expr_token};
                    NodeTerm* term = new NodeTerm{.var = term_int_lit};
                    NodeExpr expr {.var = term};
                    NodeStmtExit* stmnt = new NodeStmtExit{.expr = expr};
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
        if(peek().has_value() && peek().value().type == TokenType::let ){
            consume();
            
            if(peek().has_value() && peek().value().type == TokenType::ident){
                Token ident = consume();
                if(peek().has_value() && peek().value().type == TokenType::eq){
                    consume();
                    if(const auto expr = parse_expr()){
                        return new NodeStmt{.var = new NodeStmtLet{.ident= ident, .expr= expr.value()}};
                    }
                    error_expected("expression");
                }
                std::cerr<<"Invalid Usage of 'patra' in line"<<
                    peek(-1).value().line << "\n"<<"Ex: patra x = 5 "<<std::endl;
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
                std::cerr << "Syntax Error: Invalid statement\n In line: "<<peek().value().line<<std::endl;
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