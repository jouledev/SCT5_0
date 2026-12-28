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
}
