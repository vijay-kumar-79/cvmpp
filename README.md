# CVM++ (Custom Virtual Machine Plus Plus)

A stack-based Virtual Machine and Compiler written in C++17.

## Features
- **Lexical Analysis**: Custom lexer for tokenization.
- **Recursive Descent Parser**: Generates Abstract Syntax Tree (AST).
- **Bytecode Compiler**: Compiles AST into custom Instruction Set Architecture (ISA).
- **Stack-based VM**: Efficient bytecode execution.
- **CLI Debugging**: Flags to inspect tokens, AST, and bytecode.

## Installation

### Prerequisites
- C++17 compatible compiler (g++ or clang)
- Make (optional, if using g++ directly)

### Clone and Build
```bash
git clone https://github.com/vijay-kumar-79/cvmpp.git
cd cvmpp

# Build using g++ directly
g++ -std=c++17 -Iinclude src/*.cpp -o cvm++
```

## Usage

Run a program:
```bash
./cvm++ examples/math.cvm
```

### Debug Flags
- `--tokens`: Print token stream.
- `--ast`: Print Abstract Syntax Tree structure.
- `--bytecode`: Print generated instructions.

Example with all flags:
```bash
./cvm++ examples/hello.cvm --tokens --ast --bytecode
```

## Running Examples
```bash
./cvm++ examples/hello.cvm      # Basic print
./cvm++ examples/math.cvm       # Variables and math
./cvm++ examples/condition.cvm  # If-Else logic
./cvm++ examples/loop.cvm       # While loops
```
