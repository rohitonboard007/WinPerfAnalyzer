cmake_minimum_required(VERSION 3.20)
project(WinPerfAnalyzer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(analyzer
    src/main.cpp
    src/collectors/SystemInfo.cpp
    src/collectors/CpuMonitor.cpp
    src/collectors/MemoryMonitor.cpp
    src/analysis/UsageStats.cpp)
target_include_directories(analyzer PRIVATE include)
target_compile_options(analyzer PRIVATE /W4)
