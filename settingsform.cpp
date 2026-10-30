#include "settingsform.h"
#include "ui_settingsform.h" // Generated automatically by CMake from settingsform.ui

settingsform::settingsform(QWidget *parent) 
    : basedialog("Application Settings", parent), 
      ui(new Ui::settingsform) 
{
    // 1. Create a container widget for your Designer layout
    QWidget *contentWidget = new QWidget(this);
    
    // 2. Setup the UI onto that container widget
    ui->setupUi(contentWidget);
    
    // 3. Drop it into the basedialog's content area (below the title bar)
    contentLayout->addWidget(contentWidget);
}

settingsform::~settingsform() {
    delete ui;
}
