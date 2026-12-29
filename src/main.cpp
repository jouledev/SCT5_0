#include <memory>

#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFont>
#include <QFontDatabase>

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

    // 2. Fonts: load the Noto Sans files built into the app (listed in
    //    resources/resources.qrc), and make Noto Sans the default for every widget.
    //    In Designer, set only a widget's size/bold/italic - not its font family -
    //    so this default applies everywhere.
    const char *fontFiles[] = {
        ":/fonts/NotoSans-Regular.ttf",
        ":/fonts/NotoSans-Bold.ttf",
        ":/fonts/NotoSans-Italic.ttf",
        ":/fonts/NotoSans-BoldItalic.ttf",
        ":/fonts/NotoSans-Medium.ttf",
        ":/fonts/NotoSans-SemiBold.ttf",
    };
    for (const char *file : fontFiles) {
        if (QFontDatabase::addApplicationFont(file) == -1)
            qWarning("Could not load font %s", file);
    }
    QApplication::setFont(QFont("Noto Sans", 11));

    // 3. Create the full-screen main "desktop"
    std::unique_ptr<QWidget> poMainDesktop = Forms::desktop::createMainDesktop();

    // 4. Create the buttons
    QPushButton *settingsButton = new QPushButton("Open Settings", poMainDesktop.get());
    QPushButton *timingButton = new QPushButton("Open Timing", poMainDesktop.get());
    QPushButton *exitButton = new QPushButton("Exit Application", poMainDesktop.get());

    // Give the buttons an explicit size so they look good on screen
    settingsButton->setFixedSize(250, 60);
    timingButton->setFixedSize(250, 60);
    exitButton->setFixedSize(250, 60);

    // 5. Settings button: open the settings form (it's modal - see settingsDialog.cpp)
    QObject::connect(settingsButton, &QPushButton::clicked, [&poMainDesktop]() {
        settingsDialog::settingsDialog *settings = new settingsDialog::settingsDialog(poMainDesktop.get());
        settings->open();     // deletes itself when closed
    });

    // 6. Timing button: open the full-screen timing screen
    QObject::connect(timingButton, &QPushButton::clicked, [&poMainDesktop]() {
        timingScreen::timingScreen *timing = new timingScreen::timingScreen(poMainDesktop.get());
        timing->open();             // deletes itself when closed
    });

    // 7. Exit button: quit Qt's event loop
    QObject::connect(exitButton, &QPushButton::clicked, &app, &QCoreApplication::quit);

    // 8. Arrange the buttons vertically in the center of the screen
    QVBoxLayout *layout = new QVBoxLayout(poMainDesktop.get());
    layout->addStretch();               // Push content toward center from top
    layout->addWidget(settingsButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);             // Space between buttons
    layout->addWidget(timingButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);
    layout->addWidget(exitButton, 0, Qt::AlignCenter);
    layout->addStretch();               // Push content toward center from bottom

    // 9. Display full-screen and run
    poMainDesktop->showFullScreen();

    int result = app.exec();

    // After app.exec() finishes (when quit is called): clear the screen before exiting
    poMainDesktop->hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}
