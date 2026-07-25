#include "../include/lexer.h"
#include <cctype>

Lexer::Lexer(std::string source_code) : source(std::move(source_code)), position(0) {}

char Lexer::current_char()
{
    if (is_at_end())
        return '\0';
    return source[position];
}

void Lexer::advance()
{
    position++;
}

bool Lexer::is_at_end()
{
    return position >= source.length();
}

void Lexer::skip_whitespace()
{
    while (std::isspace(current_char()) && !is_at_end())
    {
        advance();
    }
}

Token Lexer::next_token()
{
    skip_whitespace();

    if (is_at_end())
    {
        return Token{TokenType::END_OF_FILE, ""};
    }

    char c = current_char();

    if (std::isdigit(c))
    {
        std::string num_str = "";
        while (std::isdigit(current_char()) && !is_at_end())
        {
            num_str += current_char();
            advance();
        }
        return Token{TokenType::NUMBER, num_str};
    }

    if (std::isalpha(c))
    {
        std::string word = "";
        while ((std::isalpha(current_char()) || std::isdigit(current_char())) && !is_at_end())
        {
            word += current_char();
            advance();
        }

        if (word == "let")
        {
            return Token{TokenType::KEYWORD_LET, word};
        }
        return Token{TokenType::IDENTIFIER, word};
    }

    if (c == '=')
    {
        advance();
        return Token{TokenType::EQUALS, "="};
    }

    if (c == '+') {
        advance();
        return Token{TokenType::PLUS, "+"};
    }
    
    if (c == '-') {
        advance();
        return Token{TokenType::MINUS, "-"};
    }
    if (c == '*') {
        advance();
        return Token{TokenType::MULTIPLY, "*"};
    }

    std::string unknown_char(1, c);
    advance();
    return Token{TokenType::UNKNOWN, unknown_char};
}