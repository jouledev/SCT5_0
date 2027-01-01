#include "laneColours.h"

namespace
{
    //                                name      bar        digits
    const Core::laneColour white  = { "White",  "#ffffff", "#ffffff" };
    const Core::laneColour red    = { "Red",    "#e00000", "#ff5a5a" };
    const Core::laneColour green  = { "Green",  "#00a030", "#4cd964" };
    const Core::laneColour orange = { "Orange", "#ff8000", "#ff9a3c" };
    const Core::laneColour blue   = { "Blue",   "#0050ff", "#6ea8ff" };
    const Core::laneColour yellow = { "Yellow", "#ffd800", "#ffd800" };

    // The usual colours for 2, 4 and 6 lanes, from lane 1.
    // Other common choices:
    //     2 lanes: yellow, blue
    //     4 lanes: yellow, blue, white, red
    const Core::laneColour *twoLanes[]  = { &white, &red };
    const Core::laneColour *fourLanes[] = { &red, &white, &blue, &yellow };
    const Core::laneColour *sixLanes[]  = { &red, &white, &green, &orange, &blue, &yellow };
}

Core::laneColour Core::defaultLaneColour(int laneCount, int laneNumber)
{
    // An odd number of lanes uses the start of the next list up
    const laneColour **list = sixLanes;
    int listSize = 6;

    if (laneCount <= 2) {
        list = twoLanes;
        listSize = 2;
    } else if (laneCount <= 4) {
        list = fourLanes;
        listSize = 4;
    }

    if (laneNumber < 1 || laneNumber > listSize)
        return white;
    return *list[laneNumber - 1];
}
