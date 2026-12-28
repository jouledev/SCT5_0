#include <QFile>

#include "utils.h"

// True when running on a Raspberry Pi.
//
// Every Pi (all models, 32- or 64-bit OS) reports its model name in the device
// tree, e.g. "Raspberry Pi 3 Model B Rev 1.2". That is more dependable than
// /proc/cpuinfo, whose contents vary between kernels and CPU architectures,
// so cpuinfo is only used as a fallback.
bool Core::isRaspberryPi() {
    const char *sources[] = {
        "/proc/device-tree/model",
        "/sys/firmware/devicetree/base/model",
        "/proc/cpuinfo",
    };

    for (const char *path : sources) {
        QFile file(path);
        if (file.open(QIODevice::ReadOnly)) {
            const QByteArray content = file.readAll();
            if (content.contains("Raspberry Pi"))
                return true;
        }
    }
    return false;
}
