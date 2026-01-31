# MiniIR Compiler: Internal Architecture & Study Guide

This document explains the internal design of the MiniIR Compiler. Use this to understand how the code works and to prepare for interviews.

## 1. High-Level Architecture

The compiler follows a classic **Pipeline Architecture**. Data flows through five distinct stages, where the output of one stage is the input to the next.

```mermaid
graph TD
    A[Source Code] -->|String| B(Lexer)
    B -->|Tokens| C(Parser)
    C -->|AST| D(IR Generator)
    D -->|TAC Instructions| E(Optimizer)
    E -->|Optimized TAC| F[Output]
```

---

## 2. Component Deep Dive

### Phase 1: The Lexer (`lexer.cpp`)
**Goal:** Convert raw text into meaningful units called **Tokens**.
*   **Input:** `a = 2 + 3`
*   **Output:** `[ID:a] [ASSIGN] [NUM:2] [PLUS] [NUM:3]`
*   **Mechanism:** It iterates character by character. If it sees a digit, it keeps reading to form a number. If it sees a letter, it reads an identifier.
*   **Key Concept:** **Regular Expressions**. A lexer essentially implements regex logic to recognize patterns.

### Phase 2: The Parser (`parser.cpp`)
**Goal:** Validate the structure and build an **Abstract Syntax Tree (AST)**.
*   **Mechanism:** **Recursive Descent Parsing**. 
    *   We have a function for every grammar rule (`parseStatement`, `parseExpression`).
    *   It "descends" from the top rule (Program) down to the leaves (Numbers/Variables).
*   **Grammar Rules:**
    *   `Statement` -> `Assignment` OR `Print`
    *   `Assignment` -> `ID` `=` `Expression`
    *   `Expression` -> `Term` `+` `Term` ...
*   **Key Concept:** **Precedence**. Notice how we parse `Term` (*, /) *before* `Expression` (+, -). This ensures `2 + 3 * 4` is grouped as `2 + (3 * 4)`.

### Phase 3: IR Generator (`ir_generator.cpp`)
**Goal:** Flatten the tree into **Three-Address Code (TAC)**.
*   **Why?** Trees are hard to optimize linearly. A flat list of instructions is like Assembly, which is easier to analyze.
*   **Mechanism:** It visits nodes in the AST. For every operation (like `2 + 3`), it:
    1.  Creates a temporary variable (e.g., `t1`).
    2.  Emits an instruction `t1 = 2 + 3`.
    3.  Returns `t1` to be used by the parent node.

### Phase 4: The Optimizer (`optimizer.cpp`)
**Goal:** Improve code efficiency without changing behavior.
*   **Structure:** A loop that runs passes repeatedly until no more changes occur (Fixed-Point Iteration).

#### The Passes:
1.  **Constant Folding:**
    *   *Logic:* Look for `OP arg1 arg2` where both args are numbers. Calculate the result immediately.
    *   *Example:* `t1 = 2 + 3` becomes `t1 = 5`.
    
2.  **Constant Propagation:**
    *   *Logic:* Track variables that hold constant values. Replace future usages of that variable with the constant.
    *   *Example:* If `t1 = 5`, then `a = t1` becomes `a = 5`.

3.  **Algebraic Simplification:**
    *   *Logic:* Apply math identities.
    *   *Example:* `x + 0` is `x`. `x * 1` is `x`. Replaces the operation with a simple assignment.

4.  **Dead Code Elimination:**
    *   *Logic:* "Mark and Sweep".
        1.  Start from "critical" instructions (like `print`).
        2.  Mark variables needed for those instructions as "alive".
        3.  Delete any instruction that produces a variable NOT marked as alive.

---

## 3. Basics & Interview Concepts to Know

### What is "Three-Address Code" (TAC)?
It's an intermediate language where every instruction has at most three parts:
`Result = Operand1 OPERATOR Operand2`
It maps very closely to real CPU instructions (like `ADD EAX, EBX`).

### What is an AST?
An **Abstract Syntax Tree** represents the *structure* of the code, ignoring syntax details like semicolons or parentheses.
*   **Root:** The Program.
*   **Nodes:** Statements.
*   **Leaves:** Numbers or Variables.

### Why separate Frontend and Backend?
*   **Frontend (Lexer/Parser):** Handles language specifics (syntax).
*   **Backend (IR/Opt/CodeGen):** Handles logic and specific machine generation.
*   **Benefit:** You can write one Optimizer and attach it to a Python Parser OR a C++ Parser.

### What is "Fixed-Point" Optimization?
We run the optimization loop `while(changed)`.
1.  Folding might reveal a constant (`2+3` -> `5`).
2.  Now Propagation can run (`a=t1` -> `a=5`).
3.  Maybe that reveals *another* folding opportunity.
We stop only when a full pass makes zero changes.

## 4. How to Navigate the Code
*   Start in **`main.cpp`** to see the flow.
*   Look at **`ast.h`** to see the data structures.
*   Check **`optimizer.cpp`** to see the "brain" logic.
