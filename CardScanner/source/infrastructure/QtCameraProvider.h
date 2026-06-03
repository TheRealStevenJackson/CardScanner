#pragma once

#include "ICameraProvider.h"
#include <QtMultimedia/QMediaDevices>

namespace infrastructure {

/// Implements core::ICameraProvider by querying the OS for video input
/// devices via Qt Multimedia (QMediaDevices).
class QtCameraProvider : public core::ICameraProvider {
public:
    QtCameraProvider() = default;
    ~QtCameraProvider() override = default;

    std::vector<core::CameraInfo> getAvailableCameras() override;
};

} // namespace infrastructure
