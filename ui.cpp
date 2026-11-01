#include "ui.h"

std::unique_ptr<QWidget> ui::createMainDestop()
{
    std::unique_ptr<QWidget> poMainDesktop = std::make_unique<QWidget>();
    poMainDesktop->setWindowTitle("Pi Qt Application");

    poMainDesktop->setAutoFillBackground(true);
    QPalette palette = poMainDesktop->palette();
    palette.setColor(QPalette::Window, QColor(60, 120, 60)); // Dark grey background
    poMainDesktop->setPalette(palette);

    return poMainDesktop;
}
