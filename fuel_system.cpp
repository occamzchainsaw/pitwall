#include "fuel_system.h"
#include "telemetry_data.h"
#include <numeric>

void FuelSystem::onLineCrossed(const TelemetryFrame& frame, PlayerDomainState& state) {
    auto& stint = state.fuelStint;
    const auto currentFuel = frame.FuelLevel;

    if (state.lastFuelAtSFLine == 0.0f)
        return;

    float used = state.lastFuelAtSFLine - currentFuel;
    state.lastFuelAtSFLine = currentFuel;
    state.lastLapFuel = used;
    if (used < 0.1f || used > 15.0f)
        return;

    state.fuelHistory.push_back(used);
    if (state.fuelHistory.size() > 12)
        state.fuelHistory.pop_front();

    state.fuelPerLap = withoutOutliers(state.fuelHistory);

    const auto fuelSamples = state.fuelPerLap.size();
    std::span<const float> fuelPerLap(state.fuelPerLap);
    if (fuelSamples >= 5)
        state.avgFuel5 = averageFuelN(fuelPerLap, 5);
    if (fuelSamples == state.fuelPerLap.size())
        state.avgFuel10 = averageFuelN(fuelPerLap, 10);

    auto availableFuel = currentFuel - FUEL_MARGIN;
    stint.fuelPerLap.push_back(used);
    stint.lapsCompleted++;
    auto cleanFuelStintHistory = withoutOutliers(stint.fuelPerLap);
    std::span<const float> fuelPerLapStint(cleanFuelStintHistory);
    stint.avgFuel = averageFuelN(fuelPerLapStint, fuelPerLapStint.size());
    stint.predictedLaps = availableFuel / stint.avgFuel;
    for (auto i = 0; i <= stint.targetsNumber; i++) {
        auto targetLaps = stint.predictedLaps + i;
        stint.fuelTargets[targetLaps] = availableFuel / targetLaps;
    }

    float longestAverage;
    if (stint.lapsCompleted > 10)
        longestAverage = stint.avgFuel;
    else if (state.avgFuel10 > 0)
        longestAverage = state.avgFuel10;
    else if (state.avgFuel5 > 0)
        longestAverage = state.avgFuel5;
    else
        longestAverage = 0.0f;

    if (longestAverage > 0.0f) {
        state.fuelNeededToEnd = longestAverage * frame.SessionLapsRemainEx + FUEL_MARGIN;
    }
}

void FuelSystem::onFuelAdded(const float currentFuel, PlayerDomainState& state) {
    auto& stint = state.fuelStint;
    std::span<const float> fuelPerLap(state.fuelPerLap);
    auto availableFuel = currentFuel - FUEL_MARGIN;

    stint.fuelPerLap.clear();
    stint.lapsCompleted = 0;

    if (stint.avgFuel > 0.0f) {
        stint.predictedLaps = availableFuel / stint.avgFuel;
    } else if (!fuelPerLap.empty()) {
        stint.predictedLaps = availableFuel / averageFuelN(fuelPerLap, fuelPerLap.size());
    } else {
        stint.predictedLaps = 0.0f;
    }

    stint.avgFuel = 0.0f;

    if (stint.predictedLaps > 0.0f) {
        for (auto i = 0; i <= stint.targetsNumber; i++) {
            auto targetLaps = stint.predictedLaps + i;
            stint.fuelTargets[targetLaps] = availableFuel / targetLaps;
        }
    } else {
        stint.fuelTargets.clear();
    }

    state.fuelAdded = false;
}

float FuelSystem::averageFuelN(std::span<const float> fuelPerLap, int nLaps) {
    auto subSpan = fuelPerLap.first(nLaps);
    return std::accumulate(subSpan.begin(), subSpan.end(), 0.0f) / (float)nLaps;
}
