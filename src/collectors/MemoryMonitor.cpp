#include <windows.h>
#include "collectors/MemoryMonitor.h"

std::optional<MemorySample> sampleMemory()
{
    MEMORYSTATUSEX status = {};
    status.dwLength = sizeof(status);
    if (!GlobalMemoryStatusEx(&status) || status.ullTotalPhys == 0)
        return std::nullopt;

    const double used = 100.0 *
        (status.ullTotalPhys - status.ullAvailPhys) / status.ullTotalPhys;

    return MemorySample{status.ullTotalPhys, status.ullAvailPhys, used};
}
