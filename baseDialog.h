#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

class baseDialog : public QWidget {
    Q_OBJECT
public:
    explicit baseDialog(const QString &title, QWidget *parent = nullptr);
    
    // Protected so derived dialogs can add their specific widgets here
    QVBoxLayout *contentLayout;

protected:
    QLabel *titleLabel;
    QPushButton *closeButton;
};