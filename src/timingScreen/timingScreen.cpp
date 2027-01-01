#include "timingScreen.h"
#include "ui_timingScreen.h"   // Generated automatically by CMake from timingScreen.ui

namespace timingScreen
{
    timingScreen::timingScreen(QWidget *host)
        : Forms::baseScreen(host),
          ui(new Ui::timingScreen)
    {
        // 1. Create a container widget for the Designer layout
        QWidget *contentWidget = new QWidget(this);

        // 2. Set up the Designer layout on that container
        ui->setupUi(contentWidget);

        // 3. Fill the screen with it
        contentLayout->addWidget(contentWidget);

        // The two lane panels from the .ui are ui->lane1Stats and ui->lane2Stats

        // 4. Close button (bottom right): close the screen and return to the desktop
        connect(ui->closeButton, &QPushButton::clicked, this, &QWidget::close);

        // 5. Start the clock, and show the lanes with no laps yet
        clock.start();
        showStats();
    }

    timingScreen::~timingScreen()
    {
        delete ui;
    }

    void timingScreen::keyPressEvent(QKeyEvent *event)
    {
        // Holding a key down sends repeated presses: only the first one counts
        if (event->key() == Qt::Key_1 || event->key() == Qt::Key_2) {
            if (!event->isAutoRepeat())
                laneTriggered(event->key() == Qt::Key_1 ? 1 : 2);
            return;
        }

        Forms::baseScreen::keyPressEvent(event);
    }

    void timingScreen::laneTriggered(int lane)
    {
        const qint64 now = clock.elapsed();     // read first, so the display work can't delay it

        if (lane == 1)
            lane1Timer.trigger(now);
        else
            lane2Timer.trigger(now);

        showStats();
    }

    void timingScreen::showStats()
    {
        ui->lane1Stats->setLapsCompleted(lane1Timer.lapsCompleted());
        ui->lane1Stats->setLastLap(QString::fromStdString(lane1Timer.lastLapText()));

        ui->lane2Stats->setLapsCompleted(lane2Timer.lapsCompleted());
        ui->lane2Stats->setLastLap(QString::fromStdString(lane2Timer.lastLapText()));
    }
}
