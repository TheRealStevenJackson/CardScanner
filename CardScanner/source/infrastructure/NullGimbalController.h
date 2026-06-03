#pragma once

#include "IGimbalController.h"

namespace infrastructure {

/// No-op gimbal controller when no hardware gimbal is present or connected.
class NullGimbalController : public core::IGimbalController {
public:
    bool isAvailable() const override { return false; }
    void panTiltRelative(int /* deltaPan */, int /* deltaTilt */) override {}
    void stop() override {}
};

} // namespace infrastructure
