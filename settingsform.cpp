#include "settingsform.h"
#include "ui_settingsform.h" // Generated automatically by CMake from settingsform.ui

settingsform::settingsform(QWidget *parent) 
    : baseDialog("Application Settings", parent), 
      ui(new Ui::settingsform) 
{
    // 1. Create a container widget for your Designer layout
    QWidget *contentWidget = new QWidget(this);

    // Ensure inner UI doesn't override parent background   ??
    contentWidget->setStyleSheet("background: transparent;"); 
    
    // 2. Setup the UI onto that container widget
    ui->setupUi(contentWidget);
    
    // 3. Drop it into the baseDialog's content area (below the title bar)
    contentLayout->addWidget(contentWidget);
}

settingsform::~settingsform() {
    delete ui;
}
