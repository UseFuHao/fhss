#include "core/Console.hpp"
#include "core/ModuleRegistry.hpp"
#include "modules/PingModule.hpp"

int main() {
    // 注册模块
    ModuleRegistry::instance().add("ping", std::make_unique<PingModule>());

    Console c;
    c.run();
    return 0;
}
