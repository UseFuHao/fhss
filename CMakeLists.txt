cmake_minimum_required(VERSION 3.10)
project(fhss CXX)
set(CMAKE_CXX_STANDARD 17)

# 手动列文件 —— 省心、可靠
set(SRCS
    main.cpp
    core/Console.cpp
    core/AttackConsole.cpp
    modules/PingModule.cpp
)

add_executable(fhss )

# 让头文件能找到 modules 和 core
target_include_directories(fhss PRIVATE )
