#include "CardScanner.h"
#include "CameraWidget.h"
#include <QSplitter>

CardScanner::CardScanner(application::CameraService& cameraService, QWidget *parent)
    : QMainWindow(parent)
    , m_cameraService(cameraService)
{
    ui.setupUi(this);
    m_cameraWidget = new CameraWidget(m_cameraService, this);
    QSplitter* splitter = ui.mainSplitter;
    QWidget* oldCamera = splitter->widget(0);
    splitter->insertWidget(0, m_cameraWidget);
    oldCamera->setParent(nullptr);
    oldCamera->deleteLater();
}

CardScanner::~CardScanner()
{
}

void CardScanner::refreshControllerState()
{
    if (m_cameraWidget)
        m_cameraWidget->refreshControllerState();
}
