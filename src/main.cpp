#include <memory>

#include <QApplication>
#include <QWidget>
#include <QFont>
#include <QFontDatabase>

#include "Core/utils.h"
#include "Forms/desktop.h"
#include "Forms/mainLanding/mainLanding.h"


// Load the Noto Sans files built into the app (listed in resources/resources.qrc),
// and make Noto Sans the default for every widget.
// In Designer, set only a widget's size/bold/italic - not its font family -
// so this default applies everywhere.
static void loadFonts()
{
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
}

// Load the fonts, then show the full-screen main "desktop" with the landing
// screen on top of it. The caller must keep the desktop for as long as the app
// runs: everything on the screen belongs to it.
static std::unique_ptr<QWidget> initialiseUi()
{
    loadFonts();

    std::unique_ptr<QWidget> poMainDesktop = Forms::desktop::createMainDesktop();
    poMainDesktop->showFullScreen();

    Forms::mainLanding::mainLanding *landing = new Forms::mainLanding::mainLanding(poMainDesktop.get());
    landing->open();

    return poMainDesktop;
}

int main(int argc, char *argv[]) {
    // 1. Choose the display backend. (This must be done before creating QApplication.)
    //    On a Pi, draw straight to the screen with eglfs (no X or Wayland needed).
    //    Anywhere else (e.g. the Ubuntu dev machine), leave it to Qt, which picks
    //    the desktop backend (xcb/wayland).
    //    Setting QT_QPA_PLATFORM yourself, or passing -platform <name>, overrides this.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM") && Core::isRaspberryPi()) {
        qputenv("QT_QPA_PLATFORM", "eglfs");
    }

    QApplication app(argc, argv);

    // 2. Show the main desktop and landing screen
    std::unique_ptr<QWidget> poMainDesktop = initialiseUi();

    // 3. Run until the landing screen's Exit button quits the event loop
    int result = app.exec();

    // 4. Clear the screen before exiting
    poMainDesktop->hide();
    app.processEvents(); // Flush remaining UI paint events to screen

    return result;
}
