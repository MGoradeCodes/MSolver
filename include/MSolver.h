#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include <deque>

enum class TokenType
{
    NUMBER,
    IDENTIFIER,
    FUNCTION,
    PLUS,
    MINUS,
    UNARY_MINUS,
    UNARY_PLUS,
    MULTIPLY,
    DIVIDE,
    MODULO,
    POWER,
    LEFT_PAREN,
    RIGHT_PAREN,
    COMMA,
    INVALID,
    END
};

struct Token
{
    TokenType type;
    std::string value;
};

std::vector<Token> tokenize(std::string s);
double evaluateRPN(const std::deque<Token>& rpn);
std::deque<Token> shuntingYard(const std::vector<Token>& tokens);