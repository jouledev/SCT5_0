#include "desktop.h"

std::unique_ptr<QWidget> Forms::desktop::createMainDesktop()
{
    std::unique_ptr<QWidget> poMainDesktop = std::make_unique<QWidget>();
    poMainDesktop->setWindowTitle("Pi Qt Application");

    poMainDesktop->setAutoFillBackground(true);
    QPalette palette = poMainDesktop->palette();
    palette.setColor(QPalette::Window, QColor(60, 120, 60)); // Green background
    poMainDesktop->setPalette(palette);

    return poMainDesktop;
}
