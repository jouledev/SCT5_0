#include <QApplication>

#include "mainLanding.h"
#include "ui_mainLanding.h"     // Generated automatically by CMake from mainLanding.ui

#include "Forms/settingsDialog/settingsDialog.h"
#include "Forms/timingScreen/timingScreen.h"

namespace Forms::mainLanding
{
    mainLanding::mainLanding(QWidget *host)
        : Forms::baseScreen(host, false),   // false: none of baseScreen's dark look
          ui(new Ui::mainLanding)
    {
        // 1. Create a container widget for the Designer layout
        QWidget *contentWidget = new QWidget(this);

        // 2. Set up the Designer layout on that container. The green background
        //    is set there too (the form's palette and autoFillBackground).
        ui->setupUi(contentWidget);

        // 3. Fill the screen with it
        contentLayout->addWidget(contentWidget);

        // 4. Buttons
        connect(ui->settingsButton, &QPushButton::clicked, this, &mainLanding::openSettings);
        connect(ui->timingButton, &QPushButton::clicked, this, &mainLanding::openTiming);
        connect(ui->exitButton, &QPushButton::clicked, qApp, &QCoreApplication::quit);
    }

    mainLanding::~mainLanding()
    {
        delete ui;
    }

    void mainLanding::openSettings()
    {
        // Modal (see settingsDialog.cpp); deletes itself when closed
        settingsDialog::settingsDialog *settings = new settingsDialog::settingsDialog(this);
        settings->open();
    }

    void mainLanding::openTiming()
    {
        // How many lanes to show: 1 to 6. Will come from the settings dialog later.
        const int laneCount = 2;

        // Full-screen, on top of this one; deletes itself when closed
        timingScreen::timingScreen *timing = new timingScreen::timingScreen(this, laneCount);
        timing->open();
    }
}
