#include <QFile>
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QPalette>
#include <QColor>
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

    // 1. Create the root full-screen window
    QWidget mainWindow;
    mainWindow.setWindowTitle("Pi Qt Application");

    // 2. Set an explicit solid grey background (fixes mouse cursor artifacts)
    mainWindow.setAutoFillBackground(true);
    QPalette palette = mainWindow.palette();
    palette.setColor(QPalette::Window, QColor(60, 120, 60)); // Dark grey background
    mainWindow.setPalette(palette);

    // 3. Create the two buttons
    QPushButton *settingsButton = new QPushButton("Open Settings", &mainWindow);
    QPushButton *exitButton = new QPushButton("Exit Application", &mainWindow);

    // Give the buttons a explicit size so they look good on screen
    settingsButton->setFixedSize(250, 60);
    exitButton->setFixedSize(250, 60);

    // 4. Connect settings button to spawn your UI form cleanly on the heap
    QObject::connect(settingsButton, &QPushButton::clicked, [&mainWindow]() {
        settingsform *settingsDialog = new settingsform(&mainWindow);
        
        // Automatically free memory when the window is closed
        settingsDialog->setAttribute(Qt::WA_DeleteOnClose);
        
        // Make it modal so clicks are trapped on this form until closed
        settingsDialog->setWindowModality(Qt::ApplicationModal);

        // Set a proper dialog size (e.g., 600x400 pixels)
        settingsDialog->resize(600, 400);
        
        // Center it precisely on top of your mainWindow
        settingsDialog->move(
            (mainWindow.width() - settingsDialog->width()) / 2,
            (mainWindow.height() - settingsDialog->height()) / 2
        );
        
        // Show the form
        settingsDialog->show();
    }); 

    // 4. Connect the exit button directly to Qt's event loop quit method
    QObject::connect(exitButton, &QPushButton::clicked, &app, &QCoreApplication::quit);

    // 5. Arrange the buttons vertically in the center of the screen
    QVBoxLayout *layout = new QVBoxLayout(&mainWindow);
    layout->addStretch();               // Push content toward center from top
    layout->addWidget(settingsButton, 0, Qt::AlignCenter);
    layout->addSpacing(20);             // Space between buttons
    layout->addWidget(exitButton, 0, Qt::AlignCenter);
    layout->addStretch();               // Push content toward center from bottom

    // 6. Display full-screen and run
    mainWindow.showFullScreen();

    int result = app.exec();

    // After app.exec() finishes (when quit is called):
    mainWindow.hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}