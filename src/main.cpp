#include <memory>

#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

#include "Core/utils.h"
#include "Forms/desktop.h"
#include "settingsDialog/settingsDialog.h"
#include "timingScreen/timingScreen.h"


int main(int argc, char *argv[]) {
    // 1. Choose the display backend.
    //    On a Pi, draw straight to the screen with eglfs (no X or Wayland needed).
    //    Anywhere else (e.g. the Ubuntu dev machine), leave it to Qt, which picks
    //    the desktop backend (xcb/wayland).
    //    Setting QT_QPA_PLATFORM yourself, or passing -platform <name>, overrides this.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM") && Core::isRaspberryPi()) {
        qputenv("QT_QPA_PLATFORM", "eglfs");
    }

    QApplication app(argc, argv);

    // 2. Create the full-screen main "desktop"
    std::unique_ptr<QWidget> poMainDesktop = Forms::desktop::createMainDesktop();

    // 3. Create the buttons
    QPushButton *settingsButton = new QPushButton("Open Settings", poMainDesktop.get());
    QPushButton *timingButton = new QPushButton("Open Timing", poMainDesktop.get());
    QPushButton *exitButton = new QPushButton("Exit Application", poMainDesktop.get());

    // Give the buttons an explicit size so they look good on screen
    settingsButton->setFixedSize(250, 60);
    timingButton->setFixedSize(250, 60);
    exitButton->setFixedSize(250, 60);

    // 4. Settings button: open the settings form (it's modal - see settingsDialog.cpp)
    QObject::connect(settingsButton, &QPushButton::clicked, [&poMainDesktop]() {
        settingsDialog::settingsDialog *settings = new settingsDialog::settingsDialog(poMainDesktop.get());
        settings->open();     // deletes itself when closed
    });

    // 5. Timing button: open the full-screen timing screen
    QObject::connect(timingButton, &QPushButton::clicked, [&poMainDesktop]() {
        timingScreen::timingScreen *timing = new timingScreen::timingScreen(poMainDesktop.get());
        timing->open();             // deletes itself when closed
    });

    // 6. Exit button: quit Qt's event loop
    QObject::connect(exitButton, &QPushButton::clicked, &app, &QCoreApplication::quit);

    // 7. Arrange the buttons vertically in the center of the screen
    QVBoxLayout *layout = new QVBoxLayout(poMainDesktop.get());
    layout->addStretch();               // Push content toward center from top
    layout->addWidget(settingsButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);             // Space between buttons
    layout->addWidget(timingButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);
    layout->addWidget(exitButton, 0, Qt::AlignCenter);
    layout->addStretch();               // Push content toward center from bottom

    // 8. Display full-screen and run
    poMainDesktop->showFullScreen();

    int result = app.exec();

    // After app.exec() finishes (when quit is called): clear the screen before exiting
    poMainDesktop->hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}
