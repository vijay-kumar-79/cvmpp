# How CVM++ Works

CVM++ follows a classic compiler-to-VM pipeline:
**Source Code -> Lexer -> Tokens -> Parser -> AST -> Compiler -> Bytecode -> VM**

## 1. Lexer (Lexical Analysis)
Breaks raw text into meaningful "Tokens".
- **Input**: `let x = 10;`
- **Output**: `LET`, `IDENTIFIER(x)`, `ASSIGN`, `NUMBER(10)`, `SEMICOLON`

## 2. Parser (Syntactic Analysis)
Groups tokens into an **Abstract Syntax Tree (AST)** using recursive descent. It ensures the code follows the language grammar.
- **Input**: `Tokens`
- **AST Node**: `VarDeclStmt(name: "x", value: NumberExpr(10))`

## 3. Compiler
Traverses the AST and emits **Bytecode**. Bytecode is a low-level instruction set designed for our specific VM.
- **Logic**:
  - Constants are `PUSH`ed onto the stack.
  - Operations like `ADD` pop two values and push the result.
- **Output**:
  ```text
  PUSH_CONST 10
  STORE_VAR x
  ```

## 4. Virtual Machine (Execution)
A stack-based engine that processes instructions one by one.
- **Stack**: Used for all calculations.
- **Variables**: Stored in a hash map.
- **Instruction Pointer (IP)**: Tracks the current instruction.

### Execution Example: `print(5 + 3);`
1. `PUSH_CONST 5` -> Stack: `[5]`
2. `PUSH_CONST 3` -> Stack: `[5, 3]`
3. `ADD`          -> Pops `3` and `5`, pushes `8`. Stack: `[8]`
4. `PRINT`        -> Pops `8` and prints to console. Stack: `[]`
5. `HALT`         -> Stops execution.

## Flow of Control
- **If Statements**: Uses `JUMP_IF_FALSE` to skip code blocks if conditions aren't met.
- **Loops**: Uses `JUMP` to return to the condition check at the end of the loop body.
