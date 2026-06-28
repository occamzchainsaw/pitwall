#pragma once

#include "telemetry_const.h"
#include <array>
#include <cstdint>
#include <deque>
#include <unordered_map>
#include <vector>

struct PitState {
    bool inPitRoad;
    bool inPitStall;
    double pitRoadEntryTime;
    double pitStallEntryTime;
    int lastPitLap;
    float lastPitRoadDuration;
    float lastPitStallDuration;
};

struct FuelStintState {
    std::vector<float> fuelPerLap;
    int lapsCompleted;
    float avgFuel;
    float predictedLaps;
    uint8_t targetsNumber{ 3 };
    std::unordered_map<uint8_t, float> fuelTargets;
};

struct TireStintState {
    int tireCompound;

    float wearLeftFrontL;
    float wearLeftFrontM;
    float wearLeftFrontR;
    float wearRightFrontL;
    float wearRightFrontM;
    float wearRightFrontR;
    float wearRightRearL;
    float wearRightRearM;
    float wearRightRearR;
    float wearLeftRearL;
    float wearLeftRearM;
    float wearLeftRearR;

    float tempLeftFrontL;
    float tempLeftFrontM;
    float tempLeftFrontR;
    float tempRightFrontL;
    float tempRightFrontM;
    float tempRightFrontR;
    float tempRightRearL;
    float tempRightRearM;
    float tempRightRearR;
    float tempLeftRearL;
    float tempLeftRearM;
    float tempLeftRearR;
};

struct RelativeCarState {
    int carIdx;
    float gap;
};

struct RelativesState {
    std::vector<RelativeCarState> carsAhead;
    std::vector<RelativeCarState> carsBehind;
};

struct PlayerDomainState {
    std::deque<float> fuelHistory;
    std::vector<float> fuelPerLap;
    float avgFuel5;
    float avgFuel10;
    float lastFuelAtSFLine;
    float lastLapFuel;
    float fuelNeededToEnd;
    bool fuelAdded;
    FuelStintState fuelStint;
    TireStintState tireStint;
    RelativesState relatives;
};

struct DomainState {
    std::array<PitState, NUM_CARS> pitStates;
    PlayerDomainState playerCar;
};
