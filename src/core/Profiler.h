#pragma once

#include <chrono>
#include <cstddef>
#include <string>
#include <unordered_map>

class Profiler
{
public:
    void beginFrame();
    void endFrame();

    void begin(const std::string& phase);
    void end(const std::string& phase);

    void update();

private:
    using Clock = std::chrono::steady_clock;

    struct PhaseData
    {
        double totalTimeMs = 0.0;
        int measurements = 0;

        Clock::time_point startTime;
        bool running = false;
    };

    std::size_t getMemoryUsageKB() const;
    std::size_t getPeakMemoryUsageKB() const;

    std::unordered_map<std::string, PhaseData> phases;

    Clock::time_point frameStart;

    double totalFrameTimeMs = 0.0;
    int frameMeasurements = 0;

    Clock::time_point lastMeasurementTime = Clock::now();

    int frameCount = 0;
};