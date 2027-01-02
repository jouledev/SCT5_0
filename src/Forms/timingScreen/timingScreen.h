/****************************************************************************
 * timingScreen
 * Full-screen timing display, with a statistics panel for each of 1 to 6 lanes.
 ****************************************************************************/

#pragma once
#include <vector>

#include <QElapsedTimer>
#include <QKeyEvent>

#include "Core/laneTimer.h"
#include "Forms/baseScreen.h"
#include "Forms/runningLaneStats/runningLaneStats.h"

// Forward declare the UI class generated from timingScreen.ui
namespace Ui
{
    class timingScreen;
}

namespace Forms::timingScreen
{
    // Full-screen timing display, for monitors of 800x600 and up.
    //
    // Its layout lives in timingScreen.ui: open that in Qt Designer to add or
    // rearrange controls. The lane panels aren't in there, because their number
    // varies: the constructor adds them to the (empty) lanesLayout, where they
    // share the height equally. Each panel's own layout is runningLaneStats.ui.
    class timingScreen : public Forms::baseScreen {
        Q_OBJECT
    public:
        static const int maxLanes = 6;

        // laneCount: 1 to maxLanes
        timingScreen(QWidget *host, int laneCount);
        ~timingScreen();

    protected:
        // Test triggers, standing in for the GPIO: key 1 = lane 1, key 2 = lane 2...
        void keyPressEvent(QKeyEvent *event);

    private:
        // One lane: its timing, and the panel that shows it
        struct laneInfo {
            Core::laneTimer timer;
            runningLaneStats::runningLaneStats *panel;
        };

        // A car has crossed the line in this lane (1 = first lane)
        void laneTriggered(int laneNumber);

        // Show a lane's current figures on its panel
        void showStats(const laneInfo &lane);

        Ui::timingScreen *ui;

        QElapsedTimer clock;            // runs from when the screen is created
        std::vector<laneInfo> lanes;    // lanes[0] is lane 1
    };
}
