#include <cstdio>

#include "laneTimer.h"

// A lap time as text for a 5-digit display (see lastLapText in laneTimer.h)
static std::string lapText(std::int64_t lapMs)
{
    const std::int64_t longestLapMs = 60000;

    if (lapMs > longestLapMs)
        return "99.999";

    char text[16];
    std::snprintf(text, sizeof(text), "%d.%03d", (int)(lapMs / 1000), (int)(lapMs % 1000));
    return text;
}

void Core::laneTimer::trigger(std::int64_t timeMs)
{
    if (started) {
        lastLapMs = timeMs - lapStartMs;
        if (lastLapMs < 1)
            lastLapMs = 1;      // shortest time that can be shown: 0.001

        if (laps == 0 || lastLapMs < bestLapMs)
            bestLapMs = lastLapMs;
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
    return laps == 0 ? "-----" : lapText(lastLapMs);
}

std::string Core::laneTimer::bestLapText() const
{
    return laps == 0 ? "-----" : lapText(bestLapMs);
}
