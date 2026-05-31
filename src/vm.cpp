#include "vm.hpp"
#include <iostream>
#include <stdexcept>

void VM::push(int value) {
    stack.push_back(value);
}

int VM::pop() {
    if (stack.empty()) {
        throw std::runtime_error("Stack underflow.");
    }
    int val = stack.back();
    stack.pop_back();
    return val;
}

void VM::execute(const Bytecode& code) {
    ip = 0;
    bool running = true;

    while (running && ip < code.size()) {
        const Instruction& instr = code[ip];

        switch (instr.opcode) {
            case Opcode::PUSH_CONST:
                push(std::get<int>(instr.operand));
                ip++;
                break;

            case Opcode::LOAD_VAR: {
                const std::string& name = std::get<std::string>(instr.operand);
                if (variables.find(name) == variables.end()) {
                    throw std::runtime_error("Undefined variable: " + name);
                }
                push(variables[name]);
                ip++;
                break;
            }

            case Opcode::STORE_VAR: {
                const std::string& name = std::get<std::string>(instr.operand);
                variables[name] = pop();
                ip++;
                break;
            }

            case Opcode::ADD: {
                int b = pop();
                int a = pop();
                push(a + b);
                ip++;
                break;
            }

            case Opcode::SUB: {
                int b = pop();
                int a = pop();
                push(a - b);
                ip++;
                break;
            }

            case Opcode::MUL: {
                int b = pop();
                int a = pop();
                push(a * b);
                ip++;
                break;
            }

            case Opcode::DIV: {
                int b = pop();
                int a = pop();
                if (b == 0) throw std::runtime_error("Division by zero.");
                push(a / b);
                ip++;
                break;
            }

            case Opcode::CMP_EQ: {
                int b = pop();
                int a = pop();
                push(a == b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::CMP_NEQ: {
                int b = pop();
                int a = pop();
                push(a != b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::CMP_LT: {
                int b = pop();
                int a = pop();
                push(a < b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::CMP_GT: {
                int b = pop();
                int a = pop();
                push(a > b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::CMP_LTE: {
                int b = pop();
                int a = pop();
                push(a <= b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::CMP_GTE: {
                int b = pop();
                int a = pop();
                push(a >= b ? 1 : 0);
                ip++;
                break;
            }

            case Opcode::JUMP: {
                ip = std::get<int>(instr.operand);
                break;
            }

            case Opcode::JUMP_IF_FALSE: {
                int condition = pop();
                if (condition == 0) {
                    ip = std::get<int>(instr.operand);
                } else {
                    ip++;
                }
                break;
            }

            case Opcode::PRINT: {
                std::cout << pop() << std::endl;
                ip++;
                break;
            }

            case Opcode::INPUT: {
                int val;
                std::cin >> val;
                push(val);
                ip++;
                break;
            }

            case Opcode::HALT: {
                running = false;
                break;
            }
        }
    }
}
