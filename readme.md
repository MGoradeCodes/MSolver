# MSolver

<p align="center">
  <img src="images/MSOLVER_LOGO.svg" alt="MSolver Logo" width="180">
</p>

### Version 0.1.0

A C++ mathematical expression solver using the Shunting Yard algorithm and Reverse Polish Notation (RPN).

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
- Detects division by zero and invalid expressions.

## How It Works

MSolver uses the **Shunting Yard algorithm** to convert an infix expression into RPN. The resulting expression is then evaluated using a stack.

For example:

```text
Input:  3 + 4 * (2 * 5)
RPN:    3 4 2 5 * * +
Output: 43
```

## Build

### Requirements
- C++17 compatible compiler
- CMake 3.16 or newer

### Instructions

```bash
git clone https://github.com/MGoradeCodes/MSolver.git
cd MSolver
cmake -S . -B build
cmake --build build
```

## Project Structure

```text
MSolver/
├── images/
│   └── logo.png
├── include/
│   └── Token.h
├── src/
│   ├── main.cpp
│   ├── token.cpp
│   └── procedure.md
└── CMakeLists.txt
```

## Current Limitations

MSolver is currently an early development version. Function support, advanced operators, and additional mathematical operations are not fully implemented yet.

## License

No license has been specified yet.