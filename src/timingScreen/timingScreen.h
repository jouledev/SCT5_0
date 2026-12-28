#pragma once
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

    private:
        Ui::timingScreen *ui;
    };
}
