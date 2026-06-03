#pragma once

#include "ICameraPreviewSource.h"
#include <QtMultimedia/QMediaCaptureSession>
#include <QtMultimedia/QCamera>
#include <QtMultimedia/QMediaDevices>
#include <QtMultimedia/QCameraDevice>
#include <memory>

namespace infrastructure {

/// Implements core::ICameraPreviewSource using QMediaCaptureSession and QCamera.
/// Renders the selected camera to the passed QVideoWidget* (videoOutput).
class QtCameraPreviewSource : public core::ICameraPreviewSource {
public:
    QtCameraPreviewSource();
    ~QtCameraPreviewSource() override;

    void startPreview(const std::string& cameraId, void* videoOutput) override;
    void stopPreview() override;

private:
    std::unique_ptr<QMediaCaptureSession> m_captureSession;
    std::unique_ptr<QCamera> m_camera;
};

} // namespace infrastructure
