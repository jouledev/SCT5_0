/****************************************************************************
 * runningLaneStats
 * Panel showing one lane's laps, last lap and best lap, in its lane colour.
 ****************************************************************************/

#pragma once
#include <QWidget>

// Forward declare the UI class generated from runningLaneStats.ui
namespace Ui
{
    class runningLaneStats;
}

namespace Forms::runningLaneStats
{
    // Panel of live statistics for one running lane.
    // Its blocks and captions are in runningLaneStats.ui: open that in Qt Designer to
    // change their text and style. Their positions and sizes there are only a guide:
    // resizeEvent() sets the real ones to suit the panel.
    class runningLaneStats : public QWidget {
        Q_OBJECT
    public:
        explicit runningLaneStats(QWidget *parent = nullptr);
        ~runningLaneStats();

        // Colours for the bar on the left and for the digits, as "#rrggbb"
        void setColours(const QString &bar, const QString &digits);

        void setLapsCompleted(int laps);
        void setLastLap(const QString &text);   // e.g. "12.345" (see Core::laneTimer::lastLapText)
        void setBestLap(const QString &text);

    protected:
        // Sizes and places the colour bar, blocks and captions to suit the panel
        void resizeEvent(QResizeEvent *event);

    private:
        Ui::runningLaneStats *ui;
    };
}
