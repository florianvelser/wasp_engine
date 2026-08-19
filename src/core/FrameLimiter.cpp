#include "FrameLimiter.h"

#include <thread>

FrameLimiter::FrameLimiter(double targetFPS)
    : targetFrameTimeSeconds(0.0),
      busyWaitTimeSeconds(0.0005) // 0.5 ms
{
    setTargetFPS(targetFPS);
}

void FrameLimiter::beginFrame()
{
    frameStart = Clock::now();
}

void FrameLimiter::endFrame()
{
    if (targetFrameTimeSeconds <= 0.0)
    {
        return;
    }

    const auto targetFrameEnd =
        frameStart +
        std::chrono::duration_cast<Clock::duration>(
            std::chrono::duration<double>(
                targetFrameTimeSeconds
            )
        );

    while (true)
    {
        const auto now = Clock::now();

        if (now >= targetFrameEnd)
        {
            break;
        }

        const auto remaining =
            targetFrameEnd - now;

        const double remainingSeconds =
            std::chrono::duration<double>(
                remaining
            ).count();

        if (remainingSeconds > busyWaitTimeSeconds)
        {
            const double sleepSeconds =
                remainingSeconds - busyWaitTimeSeconds;

            std::this_thread::sleep_for(
                std::chrono::duration<double>(
                    sleepSeconds
                )
            );
        }
        else
        {
            break;
        }
    }

    while (Clock::now() < targetFrameEnd)
    {
        // Busy-Wait
    }
}

void FrameLimiter::setTargetFPS(double targetFPS)
{
    if (targetFPS <= 0.0)
    {
        targetFrameTimeSeconds = 0.0;
        return;
    }

    targetFrameTimeSeconds =
        1.0 / targetFPS;
}

double FrameLimiter::getTargetFPS() const
{
    if (targetFrameTimeSeconds <= 0.0)
    {
        return 0.0;
    }

    return 1.0 / targetFrameTimeSeconds;
}

void FrameLimiter::setBusyWaitTime(double milliseconds)
{
    if (milliseconds < 0.0)
    {
        milliseconds = 0.0;
    }

    busyWaitTimeSeconds =
        milliseconds / 1000.0;
}

double FrameLimiter::getBusyWaitTime() const
{
    return busyWaitTimeSeconds * 1000.0;
}