/****************************************************************************
 * mainLanding
 * The landing screen shown at start-up: Settings, Timing and Exit buttons.
 ****************************************************************************/

#pragma once
#include "Forms/baseScreen.h"

// Forward declare the UI class generated from mainLanding.ui
namespace Ui
{
    class mainLanding;
}

namespace Forms::mainLanding
{
    // The landing screen shown when the app starts. Its layout lives in
    // mainLanding.ui: open that in Qt Designer to add or rearrange controls.
    class mainLanding : public Forms::baseScreen {
        Q_OBJECT
    public:
        explicit mainLanding(QWidget *host);
        ~mainLanding();

    private slots:
        void openSettings();    // "Open Settings" button
        void openTiming();      // "Open Timing" button

    private:
        Ui::mainLanding *ui;
    };
}
