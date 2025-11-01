#include "PingModule.hpp"
#include <cstdlib>
#include <iostream>

void PingModule::run(const std::string& target) {
    std::cout << "[*] PingModule 执行: " << target << '\n';
    std::system(("ping -c 2 " + target).c_str());
}
