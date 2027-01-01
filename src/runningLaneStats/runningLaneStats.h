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

    private:
        Ui::runningLaneStats *ui;
    };
}
