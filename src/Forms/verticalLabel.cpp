#include <QPainter>

#include "verticalLabel.h"

Forms::verticalLabel::verticalLabel(QWidget *parent)
    : QLabel(parent)
{
}

void Forms::verticalLabel::paintEvent(QPaintEvent *event)
{
    (void)event;    // not needed: the whole label is drawn each time

    // Turn the page a quarter turn anticlockwise about the bottom left corner.
    // From there, the label's height is the width available to the text.
    QPainter painter(this);
    painter.translate(0, height());
    painter.rotate(-90);

    painter.setPen(palette().color(foregroundRole()));
    painter.drawText(QRect(0, 0, height(), width()), (int)alignment(), text());
}
