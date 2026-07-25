#pragma once
#include <string>
#include <memory>
#include "lexer.h"


class Expr {
public:
    virtual ~Expr() = default; 
};


class NumberNode : public Expr {
public:
    int value;
    NumberNode(int val) : value(val) {}
};


class VariableNode : public Expr {
public:
    std::string name;
    VariableNode(std::string n) : name(n) {}
};


class BinaryOpNode : public Expr {
public:
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;
    TokenType op;

    BinaryOpNode(std::unique_ptr<Expr> l, std::unique_ptr<Expr> r, TokenType operator_type)
        : left(std::move(l)), right(std::move(r)), op(operator_type) {}
};


class LetBindingNode : public Expr {
public:
    std::string variable_name;
    std::unique_ptr<Expr> value;

    LetBindingNode(std::string name, std::unique_ptr<Expr> val)
        : variable_name(name), value(std::move(val)) {}
};