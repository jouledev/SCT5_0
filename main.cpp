#include <memory>

#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

#include "utils.h"
#include "ui.h"
#include "settingsform.h" // Include your Qt Designer generated form header


int main(int argc, char *argv[]) {
    // 1. Choose the display backend.
    //    On a Pi, draw straight to the screen with eglfs (no X or Wayland needed).
    //    Anywhere else (e.g. the Ubuntu dev machine), leave it to Qt, which picks
    //    the desktop backend (xcb/wayland).
    //    Setting QT_QPA_PLATFORM yourself, or passing -platform <name>, overrides this.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM") && isRaspberryPi()) {
        qputenv("QT_QPA_PLATFORM", "eglfs");
    }

    QApplication app(argc, argv);

    // 2. Create the full-screen main "desktop"
    std::unique_ptr<QWidget> poMainDesktop = ui::createMainDestop();

    // 3. Create the two buttons
    QPushButton *settingsButton = new QPushButton("Open Settings", poMainDesktop.get());
    QPushButton *exitButton = new QPushButton("Exit Application", poMainDesktop.get());

    // Give the buttons an explicit size so they look good on screen
    settingsButton->setFixedSize(250, 60);
    exitButton->setFixedSize(250, 60);

    // 4. Settings button: show the settings form over a dimmed, click-blocking overlay
    QObject::connect(settingsButton, &QPushButton::clicked, [&poMainDesktop]() {
        // The form is a child widget drawn inside the main desktop, not a separate
        // window, so Qt's window modality doesn't apply to it. Instead, cover the
        // whole desktop with a translucent overlay: it swallows clicks and touches
        // aimed at anything behind the form, which makes the form modal in practice.
        QWidget *overlay = new QWidget(poMainDesktop.get());
        overlay->setAttribute(Qt::WA_StyledBackground, true);
        overlay->setStyleSheet("background-color: rgba(0, 0, 0, 120);");
        overlay->setGeometry(poMainDesktop->rect());

        settingsform *settingsDialog = new settingsform(overlay);

        // Free the form when it's closed, and take the overlay away with it
        settingsDialog->setAttribute(Qt::WA_DeleteOnClose);
        QObject::connect(settingsDialog, &QObject::destroyed, overlay, &QObject::deleteLater);

        // Set a proper dialog size (e.g., 600x400 pixels) and centre it on screen
        settingsDialog->resize(600, 400);
        settingsDialog->move(
            (overlay->width() - settingsDialog->width()) / 2,
            (overlay->height() - settingsDialog->height()) / 2
        );

        overlay->show();
        settingsDialog->show();
        overlay->raise();
        settingsDialog->setFocus(); // keep keyboard input on the form, not the buttons behind
    });

    // 5. Exit button: quit Qt's event loop
    QObject::connect(exitButton, &QPushButton::clicked, &app, &QCoreApplication::quit);

    // 6. Arrange the buttons vertically in the center of the screen
    QVBoxLayout *layout = new QVBoxLayout(poMainDesktop.get());
    layout->addStretch();               // Push content toward center from top
    layout->addWidget(settingsButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);             // Space between buttons
    layout->addWidget(exitButton, 0, Qt::AlignCenter);
    layout->addStretch();               // Push content toward center from bottom

    // 7. Display full-screen and run
    poMainDesktop->showFullScreen();

    int result = app.exec();

    // After app.exec() finishes (when quit is called): clear the screen before exiting
    poMainDesktop->hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}
