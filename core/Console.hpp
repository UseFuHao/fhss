#pragma once
#include "AttackConsole.hpp"
#include "Command.hpp"

class Console {
public:
    Console();
    void run();
private:
    CommandMap cmd_;
    bool running_ = true;
};
