#pragma once
#include "IModule.hpp"

class PingModule : public IModule {
public:
    std::string name() const override { return "ping"; }
    std::string desc() const override { return "ICMP ping target"; }
    void run(const std::string& target) override;
};
