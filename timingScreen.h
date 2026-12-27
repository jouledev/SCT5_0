#pragma once
#include "Forms/baseScreen.h"

// Forward declare the UI namespace generated from timingScreen.ui
namespace Ui {
class timingScreen;
}

// Full-screen timing display. Its layout lives in timingScreen.ui:
// open that in Qt Designer to add or rearrange controls.
class timingScreen : public baseScreen {
    Q_OBJECT
public:
    explicit timingScreen(QWidget *host);
    ~timingScreen();

private:
    Ui::timingScreen *ui;
};
