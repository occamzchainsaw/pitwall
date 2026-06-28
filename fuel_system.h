#include "domain_state.h"
#include "telemetry_data.h"
#include <algorithm>
#include <span>

#define FUEL_MARGIN 0.5f

namespace FuelSystem {
    void onLineCrossed(const TelemetryFrame& frame, PlayerDomainState& state);
    void onFuelAdded(float currentFuel, PlayerDomainState& state);
    float averageFuelN(std::span<const float> fuelPerLap, int nLaps);

    template<typename Container>
    std::vector<float> withoutOutliers(const Container& inContainer) {
        if (inContainer.size() <= 2)
            return std::vector<float>(inContainer.begin(), inContainer.end());

        auto [min_it, max_it] = std::minmax_element(inContainer.begin(), inContainer.end());

        std::vector<float> outVec;
        outVec.reserve(inContainer.size() - 2);

        for (auto it = inContainer.begin(); it != inContainer.end(); ++it) {
            if (it == min_it || it == max_it)
                continue;

            outVec.push_back(*it);
        }
        return outVec;
    }
}
