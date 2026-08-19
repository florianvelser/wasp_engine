#include "Profiler.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

void Profiler::beginFrame()
{
    frameStart = Clock::now();
}

void Profiler::endFrame()
{
    const auto now = Clock::now();

    const double frameTimeMs =
        std::chrono::duration<double, std::milli>(
            now - frameStart
        ).count();

    totalFrameTimeMs += frameTimeMs;
    ++frameMeasurements;

    ++frameCount;
}

void Profiler::begin(const std::string& phase)
{
    auto& data = phases[phase];

    data.startTime = Clock::now();
    data.running = true;
}

void Profiler::end(const std::string& phase)
{
    const auto iterator = phases.find(phase);

    if (iterator == phases.end())
    {
        return;
    }

    auto& data = iterator->second;

    if (!data.running)
    {
        return;
    }

    const auto endTime = Clock::now();

    const double elapsedMs =
        std::chrono::duration<double, std::milli>(
            endTime - data.startTime
        ).count();

    data.totalTimeMs += elapsedMs;
    ++data.measurements;

    data.running = false;
}

void Profiler::update()
{
    const auto now = Clock::now();

    const double elapsedSeconds =
        std::chrono::duration<double>(
            now - lastMeasurementTime
        ).count();

    if (elapsedSeconds < 1.0)
    {
        return;
    }

    const double fps =
        frameCount / elapsedSeconds;

    double uncappedFPS = 0.0;

    if (frameMeasurements > 0)
    {
        const double averageFrameTimeMs =
            totalFrameTimeMs / frameMeasurements;

        if (averageFrameTimeMs > 0.0)
        {
            uncappedFPS =
                1000.0 / averageFrameTimeMs;
        }
    }

    const double currentMemoryMB =
        getMemoryUsageKB() / 1024.0;

    const double peakMemoryMB =
        getPeakMemoryUsageKB() / 1024.0;

    std::cout << '\n';
    std::cout << "================ PROFILER ================\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout
        << "FPS:          "
        << fps
        << '\n';

    std::cout
        << "Uncapped FPS: "
        << uncappedFPS
        << '\n';

    std::cout
        << "RAM:          "
        << currentMemoryMB
        << " MB\n";

    std::cout
        << "Peak RAM:     "
        << peakMemoryMB
        << " MB\n";

    std::cout << "\nPhases:\n";

    for (const auto& [name, data] : phases)
    {
        if (data.measurements == 0)
        {
            std::cout
                << "  "
                << name
                << ": no measurements\n";

            continue;
        }

        const double averageTimeMs =
            data.totalTimeMs / data.measurements;

        std::cout
            << "  "
            << std::left
            << std::setw(15)
            << name
            << ": "
            << std::right
            << std::setw(8)
            << averageTimeMs
            << " ms\n";
    }

    std::cout << "===========================================\n";

    frameCount = 0;

    totalFrameTimeMs = 0.0;
    frameMeasurements = 0;

    lastMeasurementTime = now;

    for (auto& [name, data] : phases)
    {
        data.totalTimeMs = 0.0;
        data.measurements = 0;
    }
}

std::size_t Profiler::getMemoryUsageKB() const
{
    std::ifstream file("/proc/self/status");

    std::string line;

    while (std::getline(file, line))
    {
        if (line.starts_with("VmRSS:"))
        {
            std::size_t value = 0;

            std::sscanf(
                line.c_str(),
                "VmRSS: %zu kB",
                &value
            );

            return value;
        }
    }

    return 0;
}

std::size_t Profiler::getPeakMemoryUsageKB() const
{
    std::ifstream file("/proc/self/status");

    std::string line;

    while (std::getline(file, line))
    {
        if (line.starts_with("VmHWM:"))
        {
            std::size_t value = 0;

            std::sscanf(
                line.c_str(),
                "VmHWM: %zu kB",
                &value
            );

            return value;
        }
    }

    return 0;
}