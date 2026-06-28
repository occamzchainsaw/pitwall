#pragma once

#include <map>
#include <string>
#include <unordered_map>
#include <vector>

struct DriverEntry {
    int carIdx;
    std::string userName;
    std::string teamName;
    int carNumber;
    int carClassId;
    int carId;
    std::string carName;
    std::string carClassName;
    std::string carClassColor;
    float carClassEstLapTime;
    int iRating;
    std::string license;
    std::string licenseColor;
    std::string flair;
    int currDriverIncidentCount;
    int teamIncidentCount;
};

struct PlayerDriverEntry {
    int carIdx;
    float carRedLine;
    float carFuelKgPerLtr;
    float carFuelMaxLtr;
    float carMaxFuelPct;
    float carSLFirstRPM;
    float carSLShiftRPM;
    float carSLLastRPM;
    float carSLBlinkRPM;
    std::string setupName;
    int incidentCount;
    std::unordered_map<int, std::string> tireCompounds;
};

struct SessionEntry {
    int number;
    int laps;
    float time;
    std::string type;
    std::string trackRubberState;
};

struct SessionInfo {
    std::string trackName;
    float trackLength;
    std::string trackLengthOfficial;
    std::string trackConfigName;
    float trackPitSpeedLimit;
    float trackPaceSpeed;

    float trackTemp;
    float trackTempCrew;
    float airTemp;
    float windVelocity;
    float windDirection;
    int relativeHumidity;
    float fogLevel;
    float precipitation;

    int numStarters;
    bool shortParadeLap;
    int incidentLimit;
    int incidentWarningInitialLimit;
    int incidentWarningSubsequentLimit;

    int currSessionNumber;
    std::vector<SessionEntry> sessions;

    int paceCarIdx;

    PlayerDriverEntry playerDriver;
    std::vector<DriverEntry> drivers;

    std::map<int, float> sectors;
};
