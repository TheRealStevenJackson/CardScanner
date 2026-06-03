#include "QtCameraPreviewSource.h"
#include <QtMultimediaWidgets/QVideoWidget>

namespace infrastructure {

QtCameraPreviewSource::QtCameraPreviewSource()
    : m_captureSession(std::make_unique<QMediaCaptureSession>())
{}

QtCameraPreviewSource::~QtCameraPreviewSource()
{
    stopPreview();
}

void QtCameraPreviewSource::startPreview(const std::string& cameraId, void* videoOutput)
{
    stopPreview();

    const QByteArray idBytes = QByteArray::fromStdString(cameraId);
    const auto devices = QMediaDevices::videoInputs();
    for (const QCameraDevice& device : devices) {
        if (device.id() == idBytes) {
            m_camera = std::make_unique<QCamera>(device);
            m_captureSession->setCamera(m_camera.get());
            auto* widget = static_cast<QVideoWidget*>(videoOutput);
            m_captureSession->setVideoOutput(widget);
            m_camera->start();
            return;
        }
    }
}

void QtCameraPreviewSource::stopPreview()
{
    if (m_camera) {
        m_camera->stop();
        m_captureSession->setCamera(nullptr);
        m_captureSession->setVideoOutput(nullptr);
        m_camera.reset();
    }
}

} // namespace infrastructure
