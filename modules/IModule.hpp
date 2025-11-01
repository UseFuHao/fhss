#pragma once
#include <string>

class IModule {
public:
    virtual ~IModule() = default;
    virtual std::string name() const = 0;
    virtual std::string desc() const = 0;
    virtual void run(const std::string& target) = 0;
};
