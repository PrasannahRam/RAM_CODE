$$
\begin{align}
    [\text{Prog}] &\to [\text{Stmt}]^* \\
    [\text{Stmt}] &\to

    \begin{cases}
    [\text{Exit}] \to [\text{Expr}] \\
    [\text{Let}] \to 
        \begin{cases}
            [\text{Expr}]\\
            [\text{Token(Ident)}]\\
        \end{cases}\\
    [\text{End}] \to [\text{Token}]  \\
    [\text{Line}] \to [\text{Token}]  \\
    
    \end{cases}\\


    [\text{Expr}] &\to
    \begin{cases}
    [\text{Term}] \to 
        \begin{cases}
            [\text{Ident}]\\
            [\text{IntLit}]\\
        \end{cases}\\
    [\text{BinaryExpr}] \to 
        \begin{cases}
            [\text{Add}] \to 
            \begin{cases}
                [\text{Expr}(lhs,rhs)]\\
            \end{cases}\\
            [\text{Sub}]\\
            [\text{Mult}]\\
            [\text{Div}]\\
        \end{cases}
    
    \end{cases}\\


    [\text{Stmt}] &\to
    
    \begin{cases}
    \text{pushpak}([\text{Expr}]); \\
    \text{patra}\space\text{ident} = [\text{Expr}]; \\
    % \text{ident} = \text{[Expr]}; \\
    \end{cases}\\

    [\text{expr}] &\to \text{int\_lit}

\end{align} 

