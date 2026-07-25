#include <iostream>
#include <cassert>
#include "../include/lexer.h"

int main() {
    std::cout << "Running Lexer Tests...\n";

    Lexer lexer("let x = 42");
    
    
    Token t1 = lexer.next_token();
    assert(t1.type == TokenType::KEYWORD_LET);
    
   
    Token t2 = lexer.next_token();
    assert(t2.type == TokenType::IDENTIFIER);
    assert(t2.value == "x");
    
   
    Token t3 = lexer.next_token();
    assert(t3.type == TokenType::EQUALS);
    
   
    Token t4 = lexer.next_token();
    assert(t4.type == TokenType::NUMBER);
    assert(t4.value == "42");

    std::cout << "Lexer Tests Passed Successfully!\n";
    return 0;
}