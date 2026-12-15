#pragma once

class CpuStats
{
public:
    void add(double usage);
    int count() const { return samples; }
    double average() const { return samples ? sum / samples : 0.0; }
    double maximum() const { return highest; }
    int highEpisodes() const { return episodes; }

private:
    int samples = 0;
    double sum = 0.0;
    double highest = 0.0;
    int streak = 0;     // high readings in a row
    int episodes = 0;   // times the streak reached 5
};