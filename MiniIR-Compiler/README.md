# MiniIR Compiler

A complete, educational C++ compiler project that demonstrates the core phases of compilation: Lexical Analysis, Parsing, Intermediate Representation (IR) Generation, and Optimization.

Designed to be a clean, modular example of system software engineering.

## 🚀 Features

*   **Language Support**: Integer variables, assignments, arithmetic (`+`, `-`, `*`, `/`), and `print`.
*   **Three-Address Code IR**: Generates a flat, linear intermediate representation similar to real compiler backends (LLVM/GCC).
*   **Optimization Pipeline**: Implements meaningful optimization passes:
    *   **Constant Folding**: Evaluates constant expressions at compile-time (e.g., `2 + 3` -> `5`).
    *   **Constant Propagation**: Replaces variables with their known constant values.
    *   **Algebraic Simplification**: Removes redundant ops (e.g., `x + 0` -> `x`).
    *   **Dead Code Elimination**: Removes instructions that don't affect output.

## 📂 Project Structure

*   `lexer.h/cpp` - **Lexer**: Tokenizes source code.
*   `parser.h/cpp` - **Parser**: parsing and AST construction (Recursive Descent).
*   `ast.h` - **AST**: Abstract Syntax Tree node definitions.
*   `ir.h` & `ir_generator.cpp` - **IR Generation**: Converts AST to 3-address code.
*   `optimizer.h/cpp` - **Optimizer**: Multi-pass optimization engine.
*   `main.cpp` - **Driver**: Connects all phases.

## 🛠️ Building and Running (Windows)

No external dependencies required. Ensure you have a C++ compiler (g++, clang, or MSVC) installed.

### Using provided build script:
```cmd
build.bat
MiniIR.exe examples/input.txt
```

### Manual Compile:
```cmd
g++ -o MiniIR.exe main.cpp lexer.cpp parser.cpp ir_generator.cpp optimizer.cpp
```

## 📝 Example

**Input (`examples/input.txt`):**
```
a = 2 + 3
b = a * 4
c = b + 0
print c
```

**Output:**
```
--- IR BEFORE OPTIMIZATION ---
t1 = 2 + 3
a = t1
t2 = a * 4
b = t2
t3 = b + 0
c = t3
print c

--- IR AFTER OPTIMIZATION ---
a = 5
b = 20
c = 20
print c
```

*(Note: Intermediate temps like `t1`, `t2`, `t3` are removed by Dead Code Elimination because they are no longer needed after propagation)*

---

## 🧠 Interview Concepts Explained

### 1. What is a Compiler Front-End?
The front-end allows the compiler to understand the source code.
*   **Lexer**: "Reads" the raw text and groups characters into meaningful words called **tokens**.
*   **Parser**: Analyzes the grammatical structure of these tokens to ensure they follow language rules, building a tree structure called the **Abstract Syntax Tree (AST)**.

### 2. What is Intermediate Representation (IR)?
IR is a machine-independent code that acts as a bridge between the front-end (language specifics) and back-end (machine specifics).
*   **Why?** It allows optimizations to be written ONCE and applied to many languages (C++, Python, Rust) or targets (x86, ARM).
*   **Three-Address Code**: This project uses TAC, where every instruction has at most three operands (e.g., `result = op1 + op2`). It simplifies analysis because complex expressions are broken down into atomic steps.

### 3. Compiler Optimizations
*   **Constant Folding**: Calculating results at compile time to save runtime CPU cycles.
*   **Algebraic Simplification**: Using math rules to simplify code (e.g., `x * 1` is just `x`).
*   **Dead Code Elimination**: Identify code that has no effect on the program's observable behavior (like `print`) and removing it to reduce binary size and execution time.
