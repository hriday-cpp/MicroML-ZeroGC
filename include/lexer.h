#pragma once
#include <string>
#include <vector>

enum class TokenType {
    KEYWORD_LET,
    IDENTIFIER,
    NUMBER,
    EQUALS,     
    PLUS,        
    MINUS,       
    MULTIPLY,    
    END_OF_FILE,
    UNKNOWN
};

struct Token
{
    TokenType type;
    std::string value;
};

class Lexer
{
public:
    Lexer(std::string source_code);
    Token next_token();

private:
    std::string source;
    size_t position;
    char current_char();
    void advance();
    bool is_at_end();
    void skip_whitespace();
};