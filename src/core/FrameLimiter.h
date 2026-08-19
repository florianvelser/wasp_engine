#pragma once

#include <chrono>

class FrameLimiter
{
public:
    explicit FrameLimiter(double targetFPS = 0.0);

    void beginFrame();
    void endFrame();

    void setTargetFPS(double targetFPS);
    double getTargetFPS() const;

    void setBusyWaitTime(double milliseconds);
    double getBusyWaitTime() const;

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point frameStart;

    double targetFrameTimeSeconds;

    double busyWaitTimeSeconds;
};