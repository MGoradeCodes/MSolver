
#include <MSolver.h>

#include <iostream>
#include <cmath>
#include <functional>
#include <string>
#include <vector>

int passed = 0;
int failed = 0;

double solve(const std::string& expression)
{
    auto tokens = tokenize(expression);
    auto rpn = shuntingYard(tokens);

    return evaluateRPN(rpn);
}

void test(const std::string& name, std::function<void()> callback)
{
    try
    {
        callback();
        std::cout << "[PASS] " << name << '\n';
        ++passed;
    }
    catch (const std::exception& e)
    {
        std::cout << "[FAIL] " << name << " | " << e.what() << '\n';
        ++failed;
    }
}

void expectEqual(double actual, double expected, double epsilon = 1e-9)
{
    if (std::abs(actual - expected) > epsilon)
    {
        throw std::runtime_error(
            "Expected " + std::to_string(expected) +
            ", got " + std::to_string(actual)
        );
    }
}

void expectThrows(const std::function<void()>& callback)
{
    bool thrown = false;

    try
    {
        callback();
    }
    catch (const std::exception&)
    {
        thrown = true;
    }

    if (!thrown)
    {
        throw std::runtime_error("Expected an exception, but none was thrown");
    }
}

int main()
{
    // Basic arithmetic
    test("Addition", [] {
        expectEqual(solve("3 + 4"), 7);
    });

    test("Subtraction", [] {
        expectEqual(solve("10 - 4"), 6);
    });

    test("Multiplication", [] {
        expectEqual(solve("5 * 6"), 30);
    });

    test("Division", [] {
        expectEqual(solve("20 / 4"), 5);
    });

    // Operator precedence
    test("Multiplication before addition", [] {
        expectEqual(solve("3 + 4 * 2"), 11);
    });

    test("Division before subtraction", [] {
        expectEqual(solve("20 - 12 / 3"), 16);
    });

    test("Nested parentheses", [] {
        expectEqual(solve("3 + 4 * (2 - 1)"), 7);
    });

    test("Complex expression", [] {
        expectEqual(solve("3 + 4 * (2 * 5)"), 43);
    });

    // Numbers and unary operators
    test("Decimal numbers", [] {
        expectEqual(solve("2.5 + 1.5"), 4);
    });

    test("Unary minus", [] {
        expectEqual(solve("-5 + 2"), -3);
    });

    test("Unary plus", [] {
        expectEqual(solve("+5 + 2"), 7);
    });

    test("Negative number multiplication", [] {
        expectEqual(solve("-4 * 3"), -12);
    });

    test("Negative number in parentheses", [] {
        expectEqual(solve("(-5) * (-2)"), 10);
    });

    // Exponentiation
    test("Basic exponentiation", [] {
        expectEqual(solve("2^3"), 8);
    });

    test("Right-associative exponentiation", [] {
        expectEqual(solve("2^3^2"), 512);
    });

    test("Exponentiation with parentheses", [] {
        expectEqual(solve("(2^3)^2"), 64);
    });

    // Trigonometric functions (degrees)
    test("Sine", [] {
        expectEqual(solve("sin(30)"), 0.5);
    });

    test("Cosine", [] {
        expectEqual(solve("cos(60)"), 0.5);
    });

    test("Tangent", [] {
        expectEqual(solve("tan(45)"), 1);
    });

    test("Inverse sine", [] {
        expectEqual(solve("asin(0.5)"), 30);
    });

    test("Inverse cosine", [] {
        expectEqual(solve("acos(0.5)"), 60);
    });

    test("Inverse tangent", [] {
        expectEqual(solve("atan(1)"), 45);
    });

    // Other mathematical functions
    test("Square root", [] {
        expectEqual(solve("sqrt(25)"), 5);
    });

    test("Natural logarithm", [] {
        expectEqual(solve("log(1)"), 0);
    });

    test("Base-10 logarithm", [] {
        expectEqual(solve("log10(100)"), 2);
    });

    test("Exponential", [] {
        expectEqual(solve("exp(1)"), std::exp(1.0));
    });

    test("Absolute value", [] {
        expectEqual(solve("abs(-15)"), 15);
    });

    // Error handling
    test("Division by zero", [] {
        expectThrows([] {
            solve("5 / 0");
        });
    });

    test("Negative square root", [] {
        expectThrows([] {
            solve("sqrt(-4)");
        });
    });

    test("Invalid logarithm input", [] {
        expectThrows([] {
            solve("log(0)");
        });
    });

    test("Invalid inverse sine input", [] {
        expectThrows([] {
            solve("asin(2)");
        });
    });

    test("Undefined tangent", [] {
        expectThrows([] {
            solve("tan(90)");
        });
    });

    test("Unknown function", [] {
        expectThrows([] {
            solve("unknown(5)");
        });
    });

    test("Unexpected character", [] {
        expectThrows([] {
            solve("5 @ 2");
        });
    });

    test("Mismatched parentheses", [] {
        expectThrows([] {
            solve("(5 + 2");
        });
    });

    test("Missing operand", [] {
        expectThrows([] {
            solve("5 +");
        });
    });

    test("Trailing decimal point", [] {
        expectThrows([] {
            solve("5.");
        });
    });

    std::cout << "\n--------------------------\n";
    std::cout << "Tests passed: " << passed << '\n';
    std::cout << "Tests failed: " << failed << '\n';
    std::cout << "Total tests:  " << passed + failed << '\n';
    std::cout << "--------------------------\n";

    return failed == 0 ? 0 : 1;
}
