#pragma once

#include "IZoomController.h"
#include "Insta360LinkSession.h"
#include <QtCore/QPointer>

namespace infrastructure {

/// Zoom controller for Insta360 Link via the Link Controller desktop app WebSocket.
/// Requires Insta360LinkSession to be connected and have acquired control.
class Insta360LinkZoomController : public core::IZoomController {
public:
    explicit Insta360LinkZoomController(Insta360LinkSession* session);

    bool isAvailable() const override;
    std::pair<int, int> zoomRange() const override;
    int zoomLevel() const override;
    void setZoomLevel(int level) override;
    void zoomIn() override;
    void zoomOut() override;

private:
    static const int zoomStep = 25;
    QPointer<Insta360LinkSession> m_session;
};

} // namespace infrastructure
