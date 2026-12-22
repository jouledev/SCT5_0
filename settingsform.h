#pragma once
#include "Forms/baseDialog.h"

// Forward declare the UI namespace generated from settingsform.ui
namespace Ui {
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
