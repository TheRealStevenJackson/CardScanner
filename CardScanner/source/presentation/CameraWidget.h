#pragma once

#include <QtWidgets/QWidget>
#include "CameraService.h"
#include <QComboBox>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QSlider>
#include <QTimer>
#include <QtMultimediaWidgets/QVideoWidget>

/// Presentation-layer widget that encapsulates camera selection, preview,
/// gimbal (pan/tilt), and zoom controls.
class CameraWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CameraWidget(application::CameraService& cameraService, QWidget *parent = nullptr);
    ~CameraWidget();

public Q_SLOTS:
    /// Call when gimbal/zoom availability may have changed (e.g. after Link Controller connects).
    void refreshControllerState();

private Q_SLOTS:
    void onCameraSelectionChanged(int index);
    void onGimbalPanTilt();
    void onGimbalButtonReleased();
    void onZoomInClicked();
    void onZoomOutClicked();
    void onZoomSliderChanged(int value);

private:
    void setupUi();
    void setupGimbalPanel();
    void setupZoomPanel();
    void updateGimbalZoomVisibility();
    void populateCameraList();
    void showPreview(bool show);

    application::CameraService& m_cameraService;
    QComboBox* m_cameraComboBox = nullptr;
    QLabel* m_placeholder = nullptr;
    QVideoWidget* m_videoWidget = nullptr;
    QFrame* m_cameraPanel = nullptr;

    // Gimbal (pan/tilt) controls
    QWidget* m_gimbalPanel = nullptr;
    QPushButton* m_gimbalUp = nullptr;
    QPushButton* m_gimbalDown = nullptr;
    QPushButton* m_gimbalLeft = nullptr;
    QPushButton* m_gimbalRight = nullptr;
    QPushButton* m_gimbalStop = nullptr;
    QTimer* m_gimbalTimer = nullptr;
    int m_panStep = 0;
    int m_tiltStep = 0;

    // Zoom controls
    QWidget* m_zoomPanel = nullptr;
    QPushButton* m_zoomInButton = nullptr;
    QPushButton* m_zoomOutButton = nullptr;
    QSlider* m_zoomSlider = nullptr;
    QLabel* m_zoomLabel = nullptr;
};
