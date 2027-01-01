#pragma once
#include <QElapsedTimer>
#include <QKeyEvent>

#include "Core/laneTimer.h"
#include "Forms/baseScreen.h"

// Forward declare the UI class generated from timingScreen.ui
namespace Ui
{
    class timingScreen;
}

namespace timingScreen
{
    // Full-screen timing display. Its layout lives in timingScreen.ui:
    // open that in Qt Designer to add or rearrange controls.
    class timingScreen : public Forms::baseScreen {
        Q_OBJECT
    public:
        explicit timingScreen(QWidget *host);
        ~timingScreen();

    protected:
        // Test triggers, standing in for the GPIO: key 1 = lane 1, key 2 = lane 2
        void keyPressEvent(QKeyEvent *event);

    private:
        // A car has crossed the line in this lane (1 or 2)
        void laneTriggered(int lane);

        // Show both lanes' current figures
        void showStats();

        Ui::timingScreen *ui;

        QElapsedTimer clock;        // runs from when the screen is created
        Core::laneTimer lane1Timer;
        Core::laneTimer lane2Timer;
    };
}
