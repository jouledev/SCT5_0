#pragma once
#include "Forms/baseDialog.h"

namespace Ui
{
    class settingsform;
}

class settingsform : public Forms::baseDialog {
    Q_OBJECT
public:
    explicit settingsform(QWidget *host);
    ~settingsform();

private:
    Ui::settingsform *ui;
};
