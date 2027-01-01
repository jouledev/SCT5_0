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

        ui->lcdNumber->setStyleSheet("color: " + digits + ";");
        ui->lcdNumber_2->setStyleSheet("color: " + digits + ";");
    }

    void runningLaneStats::setLapsCompleted(int laps)
    {
        ui->lcdNumber->display(laps);
    }

    void runningLaneStats::setLastLap(const QString &text)
    {
        ui->lcdNumber_2->display(text);
    }

    void runningLaneStats::resizeEvent(QResizeEvent *event)
    {
        QWidget::resizeEvent(event);

        // In pixels, so the captions take the same share of the panel on any monitor.
        // This replaces the size set in Designer; bold and underline are kept.
        const int captionHeight = qBound(13, height() / 7, 32);

        QFont captionFont = ui->label->font();
        captionFont.setPixelSize(captionHeight);
        ui->label->setFont(captionFont);
        ui->label_2->setFont(captionFont);

        // Colour bar: 16 pixels wide on an 800 pixel screen, 38 on a 1920 one
        ui->colourBar->setFixedWidth(qBound(12, width() / 49, 40));
    }
}
