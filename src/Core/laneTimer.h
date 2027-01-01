/****************************************************************************
 * laneTimer
 * Counts the laps for one lane, and keeps its last and best lap times.
 ****************************************************************************/

#pragma once

#include <cstdint>
#include <string>

namespace Core
{
    // Counts laps and keeps the last and best lap times for one lane.
    //
    // It doesn't know or care what the trigger is (keyboard, GPIO...): whatever
    // detects the car calls trigger() with the time it happened.
    //
    // The first trigger starts the first lap. Each one after that completes a
    // lap and starts the next.
    class laneTimer
    {
    public:
        // The car has crossed the line. timeMs is in milliseconds, from any
        // clock that only runs forwards.
        void trigger(std::int64_t timeMs);

        int lapsCompleted() const;

        // The last lap time, ready for a 5-digit display:
        //     "-----"              no lap completed yet
        //     "0.001" to "60.000"  seconds
        //     "99.999"             longer than 60 seconds
        std::string lastLapText() const;

        // The best (shortest) lap time so far, in the same form
        std::string bestLapText() const;

    private:
        bool started = false;           // true once the first trigger has arrived
        std::int64_t lapStartMs = 0;    // when the current lap started
        std::int64_t lastLapMs = 0;     // these two only mean something once laps > 0
        std::int64_t bestLapMs = 0;
        int laps = 0;
    };
}
