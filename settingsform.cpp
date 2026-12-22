#include "settingsform.h"
#include "ui_settingsform.h" // Generated automatically by CMake from settingsform.ui

settingsform::settingsform(QWidget *host)
    : Forms::baseDialog("Application Settings", true /* modal */, host),
      ui(new Ui::settingsform)
{
    // 1. Create a container widget for your Designer layout
    QWidget *contentWidget = new QWidget(this);

    // Ensure inner UI doesn't override parent background   ??
    contentWidget->setStyleSheet("background: transparent;");

    // 2. Setup the UI onto that container widget
    ui->setupUi(contentWidget);

    // 3. Drop it into the baseDialog's content area (below the title bar)
    contentLayout->addWidget(contentWidget);

    // 4. Dialog size (e.g., 600x400 pixels)
    resize(600, 400);

    // 5. Open wherever the user last dragged it to
    setOpenPosition(OpenLastPosition);
}

settingsform::~settingsform() {
    delete ui;
}
