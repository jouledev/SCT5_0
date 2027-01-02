#include "timingScreen.h"
#include "ui_timingScreen.h"   // Generated automatically by CMake from timingScreen.ui

#include "Core/laneColours.h"

namespace Forms::timingScreen
{
    timingScreen::timingScreen(QWidget *host, int laneCount)
        : Forms::baseScreen(host),
          ui(new Ui::timingScreen)
    {
        // 1. Create a container widget for the Designer layout
        QWidget *contentWidget = new QWidget(this);

        // 2. Set up the Designer layout on that container
        ui->setupUi(contentWidget);

        // 3. Fill the screen with it
        contentLayout->addWidget(contentWidget);

        // 4. Close button (bottom right): close the screen and return to the desktop
        connect(ui->closeButton, &QPushButton::clicked, this, &QWidget::close);

        // 5. Add a panel for each lane, sharing the height equally, with no laps yet
        if (laneCount < 1)
            laneCount = 1;
        if (laneCount > maxLanes)
            laneCount = maxLanes;

        for (int i = 0; i < laneCount; i++) {
            laneInfo lane;
            lane.panel = new runningLaneStats::runningLaneStats(contentWidget);
            ui->lanesLayout->addWidget(lane.panel, 1);

            const Core::laneColour colour = Core::defaultLaneColour(laneCount, i + 1);
            lane.panel->setColours(colour.bar, colour.digits);

            showStats(lane);
            lanes.push_back(lane);
        }

        // 6. Start the clock
        clock.start();
    }

    timingScreen::~timingScreen()
    {
        delete ui;
    }

    void timingScreen::keyPressEvent(QKeyEvent *event)
    {
        // Keys for lanes that aren't showing do nothing.
        // Holding a key down sends repeated presses: only the first one counts.
        const int laneNumber = event->key() - Qt::Key_0;
        if (laneNumber >= 1 && laneNumber <= (int)lanes.size()) {
            if (!event->isAutoRepeat())
                laneTriggered(laneNumber);
            return;
        }

        Forms::baseScreen::keyPressEvent(event);
    }

    void timingScreen::laneTriggered(int laneNumber)
    {
        const qint64 now = clock.elapsed();     // read first, so the display work can't delay it

        laneInfo &lane = lanes[laneNumber - 1];
        lane.timer.trigger(now);
        showStats(lane);
    }

    void timingScreen::showStats(const laneInfo &lane)
    {
        lane.panel->setLapsCompleted(lane.timer.lapsCompleted());
        lane.panel->setLastLap(QString::fromStdString(lane.timer.lastLapText()));
        lane.panel->setBestLap(QString::fromStdString(lane.timer.bestLapText()));
    }
}
