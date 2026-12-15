#include "analysis/UsageStats.h"

void UsageStats::add(double usage)
{
    ++samples;
    sum += usage;
    if (usage > highest) highest = usage;

    streak = (usage >= threshold) ? streak + 1 : 0;
    if (streak == 5) ++episodes;
}
