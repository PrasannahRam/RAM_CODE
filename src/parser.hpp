#pragma once

#include <cassert>
#include <variant>
#include "lexer.hpp"




struct NodeTermIntLit {
    Token int_lit; // Holds the number token (e.g., "69")
};

struct NodeTermIdent {
    Token ident; // Holds the identifier token (e.g., "x")
};

struct NodeTerm {
    std::variant<NodeTermIntLit*,NodeTermIdent*> var;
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

struct NodeStmtEnd {
    Token eof; // Represents the end of a File (e.g., newline or EOF)
};

struct NodeStmtLine {
    Token eol; // Represents the end of a File (e.g., newline or EOF)
};

struct NodeStmt {
    std::variant<NodeStmtExit*,NodeStmtLet*,NodeStmtEnd*,NodeStmtLine*> var; // Holds the statement (e.g., pushpak(69))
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
        if (peek().value().type == TokenType::int_lit) {
            NodeTermIntLit* term_int_lit = new NodeTermIntLit{.int_lit = consume()};
            NodeTerm* term = new NodeTerm{.var = term_int_lit};
            return NodeExpr{.var = term};
        }
        if (peek().value().type == TokenType::ident) {
            NodeTermIdent* term_ident = new NodeTermIdent{.ident = consume()};
            NodeTerm* term = new NodeTerm{.var = term_ident};
            return NodeExpr{.var = term};
        }
        return {};
    };

    void error_expected(const std::string& msg) const
    {
        std::cerr << "[Parse Error] Expected " << msg << " on line " << peek(-1).value().line << std::endl;
        exit(EXIT_FAILURE);
    };

    bool isLineEnd(int offset=0) 
    {
        if ((peek(offset).has_value() && peek(offset).value().type == TokenType::eof) || (peek(offset).value().type == TokenType::eol)) {
            consume();
            return true;
        }else{
            return false;
        }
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
                    return new NodeStmt{.var = new NodeStmtExit{.expr = NodeExpr{.var = new NodeTerm{.var = new NodeTermIntLit{.int_lit = expr_token}}}}};
                    // NodeTermIntLit* term_int_lit = new NodeTermIntLit{.int_lit = expr_token};
                    // NodeTerm* term = new NodeTerm{.var = term_int_lit};
                    // NodeExpr expr {.var = term};
                    // NodeStmtExit* stmnt = new NodeStmtExit{.expr = expr};
                }else if (peek().has_value() && (peek().value().type == TokenType::int_lit || peek().value().type == TokenType::ident))
                {
                    NodeExpr expr = parse_expr().value();
                    if ((peek().has_value() && peek().value().type == TokenType::close_paren) && (peek(1).has_value() && isLineEnd(1) == true))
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
                    peek().value().line << "\n"<<"expected pushpak() or pushpak(patra)"<<std::endl;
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
                    const auto expr = parse_expr();
                    if((expr.has_value()) && (peek().has_value() && isLineEnd() == true)){
                        return new NodeStmt{.var = new NodeStmtLet{.ident= ident, .expr= expr.value()}};
                    }
                    else{
                        std::cerr<<"Invalid Expression in line"<<
                        peek().value().line << "\n"<<"expected an expression after '=' in a patra statement"<<std::endl;
                        exit(EXIT_FAILURE);
                    }
                }
                std::cerr<<"Invalid Usage of 'patra' in line"<<
                    peek(-1).value().line << "\n"<<"Ex: patra x = 5 "<<std::endl;
                    exit(EXIT_FAILURE);
                
            }
        }
        if (peek().has_value() && peek().value().type == TokenType::eol) {
            consume();
            return new NodeStmt{.var = new NodeStmtLine{.eol = peek(-1).value()}};
        }
        if(peek().has_value() && peek().value().type == TokenType::eof){
            consume();
            return {new NodeStmt{.var = new NodeStmtEnd{.eof = peek(-1).value()}}};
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
                std::cerr << "Syntax Error: in line: "<<peek().value().line<<std::endl;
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