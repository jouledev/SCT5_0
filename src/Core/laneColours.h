/****************************************************************************
 * laneColours
 * The default colour of each lane, by the number of lanes on the track.
 ****************************************************************************/

#pragma once

namespace Core
{
    // One lane's colour, as "#rrggbb" values
    struct laneColour {
        const char *name;
        const char *bar;        // the true colour, for solid areas
        const char *digits;     // light enough to read on the dark background
    };

    // The default colour for a lane (1 = first lane) on a track with laneCount
    // lanes. To change the defaults, edit the lists in laneColours.cpp.
    laneColour defaultLaneColour(int laneCount, int laneNumber);
}
