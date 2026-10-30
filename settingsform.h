#pragma once
#include "basedialog.h"

// Forward declare the UI namespace generated from settingsform.ui
namespace Ui {
class settingsform;
}

class settingsform : public basedialog {
    Q_OBJECT
public:
    explicit settingsform(QWidget *parent = nullptr);
    ~settingsform();

    private:
    Ui::settingsform *ui;
};