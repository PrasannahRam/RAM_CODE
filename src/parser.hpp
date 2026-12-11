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

struct NodeExpr;

struct NodeBinExprAdd {
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprMulti {
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprSub {
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprDiv {
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExpr {
    std::variant<NodeBinExprAdd*, NodeBinExprMulti*, NodeBinExprSub*, NodeBinExprDiv*> var;
};

struct NodeTermParen {
    NodeExpr* expr;
};

struct NodeTerm {
    std::variant<NodeTermIntLit*,NodeTermIdent*,NodeTermParen*> var;
};

struct NodeExpr {
    std::variant<NodeTerm*, NodeBinExpr*> var;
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

inline std::optional<int> bin_prec(const TokenType type)
{
    switch (type) {
    case TokenType::minus:
    case TokenType::plus:
        return 0;
    case TokenType::div:
    case TokenType::mult:
        return 1;
    default:
        return {};
    }
}

class Parser {
public:
    explicit Parser(std::vector<Token> tokens)
        : m_tokens(std::move(tokens)){

        }

    std::optional<NodeTerm*> parse_term() // NOLINT(*-no-recursion)
    {
        if (auto int_lit = try_consume(TokenType::int_lit)) {
            auto term_int_lit = m_allocator.emplace<NodeTermIntLit>(int_lit.value());
            auto term = m_allocator.emplace<NodeTerm>(term_int_lit);
            return term;
        }
        if (auto ident = try_consume(TokenType::ident)) {
            auto expr_ident = m_allocator.emplace<NodeTermIdent>(ident.value());
            auto term = m_allocator.emplace<NodeTerm>(expr_ident);
            return term;
        }
        if (const auto open_paren = try_consume(TokenType::open_paren)) {
            auto expr = parse_expr();
            if (!expr.has_value()) {
                error_expected("expression");
            }
            try_consume_err(TokenType::close_paren);
            auto term_paren = m_allocator.emplace<NodeTermParen>(expr.value());
            auto term = m_allocator.emplace<NodeTerm>(term_paren);
            return term;
        }
        return {};
    }



    std::optional<NodeExpr*> parse_expr(const int min_prec = 0)
    {   std::optional<NodeTerm*> term_lhs = parse_term();
        if (!term_lhs.has_value()) {
            return {};
        }
        auto expr_lhs = m_allocator.emplace<NodeExpr>(term_lhs.value());

        while (true) {
            std::optional<Token> curr_tok = peek();
            std::optional<int> prec;
            if (curr_tok.has_value()) {
                prec = bin_prec(curr_tok->type);
                if (!prec.has_value() || prec < min_prec) {
                    break;
                }
            }
            else {
                break;
            }
            const auto [type, line, value] = consume();
            const int next_min_prec = prec.value() + 1;
            auto expr_rhs = parse_expr(next_min_prec);
            if (!expr_rhs.has_value()) {
                error_expected("expression");
            }
            auto expr = m_allocator.emplace<NodeBinExpr>();
            auto expr_lhs2 = m_allocator.emplace<NodeExpr>();
            if (type == TokenType::plus) {
                expr_lhs2->var = expr_lhs->var;
                auto add = m_allocator.emplace<NodeBinExprAdd>(expr_lhs2, expr_rhs.value());
                expr->var = add;
            }
            else if (type == TokenType::mult) {
                expr_lhs2->var = expr_lhs->var;
                auto multi = m_allocator.emplace<NodeBinExprMulti>(expr_lhs2, expr_rhs.value());
                expr->var = multi;
            }
            else if (type == TokenType::minus) {
                expr_lhs2->var = expr_lhs->var;
                auto sub = m_allocator.emplace<NodeBinExprSub>(expr_lhs2, expr_rhs.value());
                expr->var = sub;
            }
            else if (type == TokenType::div) {
                expr_lhs2->var = expr_lhs->var;
                auto div = m_allocator.emplace<NodeBinExprDiv>(expr_lhs2, expr_rhs.value());
                expr->var = div;
            }
            else {
                assert(false); // Unreachable;
            }
            expr_lhs->var = expr;
        }
        return expr_lhs;
    }
    //     if (peek().value().type == TokenType::int_lit) {
    //         NodeTermIntLit* term_int_lit = m_allocator.allocate<NodeTermIntLit>();
    //         term_int_lit->int_lit = consume();
    //         // NodeTermIntLit* term_int_lit = new NodeTermIntLit{.int_lit = consume()};
    //         NodeTerm* term = m_allocator.allocate<NodeTerm>();
    //         term->var = term_int_lit;
    //         NodeExpr* expr = m_allocator.allocate<NodeExpr>();
    //         expr->var = term;
    //         return expr;
    //     }
    //     if (peek().value().type == TokenType::ident) {
    //         NodeTermIdent* term_ident = m_allocator.allocate<NodeTermIdent>();
    //         term_ident->ident = consume();
    //         NodeTerm* term = m_allocator.allocate<NodeTerm>();
    //         term->var = term_ident;
    //         NodeExpr* expr = m_allocator.allocate<NodeExpr>();
    //         expr->var = term;
    //         return expr;
    //     }
    //     return {};
    // };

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
                    NodeExpr* expr = parse_expr().value();
                    if ((peek().has_value() && peek().value().type == TokenType::close_paren) && (peek(1).has_value() && isLineEnd(1) == true))
                    {
                        consume();
                        NodeStmtExit* stmnt = m_allocator.allocate<NodeStmtExit>();
                        stmnt->expr = *expr;
                        NodeStmt* stmt = m_allocator.allocate<NodeStmt>();
                        stmt->var = stmnt;
                        return stmt;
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
                    std::optional<NodeExpr*> expr = parse_expr();
                    if(expr.has_value() && (peek().has_value() && isLineEnd() == true)){
                        NodeStmtLet* statlet = m_allocator.allocate<NodeStmtLet>();
                        statlet->ident = ident;
                        statlet->expr = *expr.value();
                        NodeStmt* stmt = m_allocator.allocate<NodeStmt>();
                        stmt->var = statlet;
                        return stmt;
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

    Token try_consume_err(const TokenType type)
    {
        if (peek().has_value() && peek().value().type == type) {
            return consume();
        }
        error_expected(std::to_string(static_cast<int>(type)));
        return {};
    }

    std::optional<Token> try_consume(const TokenType type)
    {
        if (peek().has_value() && peek().value().type == type) {
            return consume();
        }
        return {};
    }

    std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::int_lit:     return "int_lit";
        case TokenType::open_paren:  return "open_paren";
        case TokenType::close_paren: return "close_paren";
        case TokenType::exit:        return "exit";
        case TokenType::ident:       return "ident";
        case TokenType::space:       return "space";
        case TokenType::tab:         return "tab";
        case TokenType::eq:          return "eq";
        case TokenType::let:         return "let";
        case TokenType::eof:         return "eof";
        case TokenType::eol:         return "eol";
        case TokenType::plus:        return "plus";
        case TokenType::mult:        return "mult";
        case TokenType::minus:       return "minus";
        case TokenType::div:         return "div";

        default:                     return "unknown";
    }
}
    Token consume()
    {   
        std::cout<<tokenTypeToString(peek().value().type)<<std::endl;
        return m_tokens.at(m_index++);
    }

    
    const std::vector<Token> m_tokens;
    size_t m_index = 0;
    ArenaAllocator m_allocator = ArenaAllocator(4 * 1024 * 1024); // 4 MB arena allocator
};