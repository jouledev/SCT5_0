#include <QSettings>

#include "baseDialog.h"

// Saved dialog positions are kept in ~/.config/SCT/SCT5_0.conf
#define SETTINGS_ORGANISATION   "SCT"
#define SETTINGS_APPLICATION    "SCT5_0"

baseDialog::baseDialog(const QString &title, bool modal, QWidget *host)
    : QWidget(host->window())
{
    overlay = NULL;
    dragging = false;
    openPosition = OpenCentred;

    // A modal dialog sits on a see-through dark layer that covers the whole
    // screen. The layer catches every mouse click outside the dialog, so
    // nothing behind it can be used until the dialog closes.
    if (modal) {
        overlay = new QWidget(host->window());
        overlay->setAttribute(Qt::WA_StyledBackground, true);
        overlay->setStyleSheet("background-color: rgba(0, 0, 0, 120);");
        overlay->hide();
        setParent(overlay);

        // When the dialog is deleted, delete its layer too
        connect(this, &QObject::destroyed, overlay, &QObject::deleteLater);
    }

    // Free the dialog's memory when it is closed
    setAttribute(Qt::WA_DeleteOnClose);

    // Ensures custom widgets honor background color styles on embedded backends
    this->setAttribute(Qt::WA_StyledBackground, true);

    // Set fixed or default dialog styling for the whole card
    this->setStyleSheet(
        "baseDialog {"
        "   background-color: #2b2b2b;"
        "   color: #ffffff;"
        "   border: 1px solid #555555;"
        "   border-radius: 8px;"
        "}"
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
    // The title bar is indented further so it keeps its original spacing.
    const int edgeMargin  = 4;      // left, right and bottom edges
    const int titleMargin = 15;     // top edge, and the title bar's sides

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(edgeMargin, titleMargin, edgeMargin, edgeMargin);
    mainLayout->setSpacing(10);

    // --- Title Bar Layout ---
    QHBoxLayout *titleBarLayout = new QHBoxLayout();
    titleBarLayout->setContentsMargins(titleMargin - edgeMargin, 0, titleMargin - edgeMargin, 0);

    titleLabel = new QLabel(title, this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    closeButton = new QPushButton("×", this);
    closeButton->setFixedSize(30, 30);

    // Connect the built-in close button to close the dialog
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    titleBarLayout->addWidget(titleLabel);
    titleBarLayout->addStretch();
    titleBarLayout->addWidget(closeButton);

    mainLayout->addLayout(titleBarLayout);

    // Add a visual separator line below the title bar
    QFrame *line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setStyleSheet("background-color: #555555; max-height: 1px; border: none;");
    mainLayout->addWidget(line);

    // --- Content Area Layout ---
    contentLayout = new QVBoxLayout();
    contentLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(contentLayout);
}

void baseDialog::open()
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

void baseDialog::mousePressEvent(QMouseEvent *event)
{
    raise();

    // Start dragging if the dialog is grabbed by its title bar
    // (the strip down to the bottom of the close button)
    QPoint pos = event->position().toPoint();
    if (event->button() == Qt::LeftButton
    &&  pos.y() <= closeButton->geometry().bottom()) {
        dragging = true;
        dragOffset = pos;
    }

    event->accept();    // stop the click passing through to the screen behind
}

void baseDialog::mouseMoveEvent(QMouseEvent *event)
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

void baseDialog::mouseReleaseEvent(QMouseEvent *event)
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

void baseDialog::setOpenPosition(OpenPosition position)
{
    openPosition = position;
}

QPoint baseDialog::keepOnScreen(QPoint pos)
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

bool baseDialog::focusNextPrevChild(bool next)
{
    // Non-modal dialogs use Qt's normal Tab behaviour
    if (overlay == NULL)
        return QWidget::focusNextPrevChild(next);

    // Modal: step through Qt's focus chain (the order Tab normally visits
    // widgets in) until we reach the next widget that belongs to this
    // dialog and can take focus. Widgets behind the dialog are skipped.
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
