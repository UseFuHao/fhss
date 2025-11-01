#pragma once
#include "../modules/IModule.hpp"
#include <memory>
#include <unordered_map>

class ModuleRegistry {
public:
    static ModuleRegistry& instance() {
        static ModuleRegistry inst;
        return inst;
    }

    void add(const std::string& name, std::unique_ptr<IModule> mod) {
        modules_[name] = std::move(mod);
    }

    IModule* get(const std::string& name) {
        auto it = modules_.find(name);
        return it == modules_.end() ? nullptr : it->second.get();
    }

    std::string list() const {
        std::string s;
        for (auto& [k, v] : modules_) s += k + ' ';
        return s;
    }

private:
    ModuleRegistry() = default;
    std::unordered_map<std::string, std::unique_ptr<IModule>> modules_;
};
