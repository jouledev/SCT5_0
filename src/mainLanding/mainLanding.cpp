#include <QApplication>

#include "mainLanding.h"
#include "ui_mainLanding.h"     // Generated automatically by CMake from mainLanding.ui

#include "settingsDialog/settingsDialog.h"
#include "timingScreen/timingScreen.h"

namespace mainLanding
{
    mainLanding::mainLanding(QWidget *host)
        : Forms::baseScreen(host),
          ui(new Ui::mainLanding)
    {
        // 1. Look: the green background, with Qt's normal button style.
        //    This replaces baseScreen's default dark look for this screen only.
        //    (A palette rather than a stylesheet, so the buttons are drawn exactly as Qt normally draws them.)
        setStyleSheet("");
        setAutoFillBackground(true);
        QPalette pal = palette();
        pal.setColor(QPalette::Window, QColor(60, 120, 60));
        setPalette(pal);

        // 2. Create a container widget for the Designer layout
        QWidget *contentWidget = new QWidget(this);

        // 3. Set up the Designer layout on that container
        ui->setupUi(contentWidget);

        // 4. Fill the screen with it
        contentLayout->addWidget(contentWidget);

        // 5. Buttons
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
        // Full-screen, on top of this one; deletes itself when closed
        timingScreen::timingScreen *timing = new timingScreen::timingScreen(this);
        timing->open();
    }
}
