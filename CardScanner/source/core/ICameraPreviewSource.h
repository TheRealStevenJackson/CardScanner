#pragma once

#include <string>

namespace core {

/// Abstraction for starting/stopping a camera preview stream.
/// The video output target is passed as an opaque pointer (e.g. QVideoWidget*
/// in Qt implementations) so core stays free of UI/platform types.
class ICameraPreviewSource {
public:
    virtual ~ICameraPreviewSource() = default;

    /// Starts the preview for the given camera, rendering to \a videoOutput.
    /// \a videoOutput is platform-specific (e.g. QVideoWidget* in Qt).
    virtual void startPreview(const std::string& cameraId, void* videoOutput) = 0;

    /// Stops the current preview if any.
    virtual void stopPreview() = 0;
};

} // namespace core
