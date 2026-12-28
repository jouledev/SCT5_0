#pragma once
#include <QWidget>

// Forward declare the UI class generated from runningLaneStats.ui
namespace Ui
{
    class runningLaneStats;
}

namespace runningLaneStats
{
    // Panel of live statistics for one running lane.
    // Its layout lives in runningLaneStats.ui: open that in Qt Designer to change it.
    class runningLaneStats : public QWidget {
        Q_OBJECT
    public:
        explicit runningLaneStats(QWidget *parent = nullptr);
        ~runningLaneStats();

    private:
        Ui::runningLaneStats *ui;
    };
}
