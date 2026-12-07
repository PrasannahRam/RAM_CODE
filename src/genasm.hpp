#pragma once
#include <sstream>
#include "parser.hpp"
class GenAsm {
public:
    explicit GenAsm(NodeProg prog)
        : m_prog(std::move(prog)) {}
    
    
        void gen_term(const NodeTerm* term)
            {
                struct TermVisitor {
                    GenAsm& gen;

                    void operator()(const NodeTermIntLit* term_int_lit) const
                    {
                        gen.m_output << "    mov rax, " << term_int_lit->int_lit.value.value() << "\n";
                        gen.m_output << "    push rax\n";
                    }
                };
                TermVisitor visitor({ .gen = *this });
                std::visit(visitor, term->var);
            
        };
        void gen_expr(const NodeExpr* expr)
            {
                struct ExprVisitor {
                    GenAsm& gen;

                    void operator()(const NodeTerm* term) const
                    {
                        gen.gen_term(term);
                    }
                };
                ExprVisitor visitor { .gen = *this };
                std::visit(visitor, expr->var);
            }

    void gen_stmt(const NodeStmt* stmt)
    {
        struct StmtVisitor {
            GenAsm& gen;

            void operator()(const NodeStmtExit* stmt_exit) const
            {
            //     gen.m_output << "    ;; exit\n";
                gen.gen_expr(&stmt_exit->expr);
                gen.m_output << "    mov rax, 60\n";
                // gen.pop("rdi");
                gen.m_output << "    pop rdi \n";
                gen.m_output << "    syscall\n";
                gen.m_output << "    ;; /exit\n";
            }
            void operator()(const NodeStmtLet* stmt_let) const
            {
            // //     gen.m_output << "    ;; exit\n";
            //     gen.gen_expr(&stmt_exit->expr);
            //     gen.m_output << "    mov rax, 60\n";
            //     // gen.pop("rdi");
            //     gen.m_output << "    pop rdi \n";
            //     gen.m_output << "    syscall\n";
            //     gen.m_output << "    ;; /exit\n";
            }
        };
        StmtVisitor visitor({ .gen = *this });
        std::visit(visitor, stmt->var);
    }
    
    [[nodiscard]] std::string gen_prog()
    {
        m_output << "global _start\n_start:\n";

        for (const NodeStmt* stmt : m_prog.stmts) {
            std::cout<<stmt->var.index()<<std::endl;
            gen_stmt(stmt);
        }
            std::cout<<m_output.str()<<std::endl;


        m_output << "    mov rax, 60\n";
        m_output << "    mov rdi, 0\n";
        m_output << "    syscall\n";
        return m_output.str();
    }

private:
    NodeProg m_prog;
    std::stringstream m_output;
};