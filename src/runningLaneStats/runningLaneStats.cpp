#include "runningLaneStats.h"
#include "ui_runningLaneStats.h"   // Generated automatically by CMake from runningLaneStats.ui

namespace runningLaneStats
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

    // Place a block and its caption, with the block's bottom left corner at
    // (left, bottom). Returns the block's right-hand edge.
    static int placeBlock(QLCDNumber *lcd, QLabel *caption, int left, int bottom, int blockHeight)
    {
        const int captionInset = 6;     // from the block's left edge

        // The caption sits across the block's top border, half in and half out.
        // Keep the digits clear of the half that's inside.
        int space = caption->height() / 2 + 1;
        if (space < blockHeight / 12)
            space = blockHeight / 12;
        const int digitHeight = blockHeight - 2 * space;

        // As wide as the digits need, but never narrower than the caption
        int blockWidth = digitHeight * digitsWidth(lcd) / 10 + 1;
        if (blockWidth < caption->width() + 2 * captionInset)
            blockWidth = caption->width() + 2 * captionInset;

        const int top = bottom - blockHeight;
        lcd->setGeometry(left, top, blockWidth, blockHeight);
        caption->move(left + captionInset, top - caption->height() / 2);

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

        // 2. The tallest the blocks can be and still fit across the panel
        const int left = margin + barWidth + gap;
        const int digitsAcross = digitsWidth(ui->lapsLcd) + digitsWidth(ui->lastLapLcd)
                               + digitsWidth(ui->bestLapLcd) * bestPercent / 100;
        const int fitsAcross = (width() - left - margin - 2 * gap) * 12 / digitsAcross;

        // 3. Captions: sized in pixels to suit the blocks. (This replaces the font
        //    size set in Designer.) Their top halves need room above the blocks,
        //    which limits how tall the blocks can be.
        QFont captionFont = ui->lapsCaption->font();
        captionFont.setPixelSize(qBound(12, qMin(height(), fitsAcross) / 8, 28));
        for (QLabel *caption : { ui->lapsCaption, ui->lastLapCaption, ui->bestLapCaption }) {
            caption->setFont(captionFont);
            caption->adjustSize();
        }

        const int fitsDown = height() - ui->lapsCaption->height() / 2 - 1;
        const int blockHeight = qMin(fitsDown, fitsAcross);

        // 4. Place the blocks from the left, with their bottom edges in line, and
        //    centred down the panel. Any space to the right is left blank.
        const int bottom = height() - (fitsDown - blockHeight) / 2;

        int x = placeBlock(ui->lapsLcd, ui->lapsCaption, left, bottom, blockHeight);
        x = placeBlock(ui->lastLapLcd, ui->lastLapCaption, x + gap, bottom, blockHeight);
        placeBlock(ui->bestLapLcd, ui->bestLapCaption, x + gap, bottom, blockHeight * bestPercent / 100);
    }
}
