#pragma once
#include <functional>
#include <string>
#include <unordered_map>

class CommandMap {
public:
    using Handler = std::function<void(const std::string& args)>;

    void registerCmd(const std::string& name, Handler h) {
        handlers_[name] = std::move(h);
    }

    bool execute(const std::string& line) {
        auto sp = line.find(' ');
        std::string cmd = line.substr(0, sp);
        std::string args = (sp == std::string::npos) ? "" : line.substr(sp + 1);
        auto it = handlers_.find(cmd);
        if (it == handlers_.end()) return false;
        it->second(args);
        return true;
    }

private:
    std::unordered_map<std::string, Handler> handlers_;
};
