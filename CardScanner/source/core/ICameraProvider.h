#pragma once

#include <string>
#include <vector>

namespace core {

/// Lightweight descriptor for a camera available on the system.
struct CameraInfo {
    std::string id;
    std::string description;
};

/// Abstraction for enumerating camera streams available from the platform.
/// Implementations live in the infrastructure layer (e.g. OS / Qt Multimedia).
class ICameraProvider {
public:
    virtual ~ICameraProvider() = default;

    /// Returns the list of camera input streams currently available.
    virtual std::vector<CameraInfo> getAvailableCameras() = 0;
};

} // namespace core
