#pragma once   // include this file only once per .cpp
#include <string>

struct SystemInfo
{
    std::string architecture;
    unsigned long logicalProcessors = 0;
    unsigned long long totalRamBytes = 0;
    bool ramAvailable = false;
    std::string cpuName;
    std::string windowsVersion;
};

SystemInfo collectSystemInfo();