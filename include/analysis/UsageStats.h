#pragma once

class UsageStats
{
public:
    explicit UsageStats(double limit) : threshold(limit) {}
    void add(double usage);
    int count() const { return samples; }
    double average() const { return samples ? sum / samples : 0.0; }
    double maximum() const { return highest; }
    int highEpisodes() const { return episodes; }

private:
    double threshold;
    int samples = 0;
    double sum = 0.0;
    double highest = 0.0;
    int streak = 0;
    int episodes = 0;
};
