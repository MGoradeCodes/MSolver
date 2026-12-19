# MSolver

A lightweight mathematical expression solver written in C++.

MSolver is a small library project built around the **Shunting Yard Algorithm** to convert mathematical expressions into Reverse Polish Notation (RPN), followed by stack-based evaluation.

Currently in its early development stage.

## Features

- Tokenization of mathematical expressions.
- Infix to Reverse Polish Notation (RPN) conversion.
- Operator precedence handling.
- Operator associativity handling.
- Parenthesized expressions.
- Basic arithmetic operations:
  - Addition (`+`)
  - Subtraction (`-`)
  - Multiplication (`*`)
  - Division (`/`)
- Division-by-zero detection.
- Basic expression validation.

## How It Works

MSolver uses two main stages:

**1. Shunting Yard Algorithm**

The input expression is processed and converted from standard infix notation into RPN.

For example:

```text
3 + 4 * (2 * 5)
```

Becomes:

```text
3 4 2 5 * * +
```

**2. RPN Evaluation**

The resulting RPN expression is evaluated using a stack, applying operators to their respective operands.

Result:

```text
43
```

## Building

MSolver uses CMake and requires a C++17-compatible compiler.

Clone the repository:

```bash
git clone https://github.com/MGoradeCodes/MSolver.git
cd MSolver
```

Configure and build:

```bash
cmake -S . -B build
cmake --build build
```

## Project Structure

```text
MSolver/
├── include/
│   └── Token.h
├── src/
│   ├── main.cpp
│   ├── token.cpp
│   └── procedure.md
├── CMakeLists.txt
└── README.md
```

## Current Limitations

This is the first version of MSolver. It currently supports basic arithmetic expressions.

Features such as mathematical functions, variables, and more advanced operators are not implemented yet.

The project is actively being developed.

## License

No license has been specified yet.