#pragma once

#include "IGimbalController.h"
#include "Insta360LinkSession.h"
#include <QtCore/QPointer>

namespace infrastructure {

/// Gimbal controller for Insta360 Link via the Link Controller desktop app WebSocket.
/// Requires Insta360LinkSession to be connected and have acquired control.
class Insta360LinkGimbalController : public core::IGimbalController {
public:
    explicit Insta360LinkGimbalController(Insta360LinkSession* session);

    bool isAvailable() const override;
    void panTiltRelative(int deltaPan, int deltaTilt) override;
    void stop() override;

private:
    static const int maxMagnitude = 30;
    QPointer<Insta360LinkSession> m_session;
};

} // namespace infrastructure
