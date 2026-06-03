#pragma once

namespace core {

/// Abstraction for controlling a camera gimbal (pan/tilt).
/// Implementations may be device-specific (e.g. Insta360 Link) or no-op.
class IGimbalController {
public:
    virtual ~IGimbalController() = default;

    /// Returns true if a controllable gimbal is present and ready.
    virtual bool isAvailable() const = 0;

    /// Moves the gimbal by a relative amount. Sign indicates direction:
    /// pan: positive = right, negative = left; tilt: positive = up, negative = down.
    /// Magnitude is device-dependent (e.g. speed or step count).
    virtual void panTiltRelative(int deltaPan, int deltaTilt) = 0;

    /// Stops any current pan/tilt movement.
    virtual void stop() = 0;
};

} // namespace core
