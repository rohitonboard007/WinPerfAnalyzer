#include <iostream>
#include "collectors/SystemInfo.h"
#include <chrono>
#include <thread>
#include "collectors/CpuMonitor.h"
int main()
{
    const SystemInfo info = collectSystemInfo();

    std::cout << "Architecture:       " << info.architecture << '\n';
    std::cout << "Logical processors: " << info.logicalProcessors << '\n';

    if (info.ramAvailable)
    {
        const double gib = info.totalRamBytes / (1024.0 * 1024.0 * 1024.0);
        std::cout << "Usable RAM:         " << gib << " GiB\n";
    }
        std::cout << "CPU:                " << info.cpuName << '\n';
    std::cout << "Windows version:    " << info.windowsVersion << '\n';
        CpuMonitor cpu;
    cpu.sample();   // first reading is the starting point

    for (int i = 0; i < 20; ++i)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        const auto usage = cpu.sample();
        if (usage)
            std::cout << "CPU: " << *usage << " %\n";
        else
            std::cout << "CPU: unavailable\n";
    }
    return 0;
}