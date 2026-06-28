#include "relatives_system.h"
#include "domain_state.h"
#include "session_info.h"
#include "telemetry_data.h"
#include <algorithm>
#include <cmath>

void RelativesSystem::calculateRelatives(const TelemetryFrame& frame, const SessionInfo& sessionInfo, DomainState& state) {
    const auto numCars = frame.CarIdxLapDistPct.size();
    const auto playerCarIdx = sessionInfo.playerDriver.carIdx;

    const auto selfPct = frame.CarIdxLapDistPct[playerCarIdx];
    const auto selfEstTime = frame.CarIdxEstTime[playerCarIdx];
    const auto selfLap = frame.CarIdxLap[playerCarIdx];
    const auto ownClassEstLapTime = sessionInfo.drivers[playerCarIdx].carClassEstLapTime;

    std::vector<CarGap> candidates;

    for (int i = 0; i < numCars; i++) {
        if (i == playerCarIdx) continue;

        const auto otherPct = frame.CarIdxLapDistPct[i];
        const auto rawLapDelta = frame.CarIdxLap[i] - selfLap;

        const auto classRatio = sessionInfo.drivers[i].carClassEstLapTime / ownClassEstLapTime;
        const auto otherEstTime = frame.CarIdxEstTime[i] / classRatio;

        const bool wrap = std::fabsf(otherPct - selfPct) > 0.5f;

        float gap;
        int lapDelta = rawLapDelta;
        float wrappedSum = 0.0f;

        if (wrap) {
            if (selfPct > otherPct) {
                // other car ahead, just crossed the line, we haven't
                gap = otherEstTime - selfEstTime + ownClassEstLapTime;
                lapDelta -= 1;
                wrappedSum = 1.0f;
            } else {
                // other car behind, hasn't crossed the line yet, we have
                gap = otherEstTime - selfEstTime - ownClassEstLapTime;
                lapDelta += 1;
                wrappedSum = -1.0f;
            }
        } else {
            gap = otherEstTime - selfEstTime;
        }

        candidates.push_back({
            .carIdx = i,
            .gap = gap,
            .sortKey = otherPct + wrappedSum,
            .lapDelta = lapDelta
        });
    }

    std::sort(candidates.begin(), candidates.end(),
        [](const CarGap& a, const CarGap& b) { return a.sortKey > b.sortKey; });

    auto pivot = std::partition_point(candidates.begin(), candidates.end(),
        [selfPct](const CarGap& carGap) { return carGap.sortKey > selfPct; });

    std::vector<CarGap> ahead(std::max(pivot - 5, candidates.begin()), pivot);
    std::vector<CarGap> behind(pivot, std::min(pivot + 5, candidates.end()));

    for (CarGap cg : ahead) {
        state.playerCar.relatives.carsAhead.push_back({
            .carIdx = cg.carIdx,
            .gap = cg.gap
        });
    }
    for (CarGap cg : behind) {
        state.playerCar.relatives.carsBehind.push_back({
            .carIdx = cg.carIdx,
            .gap = cg.gap
        });
    }
}
