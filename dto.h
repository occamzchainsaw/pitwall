#pragma once

#include "telemetry_const.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

struct CarTelemetry {
    float brake;
    float brakeRaw;
    float throttle;
    float throttleRaw;
    float rpm;
    float steeringAngle;
    float gear;
    float speed;
    float currentLapTime;
    float deltaToBestLap;
};

struct CarStanding {
    int classPosition;
    int overallPosition;
    float gapToLeader;
    float gapToCarInFront;
};

struct CarLaps {
    int bestLapNum;
    float bestLapTime;
    float lastLapTime;
    int currentLap;
    int lapsCompleted;
};

struct CarStatus {
    bool onPitRoad;
    bool inPitStall;
    int driverIncidentCount;
    int teamIncidentCount;
    int trackSurface;
    int tireCompound;
    std::vector<Flags> sessionFlags;
};

struct FuelCalculations {
    float currentFuelLevel;
    float avgFuelUse5;
    float avgFuelUse10;
    float lastLapFuelUse;
    float fuelNeededToEnd;
    int stintLapsCompleted;
    float stintAvgFuelUse;
    float stintPredictedLaps;
    std::unordered_map<uint8_t, float> fuelTargets;
};

struct CurrentPitStatus {
    bool pitStopActive;
    float optRepairLeft;
    float repairLeft;
    float fuelSet;
    std::vector<PitSvFlag> serviceFlags;
};

struct LastPitStatus {
    float pitRoadTime;
    float pitServiceTime;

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

struct Weather {
    float airTemp;
    float relativeHumidity;
    float trackTempCrew;
    float precipitation;
};
