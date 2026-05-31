#pragma once

#include "bytecode.hpp"
#include <vector>
#include <unordered_map>
#include <string>

class VM {
public:
    void execute(const Bytecode& code);

private:
    std::vector<int> stack;
    std::unordered_map<std::string, int> variables;
    size_t ip;

    void push(int value);
    int pop();
};
