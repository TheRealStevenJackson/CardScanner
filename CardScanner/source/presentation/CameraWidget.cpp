#include "CameraWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>

namespace {

const int gimbalStep = 10;       // magnitude sent to panTiltRelative per tick
const int gimbalTimerMs = 100;  // repeat interval while button held

} // namespace

CameraWidget::CameraWidget(application::CameraService& cameraService, QWidget *parent)
    : QWidget(parent)
    , m_cameraService(cameraService)
{
    m_gimbalTimer = new QTimer(this);
    m_gimbalTimer->setSingleShot(false);
    m_gimbalTimer->setInterval(gimbalTimerMs);
    connect(m_gimbalTimer, &QTimer::timeout, this, &CameraWidget::onGimbalPanTilt);

    setupUi();
    populateCameraList();
    updateGimbalZoomVisibility();
    connect(m_cameraComboBox, &QComboBox::currentIndexChanged,
            this, &CameraWidget::onCameraSelectionChanged);
}

CameraWidget::~CameraWidget()
{
    m_cameraService.stopPreview();
}

void CameraWidget::setupUi()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    auto* selectLayout = new QHBoxLayout();
    selectLayout->addWidget(new QLabel(tr("Camera:"), this));
    m_cameraComboBox = new QComboBox(this);
    m_cameraComboBox->setMinimumWidth(200);
    m_cameraComboBox->setPlaceholderText(tr("Select camera..."));
    selectLayout->addWidget(m_cameraComboBox);
    mainLayout->addLayout(selectLayout);

    m_cameraPanel = new QFrame(this);
    m_cameraPanel->setFrameShape(QFrame::StyledPanel);
    m_cameraPanel->setFrameShadow(QFrame::Sunken);
    m_cameraPanel->setMinimumSize(320, 240);
    auto* panelLayout = new QVBoxLayout(m_cameraPanel);
    m_videoWidget = new QVideoWidget(this);
    m_placeholder = new QLabel(tr("Camera / input stream"), this);
    m_placeholder->setAlignment(Qt::AlignCenter);
    panelLayout->insertWidget(0, m_videoWidget);
    panelLayout->addWidget(m_placeholder);
    m_videoWidget->setVisible(false);
    mainLayout->addWidget(m_cameraPanel);

    setupGimbalPanel();
    setupZoomPanel();

    auto* controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(m_gimbalPanel);
    controlsLayout->addWidget(m_zoomPanel, 1);
    mainLayout->addLayout(controlsLayout);
}

void CameraWidget::onCameraSelectionChanged(int index)
{
    const QVariant idVar = m_cameraComboBox->itemData(index);
    if (!idVar.isValid() || idVar.toString().isEmpty()) {
        m_cameraService.stopPreview();
        showPreview(false);
        return;
    }
    const std::string cameraId = idVar.toString().toStdString();
    m_cameraService.startPreview(cameraId, m_videoWidget);
    showPreview(true);
    updateGimbalZoomVisibility();
}

void CameraWidget::onGimbalPanTilt()
{
    m_cameraService.panTiltRelative(m_panStep, m_tiltStep);
}

void CameraWidget::onGimbalButtonReleased()
{
    m_gimbalTimer->stop();
    m_cameraService.stopGimbal();
}

void CameraWidget::onZoomInClicked()
{
    m_cameraService.zoomIn();
    m_zoomSlider->setValue(m_cameraService.zoomLevel());
    m_zoomLabel->setText(tr("Zoom: %1%").arg(m_cameraService.zoomLevel()));
}

void CameraWidget::onZoomOutClicked()
{
    m_cameraService.zoomOut();
    m_zoomSlider->setValue(m_cameraService.zoomLevel());
    m_zoomLabel->setText(tr("Zoom: %1%").arg(m_cameraService.zoomLevel()));
}

void CameraWidget::onZoomSliderChanged(int value)
{
    m_cameraService.setZoomLevel(value);
    m_zoomLabel->setText(tr("Zoom: %1%").arg(value));
}

