/****************************************************************************
 * verticalLabel
 * A label drawn sideways, reading from bottom to top.
 ****************************************************************************/

#pragma once

#include <QLabel>

namespace Forms
{
    // Used like a QLabel, for a single line of plain text. In Designer, add a
    // QLabel and promote it to Forms::verticalLabel (header Forms/verticalLabel.h).
    // Designer itself still draws it the normal way round.
    //
    // Alignment turns with the text, so AlignLeft puts it at the bottom.
    class verticalLabel : public QLabel {
        Q_OBJECT
    public:
        explicit verticalLabel(QWidget *parent = nullptr);

    protected:
        void paintEvent(QPaintEvent *event);
    };
}
