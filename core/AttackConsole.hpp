#pragma once
#include "Command.hpp"
#include <string>

class AttackConsole {
public:
    AttackConsole();
    void run();
private:
    void printPrompt() const;
    CommandMap cmd_;
    std::string target_;
    std::string module_;
    bool running_ = true;
};
