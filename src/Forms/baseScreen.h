/****************************************************************************
 * baseScreen
 * Base class for all full-screen forms.
 ****************************************************************************/

#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QEvent>

// Base for full-screen forms.
//
// A screen form covers the whole "desktop": no title bar, no frame, no
// dragging. It stays sized to the screen, so a Designer layout stretches
// to fit whatever monitor is attached.
//
// Dialogs opened from a screen form (or from a dialog on it) belong to it:
// they appear on top of it, and they close when it closes.
//
// It only closes when your code calls close() (e.g. from a button); Esc does
// nothing. It deletes itself when closed, so always create it with new:
//     myscreen *scr = new myscreen(mainDesktop);
//     scr->open();
namespace Forms
{
    class baseScreen : public QWidget {
        Q_OBJECT
    public:
        // useDefaultLook: true (the default) gives the screen baseScreen's dark
        // background and button style. Pass false to have no styling at all from
        // baseScreen, e.g. when the look is set in the screen's Designer form.
        explicit baseScreen(QWidget *host, bool useDefaultLook = true);
        ~baseScreen();

        // Fill the screen and show
        void open();

        // Derived screens add their own widgets here
        QVBoxLayout *contentLayout;

    protected:
        // Keeps the Tab key on this screen's own controls
        bool focusNextPrevChild(bool next);

        // Watches the desktop, to stay the same size as it
        bool eventFilter(QObject *watched, QEvent *event);

    private:
        // True if a widget is one of this screen's own controls
        // (not something inside one of its dialogs)
        bool isOwnControl(QWidget *w);
    };
}
