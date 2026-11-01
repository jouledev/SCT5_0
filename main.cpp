#include <QFile>
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QPalette>
#include <QColor>
#include "ui.h"
#include "settingsform.h" // Include your Qt Designer generated form header


bool isRaspberryPi() {
    QFile file("/proc/cpuinfo");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        QString content = in.readAll();
        if (content.contains("Raspberry Pi", Qt::CaseInsensitive))
            return true;
    }
    return false;
}

int main(int argc, char *argv[]) {
// 1. Fallback to linuxfb if QT_QPA_PLATFORM isn't already set or passed via CLI
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")
    &&  isRaspberryPi()) {
            qputenv("QT_QPA_PLATFORM", "eglfs");
        // If /dev/fb0 doesn't exist (like on your Ubuntu host), 
        // it falls back to Qt's default desktop plugin (xcb/wayland).
    }

    QApplication app(argc, argv);

    std::unique_ptr<QWidget> poMainDesktop = ui::createMainDestop();

    // 3. Create the two buttons
    QPushButton *settingsButton = new QPushButton("Open Settings", poMainDesktop.get());
    QPushButton *exitButton = new QPushButton("Exit Application", poMainDesktop.get());

    // Give the buttons a explicit size so they look good on screen
    settingsButton->setFixedSize(250, 60);
    exitButton->setFixedSize(250, 60);

    // 4. Connect settings button to spawn your UI form cleanly on the heap
    QObject::connect(settingsButton, &QPushButton::clicked, [&poMainDesktop]() {
        settingsform *settingsDialog = new settingsform(poMainDesktop.get());
        
        // Automatically free memory when the window is closed
        settingsDialog->setAttribute(Qt::WA_DeleteOnClose);
        
        // Make it modal so clicks are trapped on this form until closed
        settingsDialog->setWindowModality(Qt::ApplicationModal);

        // Set a proper dialog size (e.g., 600x400 pixels)
        settingsDialog->resize(600, 400);
        
        // Center it precisely on top of your mainWindow
        settingsDialog->move(
            (poMainDesktop->width() - settingsDialog->width()) / 2,
            (poMainDesktop->height() - settingsDialog->height()) / 2
        );
        
        // Show the form
        settingsDialog->show();
    }); 

    // 4. Connect the exit button directly to Qt's event loop quit method
    QObject::connect(exitButton, &QPushButton::clicked, &app, &QCoreApplication::quit);

    // 5. Arrange the buttons vertically in the center of the screen
    QVBoxLayout *layout = new QVBoxLayout(poMainDesktop.get());
    layout->addStretch();               // Push content toward center from top
    layout->addWidget(settingsButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);             // Space between buttons
    layout->addWidget(exitButton, 0, Qt::AlignCenter);
    layout->addStretch();               // Push content toward center from bottom

    // 6. Display full-screen and run
    poMainDesktop->showFullScreen();

    int result = app.exec();

    // After app.exec() finishes (when quit is called):
    poMainDesktop->hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}