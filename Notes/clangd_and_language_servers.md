# C++ Language Servers and `clangd`

This document serves as a quick reference for understanding what Language Servers are, specifically in the context of C++ development, and how tools like `clangd` work under the hood.

---

## 1. What is a Language Server?

A **Language Server** is a specialized background program that analyzes your code to understand its structure, syntax, and semantics. It is the engine that provides "IntelliSense" or "smart" features inside modern text editors (like VS Code, Neovim, or Sublime Text).

Instead of every editor writing its own code to understand C++ (or Python, Rust, etc.), editors communicate with a Language Server using a standard protocol called the **Language Server Protocol (LSP)**.

**What it does for you:**
- Real-time error syntax checking (red squiggles)
- Code autocompletion
- "Go to Definition" and "Find References"
- Displaying function signatures and documentation on hover
- Code formatting and refactoring

## 2. What is `clangd`?

`clangd` is a specific implementation of a Language Server for C and C++. It is built on top of the **Clang** compiler infrastructure (part of the LLVM project).

Since C++ is a notoriously complex language to parse, `clangd` uses the actual Clang compiler front-end to accurately read your C++ code just like a real compiler would. This makes its autocompletions and error reports highly accurate.

## 3. How `clangd` Knows Your Code Structure

Unlike simpler languages, a C++ project is compiled using specific flags, include paths (`-I`), and macro definitions (`-D`). If `clangd` doesn't know these flags, it will fail to find your `#include` headers and give false "Undeclared identifier" errors.

To solve this, `clangd` needs a **Compilation Database**.

### The Compilation Database (`compile_commands.json`)
This is a standard JSON file that tells `clangd` exactly what compiler flags were used to build every individual `.cc` or `.cpp` file in your project. Tools like CMake can generate this file automatically.

### The Alternative: `compile_flags.txt`
For simpler projects that don't use CMake (like yours using a basic `Makefile`), you can create a `compile_flags.txt` file in the root directory. `clangd` will read this file and apply the flags listed inside it to every source file it analyzes. 

*(This is what we did: we added `-Iincludes` to `compile_flags.txt` so `clangd` knew to look inside the `includes/` folder for your `matrix.hpp` file!)*

## Summary of the Ecosystem

1. **Text Editor (VS Code)**: Provides the user interface (the code window).
2. **LSP Client (VS Code Extension)**: The plugin that talks to the Language Server via the Language Server Protocol.
3. **Language Server (`clangd`)**: The background process running the Clang compiler engine to analyze your code.
4. **Compilation Database (`compile_flags.txt`)**: The instructions telling `clangd` where your headers are and what C++ version you are using.
