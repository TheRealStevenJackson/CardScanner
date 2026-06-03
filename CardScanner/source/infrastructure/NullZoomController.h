#pragma once

#include "IZoomController.h"

namespace infrastructure {

/// No-op zoom controller when no zoom-capable camera is present or connected.
class NullZoomController : public core::IZoomController {
public:
    bool isAvailable() const override { return false; }
    std::pair<int, int> zoomRange() const override { return { 100, 100 }; }
    int zoomLevel() const override { return 100; }
    void setZoomLevel(int /* level */) override {}
    void zoomIn() override {}
    void zoomOut() override {}
};

} // namespace infrastructure
