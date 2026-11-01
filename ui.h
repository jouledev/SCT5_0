#pragma ONCE

#include <memory>
#include <QWidget>

class ui
{
    public:
        // Declaration and definition of a static method
        static std::unique_ptr<QWidget> createMainDestop();
};