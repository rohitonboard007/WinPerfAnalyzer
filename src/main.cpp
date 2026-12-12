#include <iostream>
#include "collectors/SystemInfo.h"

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
    return 0;
}