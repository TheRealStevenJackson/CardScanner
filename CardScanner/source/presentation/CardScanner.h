#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_CardScanner.h"
#include "CameraService.h"

class CameraWidget;

class CardScanner : public QMainWindow
{
    Q_OBJECT

public:
    explicit CardScanner(application::CameraService& cameraService, QWidget *parent = nullptr);
    ~CardScanner();

public Q_SLOTS:
    /// Refreshes gimbal/zoom panel state (e.g. when Insta360 Link Controller acquires control).
    void refreshControllerState();

private:
    Ui::CardScannerClass ui;
    application::CameraService& m_cameraService;
    CameraWidget* m_cameraWidget = nullptr;
};
