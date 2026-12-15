#pragma once
#include <optional>

struct MemorySample
{
    unsigned long long totalBytes;
    unsigned long long availableBytes;
    double usedPercent;
};

std::optional<MemorySample> sampleMemory();
