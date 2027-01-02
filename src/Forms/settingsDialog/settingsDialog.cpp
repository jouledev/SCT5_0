#include "settingsDialog.h"
#include "ui_settingsDialog.h"   // Generated automatically by CMake from settingsDialog.ui

namespace Forms::settingsDialog
{
    settingsDialog::settingsDialog(QWidget *host)
        : Forms::baseDialog("Application Settings", true /* modal */, host),
          ui(new Ui::settingsDialog)
    {
        // 1. Create a container widget for the Designer layout
        QWidget *contentWidget = new QWidget(this);

        // 2. Set up the Designer layout on that container
        ui->setupUi(contentWidget);

        // 3. Drop it into the baseDialog's content area (below the title bar)
        contentLayout->addWidget(contentWidget);

        // 4. Dialog size (e.g., 600x400 pixels)
        resize(600, 400);

        // 5. Open wherever the user last dragged it to
        setOpenPosition(OpenLastPosition);
    }

    settingsDialog::~settingsDialog()
    {
        delete ui;
    }
}
