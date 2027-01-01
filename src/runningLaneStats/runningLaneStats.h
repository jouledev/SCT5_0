/****************************************************************************
 * runningLaneStats
 * Panel showing one lane's live statistics: laps completed and last lap time.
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

        void setLapsCompleted(int laps);
        void setLastLap(const QString &text);   // e.g. "12.345" (see Core::laneTimer::lastLapText)

    protected:
        // Scales the captions to suit the panel's height. (The digits scale by themselves.)
        void resizeEvent(QResizeEvent *event);

    private:
        Ui::runningLaneStats *ui;
    };
}
