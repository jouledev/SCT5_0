#include "runningLaneStats.h"
#include "ui_runningLaneStats.h"   // generated from runningLaneStats.ui at build time

runningLaneStats::runningLaneStats(QWidget *parent)
    : QWidget(parent), ui(new Ui::runningLaneStats)
{
    ui->setupUi(this);
}

runningLaneStats::~runningLaneStats()
{
    delete ui;
}