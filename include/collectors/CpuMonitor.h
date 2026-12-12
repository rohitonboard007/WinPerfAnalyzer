#pragma once
#include <optional>

class CpuMonitor
{
public:
    // CPU usage (0-100) since the previous call
    std::optional<double> sample();

private:
    unsigned long long previousIdle = 0;
    unsigned long long previousTotal = 0;
    bool hasPrevious = false;
};