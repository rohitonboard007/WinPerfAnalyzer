#include <windows.h>
#include "collectors/CpuMonitor.h"

// FILETIME stores a 64-bit number in two halves; join them
static unsigned long long toNumber(const FILETIME& time)
{
    ULARGE_INTEGER value = {};
    value.LowPart = time.dwLowDateTime;
    value.HighPart = time.dwHighDateTime;
    return value.QuadPart;
}

std::optional<double> CpuMonitor::sample()
{
    FILETIME idle, kernel, user;
    if (!GetSystemTimes(&idle, &kernel, &user))
        return std::nullopt;   // the call failed

    const auto idleNow = toNumber(idle);
    const auto totalNow = toNumber(kernel) + toNumber(user);

    std::optional<double> usage;
    if (hasPrevious && totalNow > previousTotal)
    {
        const auto idleDelta = idleNow - previousIdle;
        const auto totalDelta = totalNow - previousTotal;
        if (idleDelta <= totalDelta)
            usage = 100.0 * (totalDelta - idleDelta) / totalDelta;
    }

    previousIdle = idleNow;
    previousTotal = totalNow;
    hasPrevious = true;
    return usage;
}