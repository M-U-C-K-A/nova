---
title: Installation
description: How to install and set up the Nova compiler.
---

# Installation Guide

To get started with Nova, you'll need to build the compiler from source. Nova is designed to run on Unix-like systems (Linux, macOS).

## Prerequisites

Before installing Nova, ensure you have the following tools installed:

- **GCC or Clang**: A C compiler is required to build the Nova compiler and compile generated C code.
- **Make**: To automate the build process.
- **Git**: To clone the repository.

## Building from Source

1.  **Clone the Repository**:
    ```bash
    git clone https://github.com/yourusername/nova.git
    cd nova
    ```

2.  **Build the Compiler**:
    Run the `make` command in the root directory:
    ```bash
    make
    ```
    This will compile the `nova` executable.

3.  **Verify Installation**:
    Run the compiler with the help flag to ensure it's working:
    ```bash
    ./nova --help
    ```
    You should see usage instructions.

## Running Your First Program

Create a file named `hello.nva`:

```nova
func main() {
    println("Hello, Nova!");
}
```

Compile and run it:

```bash
./nova hello.nva
./output
```

## Troubleshooting

If you encounter issues during compilation, ensure your C compiler supports C11 or later standards. Check your `Makefile` configuration if you are on a non-standard environment.
