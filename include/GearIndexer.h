#pragma once
#include "Settings.h"
#include <stdint.h>

class GearIndexer {
public:
    enum class Readiness { Ready, InvalidSettings, NotCalibrated, NotReferenced };
    void zero();
    void rebase();
    Readiness readiness(const Settings& settings) const;
    bool target(const Settings& settings, int direction, int32_t& steps, double& angle);
    void complete(double angle);
    double angle() const { return angle_; }
    int64_t index() const { return count_; }
    bool referenced() const { return referenced_; }
    void invalidate() { referenced_ = false; }
private:
    double angle_ = 0;
    double anchor_ = 0;
    double increment_ = 0;
    int64_t count_ = 0;
    int64_t pendingCount_ = 0;
    uint32_t divisions_ = 0;
    bool degrees_ = false;
    bool referenced_ = false;
};
