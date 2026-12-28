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
    }

    timingScreen::~timingScreen()
    {
        delete ui;
    }
}
