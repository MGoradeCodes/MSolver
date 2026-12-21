# MSolver

<p align="center">
  <img src="images/MSOLVER_LOGO.svg" alt="MSolver Logo" width="180">
</p>

### Version 0.1.0

A C++ mathematical expression solver library using the Shunting Yard algorithm and Reverse Polish Notation (RPN).

## Features

- Tokenizes mathematical expressions.
- Converts infix expressions to Reverse Polish Notation (RPN).
- Evaluates RPN expressions using a stack.
- Handles operator precedence and parentheses.
- Supports basic arithmetic:
  - Addition (`+`)
  - Subtraction (`-`)
  - Multiplication (`*`)
  - Division (`/`)
- Supports unary operators (`+` and `-`).
- Supports mathematical functions:
  - Trigonometric: `sin`, `cos`, `tan`
  - Inverse trigonometric: `asin`, `acos`, `atan`
  - Other functions: `sqrt`, `log`, `log10`, `exp`, `abs`
- Detects division by zero and invalid expressions.

## How It Works

MSolver uses the **Shunting Yard algorithm** to convert infix expressions into RPN. The resulting expression is then evaluated using a stack.

For example:

```text
Input:  3 + 4 * (2 * 5)
RPN:    3 4 2 5 * * +
Output: 43
```

## Usage

Include the MSolver header:

```cpp
#include <MSolver.h>
```

You can then use the following functions:

```cpp
std::vector<Token> tokens = tokenize("3 + 4 * 5");

std::deque<Token> rpn = shuntingYard(tokens);

double result = evaluateRPN(rpn);

std::cout << result;
```

## Building

### Requirements

- C++17 compatible compiler
- CMake 3.16 or newer

### Build Instructions

```bash
git clone https://github.com/MGoradeCodes/MSolver.git
cd MSolver

cmake -S . -B build
cmake --build build
```

This builds the MSolver library and its CLI executable.

### Using MSolver with CMake

After adding MSolver to your project, link against its CMake target:

```cmake
add_subdirectory(MSolver)

target_link_libraries(YourProject PRIVATE MSolver::MSolver)
```

## Project Structure

```text
MSolver/
├── images/
│   └── MSOLVER_LOGO.svg
├── include/
│   └── MSolver.h
├── src/
│   ├── MSolver.cpp
│   ├── main.cpp
│   └── procedure.md
└── CMakeLists.txt
```

## Current Limitations

MSolver is still under development.

- Variables and custom identifiers are not supported yet.
- Multi-argument functions are not supported.
- Exponentiation and modulo operations are not implemented yet.
- Function argument handling and angle conventions still need improvement.

More features and improvements are planned.

## License

No license has been specified yet.