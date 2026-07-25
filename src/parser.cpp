#include "../include/parser.h"


Parser::Parser(std::vector<Token> t) : tokens(std::move(t)), position(0) {}


Token Parser::current_token() {
    if (is_at_end()) return Token{TokenType::END_OF_FILE, ""};
    return tokens[position];
}


void Parser::advance() {
    if (!is_at_end()) position++;
}

bool Parser::is_at_end() {
    return position >= tokens.size() || tokens[position].type == TokenType::END_OF_FILE;
}



std::unique_ptr<Expr> Parser::parse() {
    if (current_token().type == TokenType::KEYWORD_LET) {
        return parse_let();
    }
    return parse_expression();
}


std::unique_ptr<Expr> Parser::parse_let() {
    advance(); 

   
    if (current_token().type != TokenType::IDENTIFIER) {
        throw std::runtime_error("Expected variable name after 'let'");
    }
    std::string var_name = current_token().value;
    advance();

    
    if (current_token().type != TokenType::EQUALS) {
        throw std::runtime_error("Expected '=' after variable name");
    }
    advance();

    
    std::unique_ptr<Expr> value_expr = parse_expression();

    
    return std::make_unique<LetBindingNode>(var_name, std::move(value_expr));
}


std::unique_ptr<Expr> Parser::parse_expression() {
    std::unique_ptr<Expr> left = parse_primary();

   
    while (current_token().type == TokenType::PLUS || 
           current_token().type == TokenType::MINUS || 
           current_token().type == TokenType::MULTIPLY) {
           
        TokenType op = current_token().type;
        advance(); 
        
        std::unique_ptr<Expr> right = parse_primary();
        left = std::make_unique<BinaryOpNode>(std::move(left), std::move(right), op);
    }

    return left;
}


std::unique_ptr<Expr> Parser::parse_primary() {
    Token t = current_token();

    if (t.type == TokenType::NUMBER) {
        advance();
        return std::make_unique<NumberNode>(std::stoi(t.value));
    }

    if (t.type == TokenType::IDENTIFIER) {
        advance();
        return std::make_unique<VariableNode>(t.value);
    }

    throw std::runtime_error("Unexpected token encountered during parsing");
}