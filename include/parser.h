#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include "lexer.h"
#include "ast.h"

class Parser {
public:
    
    Parser(std::vector<Token> tokens);

   
    std::unique_ptr<Expr> parse();

private:
    std::vector<Token> tokens;
    size_t position;

   
    Token current_token();
    void advance();
    bool is_at_end();

  
    std::unique_ptr<Expr> parse_let();
    std::unique_ptr<Expr> parse_expression();
    std::unique_ptr<Expr> parse_primary();
};