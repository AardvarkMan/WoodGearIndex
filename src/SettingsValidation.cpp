#include "Settings.h"
#include <math.h>

bool Settings::valid() const {
    return isfinite(stepsPerDegree) && stepsPerDegree >= 0 && stepsPerDegree <= 1000000 &&
        (!calibrated || stepsPerDegree >= 0.001) &&
        isfinite(backlash) && backlash >= 0 && backlash <= 10 &&
        isfinite(increment) && increment >= 0.000001 && increment <= 360 &&
        isfinite(speed) && speed >= 1 && speed <= 1000 &&
        isfinite(acceleration) && acceleration >= 1 && acceleration <= 10000 &&
        divisions >= 1 && divisions <= 1000000;
}
