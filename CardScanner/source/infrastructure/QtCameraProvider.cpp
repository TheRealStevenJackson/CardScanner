#include "QtCameraProvider.h"
#include <QtMultimedia/QCameraDevice>

namespace infrastructure {

std::vector<core::CameraInfo> QtCameraProvider::getAvailableCameras()
{
    std::vector<core::CameraInfo> result;
    const auto devices = QMediaDevices::videoInputs();
    for (const QCameraDevice& device : devices) {
        core::CameraInfo info;
        info.id = device.id().toStdString();
        info.description = device.description().toStdString();
        result.push_back(std::move(info));
    }
    return result;
}

} // namespace infrastructure
