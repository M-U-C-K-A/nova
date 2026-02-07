---
title: Compiler Architecture
description: A deep dive into the internal architecture of the Nova compiler.
---

# Nova Compiler Architecture

The Nova compiler follows a classic multi-pass architecture, transforming source code into optimized machine code via C as an intermediate representation.

## Workflow Overview

1.  **Lexical Analysis (Lexer)**: The source code is broken down into a stream of tokens.
2.  **Syntactic Analysis (Parser)**: Tokens are parsed into an Abstract Syntax Tree (AST).
3.  **Semantic Analysis**: The AST is checked for type correctness and semantic errors.
4.  **Code Generation (Codegen)**: The AST is traversed to generate C code.
5.  **Compilation (C Compiler)**: The generated C code is compiled into an executable binary using GCC or Clang.

## 1. Lexical Analysis (`lexer.c`)

The lexer reads the source file character by character and groups them into meaningful tokens.

- **Tokens**: `KEYWORD_FUNC`, `IDENTIFIER`, `LITERAL_INT`, `OPERATOR_PLUS`, etc.
- **Handling**: Whitespace and comments are ignored. Strings and numbers are parsed.

## 2. Syntactic Analysis (`parser.c`)

The parser consumes tokens and builds a tree structure representing the program's logic.

- **Recursive Descent**: The parser uses a top-down recursive descent strategy.
- **AST Nodes**: `AST_FUNCTION`, `AST_VAR_DECL`, `AST_IF`, `AST_WHILE`, `AST_EXPR`.
- **Precedence**: Operator precedence is handled using pratt parsing or precedence climbing (implementation specific).

## 3. Semantic Analysis

Before generating code, the compiler verifies:
- **Type Checking**: Ensuring operations are valid for the given types (e.g., no string division).
- **Scope Resolution**: Verifying that variables are declared before use.

## 4. C Code Generation (`codegen.c`)

The codegen module traverses the AST and emits corresponding C code.

- **Mapping**: Nova constructs map directly to C constructs.
    - `func main()` -> `int main()`
    - `print()` -> `printf()` or `log()` wrapper
    - `sort()` -> `nova_sort()` call
- **Runtime Library**: The generated C code includes `nova_runtime.h` and links with `nova_runtime.c` / `nova_sort.c`.

## 5. Runtime Library (`runtime/`)

The Nova runtime provides essential services that are too complex to inline in generated code.

- **Memory Management**: String handling, array allocation.
- **I/O Wrappers**: Formatting `print` output, handling colors.
- **Algorithms**: Implementations of sorting algorithms (`nova_sort.c`).
