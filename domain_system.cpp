#include "domain_system.h"
#include "domain_state.h"
#include "pit_system.h"
#include "fuel_system.h"
#include "tire_system.h"
#include "relatives_system.h"

void DomainSystem::update(
    const TelemetryFrame& prev,
    const SessionInfo& sessionInfo,
    const TelemetryFrame& curr,
    DomainState& state
) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (!prev.CarIdxOnPitRoad[i] && curr.CarIdxOnPitRoad[i])
            PitSystem::onPitEntry(i, curr.SessionTime, state);

        if (prev.CarIdxOnPitRoad[i] && !curr.CarIdxOnPitRoad[i])
            PitSystem::onPitExit(i, curr.SessionTime, curr.CarIdxLap[i], state);

        if (prev.CarIdxTrackSurface[i] != TrkLoc::InPitStall && curr.CarIdxTrackSurface[i] == TrkLoc::InPitStall)
            PitSystem::onPitStallEntry(i, curr.SessionTime, state);

        if (prev.CarIdxTrackSurface[i] == TrkLoc::InPitStall && curr.CarIdxTrackSurface[i] != TrkLoc::InPitStall)
            PitSystem::onPitStallExit(i, curr.SessionTime, state);
    }

    if (curr.Lap > prev.Lap)
        FuelSystem::onLineCrossed(curr, state.playerCar);

    if (curr.PlayerCarInPitStall && curr.FuelLevel > prev.FuelLevel)
        state.playerCar.fuelAdded = true;

    if (!curr.OnPitRoad && state.playerCar.fuelAdded)
        FuelSystem::onFuelAdded(curr.FuelLevel, state.playerCar);

    if (curr.PlayerCarInPitStall &&
        (curr.LFwearM > prev.LFwearM || curr.RFwearM > prev.RFwearM ||
         curr.LRwearM > prev.LRwearM || curr.RRwearM > prev.RRwearM))
        TireSystem::onTiresChanged(prev, state.playerCar);

    RelativesSystem::calculateRelatives(curr, sessionInfo, state);
}
