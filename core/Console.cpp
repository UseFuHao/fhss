#include "Console.hpp"
#include <iostream>
#include <cstdlib>

Console::Console() {
    cmd_.registerCmd("attack", [this](const std::string&) {
        AttackConsole ac;
        ac.run();
    });
    cmd_.registerCmd("help", [](const std::string&) {
        std::cout << "命令: attack  exit  help\n";
    });
    cmd_.registerCmd("exit", [this](const std::string&) {
        running_ = false;
        std::cout << "正在退出.....\n";
    });
}

void Console::run() {
    //system("cowsay -f dragon 'Hello'");
    std::cout << "欢迎使用 FHSS 工具集\n输入 'help' 查看帮助\n";
    std::string line;
    while (running_) {
        std::cout << "FHSS > ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        if (!cmd_.execute(line)) std::cout << "未知命令，输入 'help' 查看帮助\n";
    }
}
