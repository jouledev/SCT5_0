#pragma once
#include "baseDialog.h"

// Forward declare the UI namespace generated from settingsform.ui
namespace Ui {
class settingsform;
}

class settingsform : public baseDialog {
    Q_OBJECT
public:
    explicit settingsform(QWidget *host);
    ~settingsform();

private:
    Ui::settingsform *ui;
};
