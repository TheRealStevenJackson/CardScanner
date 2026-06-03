#pragma once

#include "ICameraProvider.h"
#include "ICameraPreviewSource.h"
#include "IGimbalController.h"
#include "IZoomController.h"
#include <memory>
#include <vector>

namespace application {

/// Application-level camera service. Depends on core::ICameraProvider,
/// core::ICameraPreviewSource, and optional core::IGimbalController and
/// core::IZoomController (injected). Exposes camera enumeration, preview,
/// gimbal, and zoom control for the presentation layer.
class CameraService {
public:
    CameraService(core::ICameraProvider& provider,
                  core::ICameraPreviewSource& previewSource,
                  core::IGimbalController& gimbalController,
                  core::IZoomController& zoomController);

    /// Returns the list of available camera streams from the provider.
    std::vector<core::CameraInfo> getAvailableCameras() const;

    /// Starts the preview for the given camera id, rendering to \a videoOutput.
    void startPreview(const std::string& cameraId, void* videoOutput);

    /// Stops the current camera preview.
    void stopPreview();

    // --- Gimbal control (delegates to injected IGimbalController)
    bool isGimbalAvailable() const;
    void panTiltRelative(int deltaPan, int deltaTilt);
    void stopGimbal();

    // --- Zoom control (delegates to injected IZoomController)
    bool isZoomAvailable() const;
    std::pair<int, int> zoomRange() const;
    int zoomLevel() const;
    void setZoomLevel(int level);
    void zoomIn();
    void zoomOut();

private:
    core::ICameraProvider* m_provider;
    core::ICameraPreviewSource* m_previewSource;
    core::IGimbalController* m_gimbalController;
    core::IZoomController* m_zoomController;
};

} // namespace application
