#pragma once
#include <QWidget>

namespace Ui
{
   class runningLaneStats;
}

class runningLaneStats : public QWidget {
    Q_OBJECT
public:
    explicit runningLaneStats(QWidget *parent = nullptr);
    ~runningLaneStats();

private:
    Ui::runningLaneStats *ui;
};