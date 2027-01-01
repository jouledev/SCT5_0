/****************************************************************************
 * baseDialog
 * Base class for all on-screen dialogs: title bar, dragging, modal or not.
 ****************************************************************************/

#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>

// Base for all on-screen dialogs.
//
// Dialogs are drawn inside the main screen rather than as separate windows.
//   modal = true  : the rest of the screen is dimmed and can't be clicked
//                   until the dialog is closed.
//   modal = false : the rest of the screen stays usable, and several
//                   dialogs can be open at once.
//
// A dialog deletes itself when it is closed, so always create it with new:
//     settingsform *dlg = new settingsform(mainScreen);
//     dlg->open();
//
// Where a dialog appears is chosen by each form, in its constructor:
//     setOpenPosition(baseDialog::OpenCentred);      // always centred (default)
//     setOpenPosition(baseDialog::OpenLastPosition); // where it was last dragged to
namespace Forms
{
    class baseDialog : public QWidget {
        Q_OBJECT
    public:
        // Where the dialog appears when it opens
        enum OpenPosition {
            OpenCentred,        // centred on the screen every time
            OpenLastPosition    // where the user last dragged it to (centred the first time)
        };

        baseDialog(const QString &title, bool modal, QWidget *host);
        ~baseDialog();

        // Position the dialog (see OpenPosition) and show it
        void open();

        // Derived dialogs add their own widgets here
        QVBoxLayout *contentLayout;

    protected:
        // Any dialog (modal or not) can be dragged around by its title bar.
        void mousePressEvent(QMouseEvent *event);
        void mouseMoveEvent(QMouseEvent *event);
        void mouseReleaseEvent(QMouseEvent *event);

        // Keeps the Tab key inside the dialog
        bool focusNextPrevChild(bool next);

        // Sees every mouse click in the app, so that clicking anywhere in a
        // dialog - including on its buttons and text boxes - brings it to the front
        bool eventFilter(QObject *watched, QEvent *event);

        // Called by a form's constructor to choose where it opens
        void setOpenPosition(OpenPosition position);

        QLabel *titleLabel;
        QPushButton *closeButton;

    private slots:
        // Called by Qt whenever keyboard focus moves anywhere in the app
        void onFocusChanged(QWidget *oldWidget, QWidget *newWidget);

    private:
        // Show the dialog as active (has the keyboard) or inactive
        void setActiveLook(bool active);

        QWidget *overlay;   // dimmed layer behind a modal dialog (NULL if not modal)

        bool dragging;      // true while the title bar is being dragged
        QPoint dragOffset;  // where the title bar was grabbed, relative to the dialog

        OpenPosition openPosition;  // where the dialog appears when opened

        // Adjust a top-left position so the whole dialog stays on the screen
        QPoint keepOnScreen(QPoint pos);
    };
}
