#include <QSettings>
#include <QApplication>
#include <QStyle>

#include "baseDialog.h"

// Saved dialog positions are kept in ~/.config/SCT/SCT5_0.conf
#define SETTINGS_ORGANISATION   "SCT"
#define SETTINGS_APPLICATION    "SCT5_0"

// Where a dialog lives: on the full-screen form (baseScreen) it was opened
// from, if any - directly or from another dialog on that screen - so it shows
// on top of that screen and closes with it. Otherwise on the main desktop.
static QWidget *dialogArea(QWidget *host)
{
    QWidget *w = host;
    while (w != NULL) {
        if (w->inherits("Forms::baseScreen"))
            return w;
        w = w->parentWidget();
    }
    return host->window();
}

Forms::baseDialog::baseDialog(const QString &title, bool modal, QWidget *host)
    : QWidget(dialogArea(host))
{
    overlay = NULL;
    dragging = false;
    openPosition = OpenCentred;

    // A modal dialog sits on a see-through dark layer that covers the whole
    // screen. The layer catches every mouse click outside the dialog, so
    // nothing behind it can be used until the dialog closes.
    if (modal) {
        overlay = new QWidget(dialogArea(host));
        overlay->setAttribute(Qt::WA_StyledBackground, true);
        overlay->setStyleSheet("background-color: rgba(0, 0, 0, 120);");
        overlay->hide();
        setParent(overlay);

        // When the dialog is deleted, delete its layer too
        connect(this, &QObject::destroyed, overlay, &QObject::deleteLater);
    }

    // Free the dialog's memory when it is closed
    setAttribute(Qt::WA_DeleteOnClose);

    // Watch all mouse clicks (see eventFilter) and focus changes (see
    // onFocusChanged), to bring the dialog forward and show when it's active
    qApp->installEventFilter(this);
    connect(qApp, &QApplication::focusChanged, this, &baseDialog::onFocusChanged);

    // Ensures custom widgets honor background color styles on embedded backends
    this->setAttribute(Qt::WA_StyledBackground, true);

    // Set fixed or default dialog styling for the whole card
    this->setStyleSheet(
        "Forms--baseDialog {"
        "   background-color: #2b2b2b;"
        "   color: #ffffff;"
        "   border: 1px solid #555555;"
        "   border-radius: 8px;"
        "}"
        "Forms--baseDialog[active=\"true\"] { border: 1px solid #8a8a8a; }"   // brighter outline when active
        "QLabel { color: #ffffff; border: none; background: transparent; }"
        "QPushButton {"
        "   background-color: #444444;"
        "   color: #ffffff;"
        "   border: none;"
        "   border-radius: 4px;"
        "   padding: 5px 10px;"
        "}"
        "QPushButton:hover { background-color: #555555; }"
    );

    // Main layout for the entire dialog card
    // Space between the dialog's outline and its contents.
    // The title text is indented further from the left than the content is.
    const int edgeMargin  = 4;      // left, right and bottom edges
    const int titleMargin = 15;     // left of the title text
    const int closeGap    = 5;      // around the close button: above, below and to its right

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(edgeMargin, closeGap, edgeMargin, edgeMargin);
    mainLayout->setSpacing(closeGap);

    // --- Title Bar Layout ---
    QHBoxLayout *titleBarLayout = new QHBoxLayout();
    titleBarLayout->setContentsMargins(titleMargin - edgeMargin, 0, closeGap - edgeMargin, 0);

    titleLabel = new QLabel(title, this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    closeButton = new QPushButton("×", this);
    closeButton->setFixedSize(30, 30);

    // Larger x: nearly twice the normal button text size. The button's usual
    // padding is removed so the bigger x has room in the 30x30 square.
    QFont closeFont = closeButton->font();
    closeFont.setPointSizeF(closeFont.pointSizeF() * 1.8);
    closeButton->setFont(closeFont);
    closeButton->setStyleSheet("padding: 0px;");

    // Connect the built-in close button to close the dialog
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    titleBarLayout->addWidget(titleLabel);
    titleBarLayout->addStretch();
    titleBarLayout->addWidget(closeButton);

    mainLayout->addLayout(titleBarLayout);

    // --- Content Area Layout ---
    // Starts directly below the title bar (the layout's spacing provides the gap)
    contentLayout = new QVBoxLayout();
    contentLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(contentLayout);

    setActiveLook(false);   // becomes active when it gets the keyboard (in open())
}

Forms::baseDialog::~baseDialog()
{
    // Stop watching the app before this dialog's parts are deleted
    qApp->removeEventFilter(this);
    disconnect(qApp, &QApplication::focusChanged, this, &baseDialog::onFocusChanged);
}

void Forms::baseDialog::open()
{
    // A modal dialog's layer covers the whole screen, on top of everything
    // already showing (including any other open dialogs)
    if (overlay != NULL) {
        overlay->setGeometry(overlay->parentWidget()->rect());
        overlay->show();
        overlay->raise();
    }

    // Centre the dialog on the screen...
    QWidget *area = parentWidget();
    QPoint pos((area->width() - width()) / 2,
               (area->height() - height()) / 2);

    // ...unless this form opens where it was last left, and it has been moved before.
    // The key is the form's class name, e.g. "settingsform/position".
    if (openPosition == OpenLastPosition) {
        QSettings settings(SETTINGS_ORGANISATION, SETTINGS_APPLICATION);
        QString key = QString(metaObject()->className()) + "/position";
        if (settings.contains(key))
            pos = keepOnScreen(settings.value(key).toPoint());
    }

    move(pos);
    show();
    raise();
    setFocus();
}

void Forms::baseDialog::mousePressEvent(QMouseEvent *event)
{
    // Start dragging if the dialog is grabbed by its title bar
    // (everything above the content area)
    QPoint pos = event->position().toPoint();
    if (event->button() == Qt::LeftButton
    &&  pos.y() < contentLayout->geometry().top()) {
        dragging = true;
        dragOffset = pos;
    }

    event->accept();    // stop the click passing through to the screen behind
}

void Forms::baseDialog::mouseMoveEvent(QMouseEvent *event)
{
    if (!dragging) {
        QWidget::mouseMoveEvent(event);
        return;
    }

    // New top-left corner, in the screen's coordinates
    QPoint newPos = mapToParent(event->position().toPoint()) - dragOffset;

    move(keepOnScreen(newPos));
    event->accept();
}

void Forms::baseDialog::mouseReleaseEvent(QMouseEvent *event)
{
    // When a drag finishes, save the new position for next time (only for
    // forms that open at their last position). Saving here rather than on
    // close means the position survives the app exiting or the power failing
    // while the dialog is still open.
    if (dragging && openPosition == OpenLastPosition) {
        QSettings settings(SETTINGS_ORGANISATION, SETTINGS_APPLICATION);
        settings.setValue(QString(metaObject()->className()) + "/position", pos());
    }

    dragging = false;
    event->accept();
}

void Forms::baseDialog::setOpenPosition(OpenPosition position)
{
    openPosition = position;
}

QPoint Forms::baseDialog::keepOnScreen(QPoint pos)
{
    QWidget *area = parentWidget();
    int maxX = area->width() - width();
    int maxY = area->height() - height();

    if (pos.x() > maxX) pos.setX(maxX);
    if (pos.y() > maxY) pos.setY(maxY);
    if (pos.x() < 0)    pos.setX(0);
    if (pos.y() < 0)    pos.setY(0);

    return pos;
}

bool Forms::baseDialog::focusNextPrevChild(bool next)
{
    // Step through Qt's focus chain (the order Tab normally visits widgets
    // in) until we reach the next widget that belongs to this dialog and can
    // take focus. Widgets in other dialogs and on the screen behind are skipped,
    // so Tab and Shift+Tab cycle round this dialog's own controls.
    QWidget *start = focusWidget();
    if (start == NULL)
        start = this;

    QWidget *w = start;
    do {
        if (next)
            w = w->nextInFocusChain();
        else
            w = w->previousInFocusChain();

        if (isAncestorOf(w)
        &&  w->isVisible()
        &&  w->isEnabled()
        &&  (w->focusPolicy() & Qt::TabFocus)) {
            w->setFocus(next ? Qt::TabFocusReason : Qt::BacktabFocusReason);
            return true;
        }
    } while (w != start);

    return true;    // nothing in the dialog can take focus: stay where we are
}

bool Forms::baseDialog::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress && watched->isWidgetType()) {
        QWidget *clicked = (QWidget *)watched;

        // Was the click on this dialog, or on anything inside it?
        if (clicked == this || isAncestorOf(clicked)) {
            raise();

            // Make sure the keyboard is in this dialog. (Clicking a button or
            // text box moves focus to it anyway; this covers clicks on labels
            // and empty space, which don't take focus themselves.)
            QWidget *focused = QApplication::focusWidget();
            if (focused != this && !isAncestorOf(focused))
                setFocus();
        }
    }

    return false;   // never swallow the click: let it carry on as normal
}

void Forms::baseDialog::onFocusChanged(QWidget *oldWidget, QWidget *newWidget)
{
    (void)oldWidget;    // not needed

    // This dialog is active if the keyboard is now in it
    bool active = (newWidget != NULL)
               && (newWidget == this || isAncestorOf(newWidget));

    setActiveLook(active);
    if (active)
        raise();        // e.g. the keyboard arrived by some route other than a click
}

void Forms::baseDialog::setActiveLook(bool active)
{
    // Title text: white when active, grey when not
    if (active)
        titleLabel->setStyleSheet("color: #ffffff;");
    else
        titleLabel->setStyleSheet("color: #8a8a8a;");

    // Outline: the stylesheet gives a brighter border when "active" is true.
    // Qt only re-reads the stylesheet for a changed property when asked to,
    // hence the unpolish/polish.
    setProperty("active", active);
    style()->unpolish(this);
    style()->polish(this);
    update();
}
