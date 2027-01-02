/****************************************************************************
 * settingsDialog
 * The application settings dialog (modal).
 ****************************************************************************/

#pragma once
#include "Forms/baseDialog.h"

// Forward declare the UI class generated from settingsDialog.ui
namespace Ui
{
    class settingsDialog;
}

namespace Forms::settingsDialog
{
    // The application settings dialog (modal).
    // Its layout lives in settingsDialog.ui: open that in Qt Designer to change it.
    class settingsDialog : public Forms::baseDialog {
        Q_OBJECT
    public:
        explicit settingsDialog(QWidget *host);
        ~settingsDialog();

    private:
        Ui::settingsDialog *ui;
    };
}
