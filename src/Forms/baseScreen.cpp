#include "baseScreen.h"

Forms::baseScreen::baseScreen(QWidget *host, bool useDefaultLook)
    : QWidget(host->window())
{
    // Free the screen's memory when it is closed. Its dialogs are its
    // children, so they are deleted along with it.
    setAttribute(Qt::WA_DeleteOnClose);

    // Ensures custom widgets honor background color styles on embedded backends
    setAttribute(Qt::WA_StyledBackground, true);

    // Default look (unless the derived screen asked for none); derived screens
    // can add to or override this
    if (useDefaultLook)
        setStyleSheet(
            "Forms--baseScreen { background-color: #202020; }"
            "QLabel { color: #ffffff; background: transparent; }"
            "QLCDNumber { color: #ffffff; }"    // digits: otherwise black on the dark background
            "QPushButton {"
            "   background-color: #444444;"
            "   color: #ffffff;"
            "   border: none;"
            "   border-radius: 4px;"
            "   padding: 5px 10px;"
            "}"
            "QPushButton:hover { background-color: #555555; }"
        );

    // Content area: the whole screen, edge to edge
    contentLayout = new QVBoxLayout(this);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    // Follow the desktop's size (see eventFilter)
    parentWidget()->installEventFilter(this);

    hide();     // until open() is called
}

Forms::baseScreen::~baseScreen()
{
    if (parentWidget() != NULL)
        parentWidget()->removeEventFilter(this);
}

void Forms::baseScreen::open()
{
    setGeometry(parentWidget()->rect());
    show();
    raise();
    setFocus();     // take the keyboard away from the desktop's buttons behind
}

bool Forms::baseScreen::eventFilter(QObject *watched, QEvent *event)
{
    // When the desktop changes size, change size with it
    if (watched == parentWidget() && event->type() == QEvent::Resize)
        setGeometry(parentWidget()->rect());

    return false;   // let the desktop handle the event as normal
}

bool Forms::baseScreen::isOwnControl(QWidget *w)
{
    // Walk up from the widget towards this screen. If we pass through a
    // dialog on the way, the widget belongs to that dialog, not to us.
    QWidget *p = w;
    while (p != NULL && p != this) {
        if (p->inherits("Forms::baseDialog"))
            return false;
        p = p->parentWidget();
    }
    return p == this && w != this;
}

bool Forms::baseScreen::focusNextPrevChild(bool next)
{
    // Step through Qt's focus chain (the order Tab normally visits widgets
    // in) until we reach the next of this screen's own controls that can take
    // focus. The desktop behind and any open dialogs are skipped.
    QWidget *start = focusWidget();
    if (start == NULL)
        start = this;

    QWidget *w = start;
    do {
        if (next)
            w = w->nextInFocusChain();
        else
            w = w->previousInFocusChain();

        if (isOwnControl(w)
        &&  w->isVisible()
        &&  w->isEnabled()
        &&  (w->focusPolicy() & Qt::TabFocus)) {
            w->setFocus(next ? Qt::TabFocusReason : Qt::BacktabFocusReason);
            return true;
        }
    } while (w != start);

    return true;    // nothing on the screen can take focus: stay where we are
}
