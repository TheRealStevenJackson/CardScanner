#include "CameraService.h"

namespace application {

CameraService::CameraService(core::ICameraProvider& provider,
                             core::ICameraPreviewSource& previewSource,
                             core::IGimbalController& gimbalController,
                             core::IZoomController& zoomController)
    : m_provider(&provider)
    , m_previewSource(&previewSource)
    , m_gimbalController(&gimbalController)
    , m_zoomController(&zoomController)
{}

std::vector<core::CameraInfo> CameraService::getAvailableCameras() const
{
    return m_provider->getAvailableCameras();
}

void CameraService::startPreview(const std::string& cameraId, void* videoOutput)
{
    m_previewSource->startPreview(cameraId, videoOutput);
}

void CameraService::stopPreview()
{
    m_previewSource->stopPreview();
}

bool CameraService::isGimbalAvailable() const
{
    return m_gimbalController->isAvailable();
}

void CameraService::panTiltRelative(int deltaPan, int deltaTilt)
{
    m_gimbalController->panTiltRelative(deltaPan, deltaTilt);
}

void CameraService::stopGimbal()
{
    m_gimbalController->stop();
}

bool CameraService::isZoomAvailable() const
{
    return m_zoomController->isAvailable();
}

std::pair<int, int> CameraService::zoomRange() const
{
    return m_zoomController->zoomRange();
}

int CameraService::zoomLevel() const
{
    return m_zoomController->zoomLevel();
}

void CameraService::setZoomLevel(int level)
{
    m_zoomController->setZoomLevel(level);
}

void CameraService::zoomIn()
{
    m_zoomController->zoomIn();
}

void CameraService::zoomOut()
{
    m_zoomController->zoomOut();
}

} // namespace application
