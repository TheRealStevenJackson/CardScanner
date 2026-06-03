#pragma once

#include <utility>

namespace core {

/// Abstraction for controlling camera zoom.
/// Implementations may be device-specific (e.g. Insta360 Link) or no-op.
class IZoomController {
public:
    virtual ~IZoomController() = default;

    /// Returns true if zoom control is available (e.g. camera supports it).
    virtual bool isAvailable() const = 0;

    /// Returns (min, max) zoom level supported by the device (e.g. 100–400 for 1x–4x).
    virtual std::pair<int, int> zoomRange() const = 0;

    /// Returns the current zoom level within zoomRange().
    virtual int zoomLevel() const = 0;

    /// Sets zoom to the given level (clamped to zoomRange()).
    virtual void setZoomLevel(int level) = 0;

    /// Increases zoom by one step (device-dependent).
    virtual void zoomIn() = 0;

    /// Decreases zoom by one step (device-dependent).
    virtual void zoomOut() = 0;
};

} // namespace core
