#include "pit_system.h"

void PitSystem::onPitEntry(int idx, float currentSessionTime, DomainState& state) {
    PitState& pit = state.pitStates[idx];
    pit.pitRoadEntryTime = currentSessionTime;
    pit.inPitRoad = true;
}

void PitSystem::onPitExit(int idx, float currentSessionTime, int currentLap, DomainState& state) {
    PitState& pit = state.pitStates[idx];
    pit.lastPitRoadDuration = currentSessionTime - pit.pitRoadEntryTime;
    pit.lastPitLap = currentLap;
    pit.inPitRoad = false;
}

void PitSystem::onPitStallEntry(int idx, float currentSessionTime, DomainState& state) {
    PitState& pit = state.pitStates[idx];
    pit.inPitStall = true;
    pit.pitStallEntryTime = currentSessionTime;
}

void PitSystem::onPitStallExit(int idx, float currentSessionTime, DomainState& state) {
    PitState& pit = state.pitStates[idx];
    pit.lastPitStallDuration = currentSessionTime - pit.pitStallEntryTime;
    pit.inPitStall = false;
}
