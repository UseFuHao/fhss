#include "AttackConsole.hpp"
#include "ModuleRegistry.hpp"
#include <iostream>
#include <iomanip>

AttackConsole::AttackConsole() {
    cmd_.registerCmd("set", [this](const std::string& a) {
        auto pos = a.find(' ');
        if (pos == std::string::npos) { std::cout << "用法: set <target|module> <value>\n"; return; }
        std::string key = a.substr(0, pos);
        std::string val = a.substr(pos + 1);
        if (key == "target") {
            target_ = val;
            std::cout << "目标设置为: " << target_ << '\n';
        } else if (key == "module") {
            if (!ModuleRegistry::instance().get(val)) {
                std::cout << "未知模块: " << val << "\n可用模块: " << ModuleRegistry::instance().list() << '\n';
            } else {
                module_ = val;
                std::cout << "模块设置为: " << module_ << '\n';
            }
        } else {
            std::cout << "只能 set target / module\n";
        }
    });

    cmd_.registerCmd("show", [this](const std::string& a) {
        if (a == "options") {
            std::cout << "当前攻击设置:\n";
            std::cout << "  目标: " << (target_.empty() ? "(未设置)" : target_) << '\n';
            std::cout << "  模块: " << (module_.empty() ? "(未设置)" : module_) << '\n';
        } else {
            std::cout << "用法: show options\n";
        }
    });

    cmd_.registerCmd("run", [this](const std::string&) {
        if (target_.empty()) { std::cout << "请先 set target\n"; return; }
        if (module_.empty()) { std::cout << "请先 set module\n"; return; }
        IModule* m = ModuleRegistry::instance().get(module_);
        if (m) m->run(target_);
    });

    cmd_.registerCmd("back", [this](const std::string&) {
        running_ = false;
        std::cout << "返回主菜单...\n";
    });

    cmd_.registerCmd("help", [](const std::string&) {
        std::cout << "命令: set, show options, run, back, help\n";
    });
}

void AttackConsole::printPrompt() const {
    std::cout << "FHSS/attack > ";
}

void AttackConsole::run() {
    std::cout << "=== 攻击模式 ===\n";
    running_ = true;
    std::string line;
    while (running_) {
        printPrompt();
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        if (!cmd_.execute(line)) std::cout << "未知命令\n";
    }
}
