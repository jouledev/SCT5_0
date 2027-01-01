#include <cstdio>

#include "laneTimer.h"

void Core::laneTimer::trigger(std::int64_t timeMs)
{
    if (started) {
        lastLapMs = timeMs - lapStartMs;
        if (lastLapMs < 1)
            lastLapMs = 1;      // shortest time that can be shown: 0.001
        laps++;
    }

    started = true;
    lapStartMs = timeMs;
}

int Core::laneTimer::lapsCompleted() const
{
    return laps;
}

std::string Core::laneTimer::lastLapText() const
{
    const std::int64_t longestLapMs = 60000;

    if (laps == 0)
        return "-----";
    if (lastLapMs > longestLapMs)
        return "99.999";

    char text[16];
    std::snprintf(text, sizeof(text), "%d.%03d",
                  (int)(lastLapMs / 1000), (int)(lastLapMs % 1000));
    return text;
}
