#include <QFile>
#include <QTextStream>

#include "utils.h"

bool isRaspberryPi() {
    QFile file("/proc/cpuinfo");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&file);
        QString content = in.readAll();
        if (content.contains("Raspberry Pi", Qt::CaseInsensitive))
            return true;
    }
    return false;
}
