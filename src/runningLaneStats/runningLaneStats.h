/****************************************************************************
 * runningLaneStats
 * Panel showing one lane's laps completed and last lap time, in its lane colour.
 ****************************************************************************/

#pragma once
#include <QWidget>

// Forward declare the UI class generated from runningLaneStats.ui
namespace Ui
{
    class runningLaneStats;
}

namespace runningLaneStats
{
    // Panel of live statistics for one running lane.
    // Its layout lives in runningLaneStats.ui: open that in Qt Designer to change it.
    class runningLaneStats : public QWidget {
        Q_OBJECT
    public:
        explicit runningLaneStats(QWidget *parent = nullptr);
        ~runningLaneStats();

        // Colours for the bar on the left and for the digits, as "#rrggbb"
        void setColours(const QString &bar, const QString &digits);

        void setLapsCompleted(int laps);
        void setLastLap(const QString &text);   // e.g. "12.345" (see Core::laneTimer::lastLapText)

    protected:
        // Scales the captions and colour bar to suit the panel. (The digits scale by themselves.)
        void resizeEvent(QResizeEvent *event);

    private:
        Ui::runningLaneStats *ui;
    };
}