void CameraWidget::setupGimbalPanel()
{
    auto* group = new QGroupBox(tr("Pan / Tilt"), this);
    auto* layout = new QGridLayout(group);

    m_gimbalUp = new QPushButton(tr("▲"), this);
    m_gimbalDown = new QPushButton(tr("▼"), this);
    m_gimbalLeft = new QPushButton(tr("◀"), this);
    m_gimbalRight = new QPushButton(tr("▶"), this);
    m_gimbalStop = new QPushButton(tr("Stop"), this);

    m_gimbalUp->setMinimumSize(44, 32);
    m_gimbalDown->setMinimumSize(44, 32);
    m_gimbalLeft->setMinimumSize(44, 32);
    m_gimbalRight->setMinimumSize(44, 32);

    layout->addWidget(m_gimbalUp, 0, 1);
    layout->addWidget(m_gimbalLeft, 1, 0);
    layout->addWidget(m_gimbalStop, 1, 1);
    layout->addWidget(m_gimbalRight, 1, 2);
    layout->addWidget(m_gimbalDown, 2, 1);

    connect(m_gimbalUp, &QPushButton::pressed, this, [this]() {
        m_panStep = 0; m_tiltStep = gimbalStep; m_gimbalTimer->start();
    });
    connect(m_gimbalUp, &QPushButton::released, this, &CameraWidget::onGimbalButtonReleased);
    connect(m_gimbalDown, &QPushButton::pressed, this, [this]() {
        m_panStep = 0; m_tiltStep = -gimbalStep; m_gimbalTimer->start();
    });
    connect(m_gimbalDown, &QPushButton::released, this, &CameraWidget::onGimbalButtonReleased);
    connect(m_gimbalLeft, &QPushButton::pressed, this, [this]() {
        m_panStep = -gimbalStep; m_tiltStep = 0; m_gimbalTimer->start();
    });
    connect(m_gimbalLeft, &QPushButton::released, this, &CameraWidget::onGimbalButtonReleased);
    connect(m_gimbalRight, &QPushButton::pressed, this, [this]() {
        m_panStep = gimbalStep; m_tiltStep = 0; m_gimbalTimer->start();
    });
    connect(m_gimbalRight, &QPushButton::released, this, &CameraWidget::onGimbalButtonReleased);
    connect(m_gimbalStop, &QPushButton::clicked, this, [this]() {
        m_gimbalTimer->stop();
        m_cameraService.stopGimbal();
    });

    m_gimbalPanel = group;
}

void CameraWidget::setupZoomPanel()
{
    auto* group = new QGroupBox(tr("Zoom"), this);
    auto* layout = new QVBoxLayout(group);

    m_zoomInButton = new QPushButton(tr("Zoom In +"), this);
    m_zoomOutButton = new QPushButton(tr("Zoom Out −"), this);
    m_zoomSlider = new QSlider(Qt::Horizontal, this);
    m_zoomLabel = new QLabel(tr("Zoom: 100%"), this);

    const auto range = m_cameraService.zoomRange();
    m_zoomSlider->setRange(range.first, range.second);
    m_zoomSlider->setValue(m_cameraService.zoomLevel());

    layout->addWidget(m_zoomLabel);
    layout->addWidget(m_zoomSlider);
    auto* buttonRow = new QHBoxLayout();
    buttonRow->addWidget(m_zoomOutButton);
    buttonRow->addWidget(m_zoomInButton);
    layout->addLayout(buttonRow);

    connect(m_zoomInButton, &QPushButton::clicked, this, &CameraWidget::onZoomInClicked);
    connect(m_zoomOutButton, &QPushButton::clicked, this, &CameraWidget::onZoomOutClicked);
    connect(m_zoomSlider, &QSlider::valueChanged, this, &CameraWidget::onZoomSliderChanged);

    m_zoomPanel = group;
}

void CameraWidget::updateGimbalZoomVisibility()
{
    const bool gimbalAvailable = m_cameraService.isGimbalAvailable();
    const bool zoomAvailable = m_cameraService.isZoomAvailable();
    m_gimbalPanel->setVisible(true);
    m_zoomPanel->setVisible(true);
    // Keep controls enabled so they respond visually (hover, press). When no device
    // is connected, the backend is a no-op but the UI still feels active.
    m_gimbalPanel->setEnabled(true);
    m_zoomPanel->setEnabled(true);
    if (!gimbalAvailable)
        m_gimbalPanel->setToolTip(tr("Pan / Tilt controls are ready. Connect a gimbal-capable camera (e.g. Insta360 Link) to move the camera."));
    else
        m_gimbalPanel->setToolTip(QString());
    if (!zoomAvailable)
        m_zoomPanel->setToolTip(tr("Zoom controls are ready. Connect a zoom-capable camera to change zoom."));
    else
        m_zoomPanel->setToolTip(QString());
}

void CameraWidget::showPreview(bool show)
{
    m_videoWidget->setVisible(show);
    m_placeholder->setVisible(!show);
}

void CameraWidget::refreshControllerState()
{
    updateGimbalZoomVisibility();
    const auto range = m_cameraService.zoomRange();
    m_zoomSlider->setRange(range.first, range.second);
    m_zoomSlider->setValue(m_cameraService.zoomLevel());
    m_zoomLabel->setText(tr("Zoom: %1%").arg(m_cameraService.zoomLevel()));
}

void CameraWidget::populateCameraList()
{
    m_cameraComboBox->clear();
    m_cameraComboBox->addItem(tr("Select camera..."), QString());
    const auto cameras = m_cameraService.getAvailableCameras();
    for (const auto& camera : cameras) {
        const QString description = QString::fromStdString(camera.description);
        const QString id = QString::fromStdString(camera.id);
        m_cameraComboBox->addItem(description.isEmpty() ? id : description, id);
    }
}
