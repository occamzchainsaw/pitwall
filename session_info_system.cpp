#include "session_info_system.h"
#include "yaml-cpp/node/parse.h"
#include "yaml-cpp/node/iterator.h" // IWYU pragma: export
#include <cstdio>
#include <unordered_map>

void SessionInfoSystem::onUpdate(const YAML::Node root, SessionInfo& session) {
    auto weekend = root["WeekendInfo"];
    session.trackName = weekend["TrackDisplayName"].as<std::string>();
    float km;
    sscanf(weekend["TrackLength"].as<std::string>().c_str(), "%f", &km);
    session.trackLength = km;
    session.trackLengthOfficial = weekend["TrackLengthOfficial"].as<std::string>();
    session.trackConfigName = weekend["TrackConfigName"].as<std::string>();
    session.trackPitSpeedLimit = weekend["TrackPitSpeedLimit"].as<float>();
    session.trackPaceSpeed = weekend["TrackPaceSpeed"].as<float>();
    session.trackTemp = weekend["TrackSurfaceTemp"].as<float>();
    session.trackTempCrew = weekend["TrackSurfaceTempCrew"].as<float>();
    session.airTemp = weekend["TrackAirTemp"].as<float>();
    session.windVelocity = weekend["TrackWindVel"].as<float>();
    session.windDirection = weekend["TrackWindDir"].as<float>();
    session.relativeHumidity = weekend["TrackRelativeHumidity"].as<int>();
    session.fogLevel = weekend["TrackFogLevel"].as<float>();
    session.precipitation = weekend["TrackPrecipitation"].as<float>();

    auto weekendOptions = root["WeekendInfo"]["WeekendOptions"];
    session.numStarters = weekendOptions["NumStarters"].as<int>();
    session.shortParadeLap = weekendOptions["ShortParadeLap"].as<bool>();
    session.incidentLimit = weekendOptions["IncidentLimit"].as<int>();
    session.incidentWarningInitialLimit = weekendOptions["IncidentWarningInitialLimit"].as<int>();
    session.incidentWarningSubsequentLimit = weekendOptions["IncidentWarningSubsequentLimit"].as<int>();

    auto sessionInfo = root["WeekendInfo"]["SessionInfo"];
    session.currSessionNumber = sessionInfo["CurrentSessionNum"].as<int>();
    session.sessions.clear();
    for (const auto& s : sessionInfo["Sessions"]) {
        session.sessions.push_back({
            .number = s["SessionNum"].as<int>(),
            .laps = s["SessionLaps"].as<int>(),
            .time = s["SessionTime"].as<float>(),
            .type = s["SessionType"].as<std::string>(),
            .trackRubberState = s["SessionTrackRubberState"].as<std::string>(),
        });
    }

    auto driverInfo = root["DriverInfo"];
    session.paceCarIdx = driverInfo["PaceCarIdx"].as<int>();
    session.playerDriver = {
        .carIdx = driverInfo["DriverCarIdx"].as<int>(),
        .carRedLine = driverInfo["DriverCarRedLine"].as<float>(),
        .carFuelKgPerLtr = driverInfo["DriverCarFuelKgPerLtr"].as<float>(),
        .carFuelMaxLtr = driverInfo["DriverCarFuelMaxLtr"].as<float>(),
        .carMaxFuelPct = driverInfo["DriverCarMaxFuelPct"].as<float>(),
        .carSLFirstRPM = driverInfo["DriverCarSLFirstRPM"].as<float>(),
        .carSLShiftRPM = driverInfo["DriverCarSLShiftRPM"].as<float>(),
        .carSLLastRPM = driverInfo["DriverCarSLLastRPM"].as<float>(),
        .carSLBlinkRPM = driverInfo["DriverCarSLBlinkRPM"].as<float>(),
        .setupName = driverInfo["DriverSetupName"].as<std::string>(),
        .incidentCount = driverInfo["DriverIncidentCount"].as<int>(),
        .tireCompounds = {},
    };
    for (const auto& t : driverInfo["DriverTires"]) {
        session.playerDriver.tireCompounds[t["TireIndex"].as<int>()] = t["TireCompoundType"].as<std::string>();
    }

    session.drivers.clear();
    for (const auto& d : driverInfo["Drivers"]) {
        session.drivers.push_back({
            .carIdx = d["CarIdx"].as<int>(),
            .userName = d["UserName"].as<std::string>(),
            .teamName = d["TeamName"].as<std::string>(),
            .carNumber = d["CarNumberRaw"].as<int>(),
            .carClassId = d["CarClassID"].as<int>(),
            .carId = d["CarID"].as<int>(),
            .carName = d["CarScreenName"].as<std::string>(),
            .carClassName = d["CarClassShortName"].as<std::string>(),
            .carClassColor = d["CarClassColor"].as<std::string>(),
            .carClassEstLapTime = d["CarClassEstLapTime"].as<float>(),
            .iRating = d["IRating"].as<int>(),
            .license = d["LicString"].as<std::string>(),
            .licenseColor = d["LicColor"].as<std::string>(),
            .flair = d["FlairName"].as<std::string>(),
            .currDriverIncidentCount = d["CurDriverIncidentCount"].as<int>(),
            .teamIncidentCount = d["TeamIncidentCount"].as<int>(),
        });
    }

    auto splitTimeInfo = root["SplitTimeInfo"];
    session.sectors.clear();
    for (const auto& s : splitTimeInfo["Sectors"]) {
        session.sectors[s["SectorNum"].as<int>()] = s["SectorStartPct"].as<float>();
    }
}
