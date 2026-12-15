#include <charconv>
#include <chrono>
#include <cstring>
#include <iostream>
#include <thread>
#include "analysis/UsageStats.h"
#include "collectors/CpuMonitor.h"
#include "collectors/MemoryMonitor.h"
#include "collectors/SystemInfo.h"

static bool parseNumber(const char* text, int maximum, int& result)
{
    const char* end = text + std::strlen(text);
    const auto parsed = std::from_chars(text, end, result);
    return parsed.ec == std::errc() && parsed.ptr == end
        && result >= 1 && result <= maximum;
}

static void printSummary(const char* name, const UsageStats& stats)
{
    if (stats.count() == 0) return;
    std::cout << name << " average: " << stats.average() << " %, maximum: "
              << stats.maximum() << " %, sustained high episodes: "
              << stats.highEpisodes() << '\n';
}

int main(int argc, char* argv[])
{
    int interval = 1;
    int total = 20;

    if ((argc > 1 && !parseNumber(argv[1], 60, interval)) ||
        (argc > 2 && !parseNumber(argv[2], 3600, total)) || argc > 3)
    {
        std::cerr << "Usage: analyzer [interval 1-60] [samples 1-3600]\n";
        return 1;
    }

    const SystemInfo info = collectSystemInfo();
    std::cout << info.cpuName << " | " << info.logicalProcessors
              << " logical processors\n";

    CpuMonitor cpu;
    UsageStats cpuStats(85.0);
    UsageStats memoryStats(90.0);
    cpu.sample();

    for (int i = 0; i < total; ++i)
    {
        std::this_thread::sleep_for(std::chrono::seconds(interval));

        if (const auto usage = cpu.sample())
        {
            cpuStats.add(*usage);
            std::cout << "CPU: " << *usage << " %";
        }
        else
            std::cout << "CPU: unavailable";

        if (const auto memory = sampleMemory())
        {
            memoryStats.add(memory->usedPercent);
            std::cout << " | Memory: " << memory->usedPercent << " % used, "
                      << memory->availableBytes / (1024 * 1024)
                      << " MiB available\n";
        }
        else
            std::cout << " | Memory: unavailable\n";
    }

    printSummary("CPU", cpuStats);
    printSummary("Memory", memoryStats);
    return 0;
}
