#include <QFontMetrics>

#include "runningLaneStats.h"
#include "ui_runningLaneStats.h"   // Generated automatically by CMake from runningLaneStats.ui

namespace Forms::runningLaneStats
{
    runningLaneStats::runningLaneStats(QWidget *parent)
        : QWidget(parent), ui(new Ui::runningLaneStats)
    {
        ui->setupUi(this);
    }

    runningLaneStats::~runningLaneStats()
    {
        delete ui;
    }

    void runningLaneStats::setColours(const QString &bar, const QString &digits)
    {
        // The thin outline keeps a dark bar visible on the dark background
        ui->colourBar->setStyleSheet("background-color: " + bar + "; border: 1px solid #808080;");

        ui->lapsLcd->setStyleSheet("color: " + digits + ";");
        ui->lastLapLcd->setStyleSheet("color: " + digits + ";");
        ui->bestLapLcd->setStyleSheet("color: " + digits + ";");
    }

    void runningLaneStats::setLapsCompleted(int laps)
    {
        ui->lapsLcd->display(laps);
    }

    void runningLaneStats::setLastLap(const QString &text)
    {
        ui->lastLapLcd->display(text);
    }

    void runningLaneStats::setBestLap(const QString &text)
    {
        ui->bestLapLcd->display(text);
    }

    // How wide a block's digits are, in tenths of their height. This is how
    // QLCDNumber spaces them: it's what lets a block fit its digits exactly.
    static int digitsWidth(const QLCDNumber *lcd)
    {
        const int gap = lcd->smallDecimalPoint() ? 2 : 1;
        return lcd->digitCount() * (5 + gap) + gap;
    }

    // Place a block with its bottom left corner at (left, bottom), and its
    // caption and digits inside it. Returns the block's right-hand edge.
    static int placeBlock(QFrame *block, QLabel *caption, QLCDNumber *lcd,
                          int left, int bottom, int blockHeight, int captionWidth)
    {
        const int border = 1;
        const int captionInset = 5;     // from the bottom of the block

        // As wide as the caption and the digits need
        const int digitHeight = blockHeight * 10 / 12;
        const int lcdWidth = digitHeight * digitsWidth(lcd) / 10 + 1;
        const int blockWidth = captionWidth + lcdWidth + border;
        block->setGeometry(left, bottom - blockHeight, blockWidth, blockHeight);

        // From here on, positions are within the block
        caption->setGeometry(border, border, captionWidth - border, blockHeight - border - captionInset);
        lcd->setGeometry(captionWidth, 0, lcdWidth, blockHeight);

        return left + blockWidth;
    }

    void runningLaneStats::resizeEvent(QResizeEvent *event)
    {
        QWidget::resizeEvent(event);

        const int margin = 6;           // at the left and right of the panel
        const int gap = 12;             // between blocks
        const int bestPercent = 70;     // best lap block's height, compared with the others

        // 1. Colour bar: about 24 pixels wide on an 800 pixel screen, 57 on a 1920 one
        const int barWidth = qBound(18, width() / 33, 60);
        ui->colourBar->setGeometry(margin, 0, barWidth, height());

        // 2. Captions: sized in pixels to suit the panel, up to 17 on an 800 pixel
        //    screen and 43 on a 1920 one. (This replaces the font size set in Designer.)
        QFont captionFont = ui->lapsCaption->font();
        captionFont.setPixelSize(qBound(12, height() / 8, qMax(12, width() / 44)));
        ui->lapsCaption->setFont(captionFont);
        ui->lastLapCaption->setFont(captionFont);
        ui->bestLapCaption->setFont(captionFont);

        // The captions are sideways, so the height of the text is the width they need
        const int captionWidth = QFontMetrics(captionFont).height() + 2;

        // 3. Block height: the most that fits, both down the panel and across it
        const int left = margin + barWidth + gap;
        const int digitsAcross = digitsWidth(ui->lapsLcd) + digitsWidth(ui->lastLapLcd)
                               + (digitsWidth(ui->bestLapLcd) * bestPercent + 99) / 100;   // rounded up
        const int widthForDigits = width() - left - margin - 2 * gap - 3 * captionWidth
                                 - 6;     // borders and rounding: 2 pixels a block

        const int fitsAcross = widthForDigits * 12 / digitsAcross;
        const int fitsDown = height() - 2;
        const int blockHeight = qMin(fitsDown, fitsAcross);

        // 4. Place the blocks from the left, with their bottom edges in line, and
        //    centred down the panel. Any space to the right is left blank.
        const int bottom = (height() + blockHeight) / 2;

        int x = placeBlock(ui->lapsBlock, ui->lapsCaption, ui->lapsLcd,
                           left, bottom, blockHeight, captionWidth);
        x = placeBlock(ui->lastLapBlock, ui->lastLapCaption, ui->lastLapLcd,
                       x + gap, bottom, blockHeight, captionWidth);
        placeBlock(ui->bestLapBlock, ui->bestLapCaption, ui->bestLapLcd,
                   x + gap, bottom, blockHeight * bestPercent / 100, captionWidth);
    }
}
