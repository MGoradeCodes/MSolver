#include <MSolver.h>

#include <iostream>

#include<cmath>
#include <unordered_map>
#include <functional>

using TT = TokenType;

constexpr double PI = 3.14159265358979323846;

double degreesToRadians(double degree) {
    return degree * (PI / 180.0);
}

double radiansToDegrees(double radians) {
    return radians * (180.0 / PI);
}

// Math stuff....
const std::unordered_map<std::string, std::function<double(double)>> mathFunctions = {
    {"sin",   [](double x) { return std::sin(degreesToRadians(x)); }},
    {"cos",   [](double x) { return std::cos(degreesToRadians(x)); }},
    {"tan",   [](double x) {
        if (std::fmod(std::abs(x), 180.0) == 90.0) {
            throw std::runtime_error("Tangent undefined at 90 + 180k degrees");
        }
        return std::tan(degreesToRadians(x));
    }},
    {"asin",  [](double x) {
        if (x < -1.0 || x > 1.0) throw std::runtime_error("asin domain error: input must be in [-1, 1]");
        return radiansToDegrees(std::asin(x));
    }},
    {"acos",  [](double x) {
        if (x < -1.0 || x > 1.0) throw std::runtime_error("acos domain error: input must be in [-1, 1]");
        return radiansToDegrees(std::acos(x));
    }},
    {"atan",  [](double x) { return radiansToDegrees(std::atan(x)); }},
    {"sqrt",  [](double x) {
        if (x < 0.0) throw std::runtime_error("Square root of negative number");
        return std::sqrt(x);
    }},
    {"log",   [](double x) {
        if (x <= 0.0) throw std::runtime_error("Logarithm of non-positive number");
        return std::log(x);
    }},
    {"log10", [](double x) {
        if (x <= 0.0) throw std::runtime_error("Logarithm of non-positive number");
        return std::log10(x);
    }},
    {"exp",   [](double x) {
        double res = std::exp(x);
        if (std::isinf(res)) throw std::runtime_error("Exponential overflow");
        return res;
    }},
    {"abs",   [](double x) { return std::abs(x); }}
};



int getPrecedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/" || op == "%") return 2;
    if (op == "^") return 3;
    if (op == "+u" || op == "-u") return 4;
    return 0;
}

bool isOperator(TokenType type) {
    return type == TokenType::PLUS || type == TokenType::MINUS ||
           type == TokenType::UNARY_PLUS || type == TokenType::UNARY_MINUS || type == TokenType::POWER ||
           type == TokenType::MULTIPLY || type == TokenType::DIVIDE;
}


bool expectsUnary(const std::vector<Token> &res)
{
    if (res.empty())
        return true;
    TokenType last = res.back().type;
    return last == TokenType::LEFT_PAREN ||
           last == TokenType::PLUS ||
           last == TokenType::POWER ||
           last == TokenType::MINUS ||
           last == TokenType::UNARY_PLUS ||
           last == TokenType::UNARY_MINUS ||
           last == TokenType::MULTIPLY ||
           last == TokenType::DIVIDE;
}

bool isRightAssociative(const std::string& op) {
    return op == "^" || op == "+u" || op == "-u";
}

std::vector<Token> tokenize(std::string s)
{
    std::vector<Token> res;

    for (size_t i = 0; i < s.size(); ++i)
    {
        unsigned char ch = static_cast<unsigned char>(s[i]);

        if (std::isspace(ch))
        {
            continue;
        }
        else if (std::isdigit(ch))
        {
            std::string num;
            bool hasDot = false;

            while (i < s.size())
            {
                unsigned char curr = static_cast<unsigned char>(s[i]);

                if (std::isdigit(curr))
                {
                    num += s[i];
                }
                else if (s[i] == '.' && !hasDot)
                {
                    hasDot = true;
                    num += s[i];
                }
                else
                {
                    break;
                }

                ++i;
            }
            if (num.back() == '.')
            {
                throw std::runtime_error("Invalid trailing decimal point: " + num);
            }
            res.push_back(Token{TokenType::NUMBER, num});
            --i;
        }
        else if (s[i] == '.')
        {
            throw std::runtime_error("Unexpected decimal point");
        }
        else if(std::isalnum(s[i])){
            std::string func;
            while(i < s.size() && std::isalnum(s[i])){
                func+=s[i];
                ++i;
            }
            res.push_back(Token{TokenType::FUNCTION, func});
            --i;
        }
        else
        {
            switch (s[i])
            {
            case '+':
            {
                if(expectsUnary(res)){
                    res.push_back(Token{TokenType::UNARY_PLUS, "+u"});
                }
                else{
                    res.push_back(Token{TokenType::PLUS, "+"});
                }
                break;
            }
            case '-':
                if(expectsUnary(res)){
                    res.push_back(Token{TokenType::UNARY_MINUS, "-u"});
                }
                else{
                    res.push_back(Token{TokenType::MINUS, "-"});
                }
                break;
            case '*':
                res.push_back(Token{TokenType::MULTIPLY, "*"});
                break;
            case '/':
                res.push_back(Token{TokenType::DIVIDE, "/"});
                break;
            case '(':
                res.push_back(Token{TokenType::LEFT_PAREN, "("});
                break;
            case ')':
                res.push_back(Token{TokenType::RIGHT_PAREN, ")"});
                break;
            case '^':
                res.push_back(Token{TokenType::POWER, "^"});
                break;
            default:
                throw std::runtime_error(std::string("Unexpected character: ") + s[i]);
            }
        }
    }
    res.push_back(Token{TokenType::END, ""});
    return res;
}

