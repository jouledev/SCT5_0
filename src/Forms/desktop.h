/****************************************************************************
 * desktop
 * Creates the full-screen main desktop that everything else sits on.
 ****************************************************************************/

#pragma once

#include <memory>
#include <QWidget>

namespace Forms
{
    // The full-screen main "desktop" that everything else sits on
    class desktop
    {
    public:
        // Create the desktop widget (shown full-screen by main.cpp)
        static std::unique_ptr<QWidget> createMainDesktop();
    };
}
