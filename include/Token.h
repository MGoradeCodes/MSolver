#include <vector>
#include <string>
#include <stdexcept>
#include <cctype>

enum class TokenType {
    NUMBER,

    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,

    LEFT_PAREN,
    RIGHT_PAREN,

    END,
    INVALID
};

struct Token {
    TokenType type;
    std::string value;
};


std::vector<Token> tokenize(std::string s);



