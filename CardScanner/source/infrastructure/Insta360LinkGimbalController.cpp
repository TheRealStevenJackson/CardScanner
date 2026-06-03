#include "Insta360LinkGimbalController.h"
#include <algorithm>

namespace infrastructure {

Insta360LinkGimbalController::Insta360LinkGimbalController(Insta360LinkSession* session)
    : m_session(session)
{}

bool Insta360LinkGimbalController::isAvailable() const
{
    return m_session && m_session->hasControl();
}

void Insta360LinkGimbalController::panTiltRelative(int deltaPan, int deltaTilt)
{
    if (!m_session)
        return;
    int signX = 0;
    int magX = 0;
    if (deltaPan > 0) {
        signX = 1;
        magX = std::min(deltaPan, maxMagnitude);
    } else if (deltaPan < 0) {
        signX = 255;
        magX = std::min(-deltaPan, maxMagnitude);
    }
    int signY = 0;
    int magY = 0;
    if (deltaTilt > 0) {
        signY = 1;
        magY = std::min(deltaTilt, maxMagnitude);
    } else if (deltaTilt < 0) {
        signY = 255;
        magY = std::min(-deltaTilt, maxMagnitude);
    }
    m_session->sendPanTiltRel(signX, magX, signY, magY);
}

void Insta360LinkGimbalController::stop()
{
    if (m_session)
        m_session->sendPanTiltRel(0, 0, 0, 0);
}

} // namespace infrastructure
