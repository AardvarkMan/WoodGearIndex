#include "GearIndexer.h"
#include <math.h>
#include <limits.h>

void GearIndexer::zero() { angle_ = 0; anchor_ = 0; count_ = 0; increment_ = 0; divisions_ = 0; referenced_ = true; }
void GearIndexer::rebase() { anchor_ = angle_; count_ = 0; increment_ = 0; }
GearIndexer::Readiness GearIndexer::readiness(const Settings& s) const {
    if (!s.valid()) return Readiness::InvalidSettings;
    if (!s.calibrated) return Readiness::NotCalibrated;
    if (!referenced_) return Readiness::NotReferenced;
    return Readiness::Ready;
}
bool GearIndexer::target(const Settings& s, int dir, int32_t& steps, double& angle) {
    if (readiness(s) != Readiness::Ready || (dir != -1 && dir != 1)) return false;
    double increment = s.degrees ? s.increment : 360.0 / s.divisions;
    if (degrees_ != s.degrees || increment_ != increment || divisions_ != s.divisions) {
        anchor_ = angle_;
        count_ = 0;
        degrees_ = s.degrees;
        increment_ = increment;
        divisions_ = s.divisions;
    }
    constexpr int64_t maxExactCount = 9007199254740991LL;
    if ((dir > 0 && count_ >= maxExactCount) || (dir < 0 && count_ <= -maxExactCount)) return false;
    pendingCount_ = count_ + dir;
    angle = s.degrees ? anchor_ + static_cast<double>(pendingCount_) * s.increment :
        anchor_ + static_cast<double>(pendingCount_) * 360.0 / s.divisions;
    double pos = angle * s.stepsPerDegree;
    if (!isfinite(angle) || angle == angle_ || !isfinite(pos) ||
        pos < INT32_MIN + 2.0 || pos > INT32_MAX - 2.0) return false;
    steps = static_cast<int32_t>(llround(pos));
    return true;
}
void GearIndexer::complete(double angle) { angle_ = angle; count_ = pendingCount_; }
