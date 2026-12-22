#include <iostream>

#include <MSolver.h>


int main() {
    std::cout << "Please Enter an Expression: ";
    std::string expr;
    std::getline(std::cin, expr);

    try {
        std::vector<Token> tokens = tokenize(expr);
        std::deque<Token> rpn = shuntingYard(tokens);

        std::cout << "RPN: ";
        for (const auto& t : rpn) {
            std::cout << t.value << " ";
        }
        std::cout << "\n";

        double result = evaluateRPN(rpn);
        std::cout << "Result: " << result << "\n"; // Outputs: 1
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}

