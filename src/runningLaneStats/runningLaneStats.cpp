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
    }
}
