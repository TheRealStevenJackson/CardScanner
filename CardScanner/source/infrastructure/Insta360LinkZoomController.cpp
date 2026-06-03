#include "Insta360LinkZoomController.h"
#include <algorithm>

namespace infrastructure {

Insta360LinkZoomController::Insta360LinkZoomController(Insta360LinkSession* session)
    : m_session(session)
{}

bool Insta360LinkZoomController::isAvailable() const
{
    return m_session && m_session->hasControl();
}

std::pair<int, int> Insta360LinkZoomController::zoomRange() const
{
    if (!m_session)
        return { 100, 100 };
    return { m_session->zoomMin(), m_session->zoomMax() };
}

int Insta360LinkZoomController::zoomLevel() const
{
    return m_session ? m_session->zoomCurrent() : 100;
}

void Insta360LinkZoomController::setZoomLevel(int level)
{
    if (m_session) {
        const auto range = zoomRange();
        level = std::clamp(level, range.first, range.second);
        m_session->sendZoom(level);
    }
}

void Insta360LinkZoomController::zoomIn()
{
    if (m_session)
        setZoomLevel(m_session->zoomCurrent() + zoomStep);
}

void Insta360LinkZoomController::zoomOut()
{
    if (m_session)
        setZoomLevel(m_session->zoomCurrent() - zoomStep);
}

} // namespace infrastructure
