#include "baseDialog.h"

baseDialog::baseDialog(const QString &title, bool modal, QWidget *host)
    : QWidget(host->window())
{
    overlay = NULL;

    // A modal dialog sits on a see-through dark layer that covers the whole
    // screen. The layer catches every click and touch outside the dialog, so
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
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    // --- Title Bar Layout ---
    QHBoxLayout *titleBarLayout = new QHBoxLayout();
    titleBarLayout->setContentsMargins(0, 0, 0, 0);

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
    contentLayout->setContentsMargins(0, 10, 0, 0);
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

    // Centre the dialog on the screen
    QWidget *area = parentWidget();
    move((area->width() - width()) / 2,
         (area->height() - height()) / 2);

    show();
    raise();
    setFocus();
}

void baseDialog::mousePressEvent(QMouseEvent *event)
{
    raise();
    event->accept();    // stop the tap passing through to the screen behind
}