std::deque<Token> shuntingYard(const std::vector<Token> &tokens)
{
    std::deque<Token> outputQueue;
    std::stack<Token> operatorStack;
    for (const auto &token : tokens)
    {
        if (token.type == TokenType::END)
        {
            break;
        }
        switch (token.type)
        {
        case TokenType::NUMBER:
        {
            outputQueue.push_back(token);
            break;
        }
        case TokenType::PLUS:
        case TokenType::MINUS:
        case TokenType::MULTIPLY:
        case TokenType::UNARY_MINUS:
        case TokenType::POWER:
        case TokenType::UNARY_PLUS:
        case TokenType::DIVIDE:
        {
            int p1 = getPrecedence(token.value);
            bool isRightAss = isRightAssociative(token.value);

            // EDGE CASE OF EQUAL PRECIDESCE OR THE RIGHT ASSOC
            while (!operatorStack.empty() && isOperator(operatorStack.top().type))
            {
                int p2 = getPrecedence(operatorStack.top().value);
                if (!isRightAss && p1 <= p2 || isRightAss && p1 < p2)
                {
                    outputQueue.push_back(operatorStack.top());
                    operatorStack.pop();
                }
                else
                {
                    break;
                }
            }

            operatorStack.push(token);
            break;
        }
        case TokenType::LEFT_PAREN:
        {
            operatorStack.push(token);
            break;
        }
        case TT::FUNCTION:
        {
            operatorStack.push(token);
            break;
        }
        case TokenType::RIGHT_PAREN:
        {
            while (!operatorStack.empty() && operatorStack.top().type != TokenType::LEFT_PAREN)
            {
                outputQueue.push_back(operatorStack.top());
                operatorStack.pop();
            }
            if (operatorStack.empty())
            {
                throw std::runtime_error("Mismatched parentheses: missing '('");
            }
            operatorStack.pop();
            if (!operatorStack.empty() && operatorStack.top().type == TT::FUNCTION)
            {
                outputQueue.push_back(operatorStack.top());
                operatorStack.pop();
            }
            break;
        }
        default:
        {
            throw std::runtime_error("Unexpected token in shuntingYard: " + token.value);
        }
        }
    }
    while (!operatorStack.empty())
    {
        if (operatorStack.top().type == TokenType::LEFT_PAREN)
        {
            throw std::runtime_error("Mismatched parentheses: extra '('");
        }
        outputQueue.push_back(operatorStack.top());
        operatorStack.pop();
    }
    return outputQueue;
}

double evaluateRPN(const std::deque<Token> &rpn)
{
    std::stack<double> valuestk;
    for (const auto &token : rpn)
    {
        switch (token.type)
        {
        case TokenType::NUMBER:
        {
            valuestk.push(std::stod(token.value));
            break;
        }

        case TokenType::PLUS:
        case TokenType::MINUS:
        case TokenType::MULTIPLY:
        case TokenType::DIVIDE:
        case TokenType::POWER:
        {
            if (valuestk.size() < 2)
            {
                throw std::runtime_error("Invalid expression: insufficient operands for " + token.value);
            }
            double right = valuestk.top();
            valuestk.pop();
            double left = valuestk.top();
            valuestk.pop();

            switch (token.type)
            {
            case TokenType::PLUS:
                valuestk.push(left + right);
                break;
            case TokenType::MINUS:
                valuestk.push(left - right);
                break;
            case TokenType::MULTIPLY:
                valuestk.push(left * right);
                break;
            case TokenType::DIVIDE:
                if (right == 0.0)
                {
                    throw std::runtime_error("Division by zero");
                }
                valuestk.push(left / right);
                break;
            case TokenType::POWER:
            {
                valuestk.push(std::pow(left, right));
                break;
            }
            default:
                break;
            }
            break;
        }
        case TokenType::FUNCTION:
        {
            if (valuestk.empty()) {
                throw std::runtime_error("Invalid expression: missing argument for " + token.value);
            }
            auto it = mathFunctions.find(token.value);
            if(it == mathFunctions.end()){
                throw std::runtime_error("Could not find token function: " + token.value);
            }
            double arg = valuestk.top();
            valuestk.pop();
            valuestk.push(it->second((arg)));
            break;
        }
        case TokenType::UNARY_PLUS:
        case TokenType::UNARY_MINUS:
        {
            if (valuestk.empty()) {
                throw std::runtime_error("Invalid expression: missing operand for unary operator");
            }
            double val = valuestk.top();
            valuestk.pop();
            if(token.type == TT::UNARY_MINUS){
                valuestk.push(-val);
            }else{
                valuestk.push(val);
            }
            break;
        }
        default:
        {
            throw std::runtime_error("Unexpected token in evaluateRPN: " + token.value);
        }
        }
    }
    if (valuestk.size() != 1)
    {
        throw std::runtime_error("Invalid expression: leftover values on stack");
    }
    return valuestk.top();
}