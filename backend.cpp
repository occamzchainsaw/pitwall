#include "backend.h"
#include "session_info_system.h"
#include "telemetry_data.h"
#include "domain_system.h"
#include "yaml-cpp/node/node.h"
#include "yaml-cpp/node/parse.h"
#include <utility>

void Backend::run() {
    while (!shutdown_) {
        if (!sdk_.isConnected())
            return;

        if (!idxCached_)
            cacheVarIndices();

        if (!sdk_.nextFrame())
            return;

        std::swap(curr_, prev_);
        curr_ = readFrame();

        if (sdk_.wasSessionStrUpdated()) {
            auto rootNode = YAML::Load(sdk_.getSessionStr());
            SessionInfoSystem::onUpdate(rootNode, session_);
        }

        DomainSystem::update(prev_, session_, curr_, state_);
    }
}

TelemetryFrame Backend::readFrame() {
    TelemetryFrame f{};

    f.frameTickCount = sdk_.getVarInt(idxCache_.frameTickCount);
    f.AirTemp = sdk_.getVarFloat(idxCache_.AirTemp);
    f.Brake = sdk_.getVarFloat(idxCache_.Brake);
    f.BrakeRaw = sdk_.getVarFloat(idxCache_.BrakeRaw);
    for (int i = 0; i < sdk_.getVarCount(idxCache_.CarIdxLap); i++) {
        f.CarIdxBestLapNum[i] = sdk_.getVarInt(idxCache_.CarIdxBestLapNum, i);
        f.CarIdxBestLapTime[i] = sdk_.getVarFloat(idxCache_.CarIdxBestLapTime, i);
        f.CarIdxClass[i] = sdk_.getVarInt(idxCache_.CarIdxClass, i);
        f.CarIdxClassPosition[i] = sdk_.getVarInt(idxCache_.CarIdxClassPosition, i);
        f.CarIdxEstTime[i] = sdk_.getVarFloat(idxCache_.CarIdxEstTime, i);
        f.CarIdxF2Time[i] = sdk_.getVarFloat(idxCache_.CarIdxF2Time, i);
        f.CarIdxGear[i] = sdk_.getVarInt(idxCache_.CarIdxGear, i);
        f.CarIdxLap[i] = sdk_.getVarInt(idxCache_.CarIdxLap, i);
        f.CarIdxLapCompleted[i] = sdk_.getVarInt(idxCache_.CarIdxLapCompleted, i);
        f.CarIdxLapDistPct[i] = sdk_.getVarFloat(idxCache_.CarIdxLapDistPct, i);
        f.CarIdxLastLapTime[i] = sdk_.getVarFloat(idxCache_.CarIdxLastLapTime, i);
        f.CarIdxOnPitRoad[i] = sdk_.getVarBool(idxCache_.CarIdxOnPitRoad, i);
        f.CarIdxPosition[i] = sdk_.getVarInt(idxCache_.CarIdxPosition, i);
        f.CarIdxRPM[i] = sdk_.getVarFloat(idxCache_.CarIdxRPM, i);
        f.CarIdxSessionFlags[i] = sdk_.getVarInt(idxCache_.CarIdxSessionFlags, i);
        f.CarIdxSteer[i] = sdk_.getVarFloat(idxCache_.CarIdxSteer, i);
        f.CarIdxTireCompound[i] = sdk_.getVarInt(idxCache_.CarIdxTireCompound, i);
        f.CarIdxTrackSurface[i] = sdk_.getVarInt(idxCache_.CarIdxTrackSurface, i);
    }
    f.DCDriversSoFar = sdk_.getVarInt(idxCache_.DCDriversSoFar);
    f.DCLapStatus = sdk_.getVarInt(idxCache_.DCLapStatus);
    f.FuelLevel = sdk_.getVarFloat(idxCache_.FuelLevel);
    f.FuelLevelPct = sdk_.getVarFloat(idxCache_.FuelLevelPct);
    f.FuelUsePerHour = sdk_.getVarFloat(idxCache_.FuelUsePerHour);
    f.Gear = sdk_.getVarInt(idxCache_.Gear);
    f.IsInGarage = sdk_.getVarBool(idxCache_.IsInGarage);
    f.IsOnTrackCar = sdk_.getVarBool(idxCache_.IsOnTrackCar);
    f.Lap = sdk_.getVarInt(idxCache_.Lap);
    f.LapBestLap = sdk_.getVarInt(idxCache_.LapBestLap);
    f.LapBestLapTime = sdk_.getVarFloat(idxCache_.LapBestLapTime);
    f.LapCompleted = sdk_.getVarInt(idxCache_.LapCompleted);
    f.LapCurrentLapTime = sdk_.getVarFloat(idxCache_.LapCurrentLapTime);
    f.LapDeltaToBestLap = sdk_.getVarFloat(idxCache_.LapDeltaToBestLap);
    f.LapDist = sdk_.getVarFloat(idxCache_.LapDist);
    f.LapDistPct = sdk_.getVarFloat(idxCache_.LapDistPct);
    f.LapLastLapTime = sdk_.getVarFloat(idxCache_.LapLastLapTime);
    f.LapLastNLapTime = sdk_.getVarFloat(idxCache_.LapLastNLapTime);
    f.LatAccel = sdk_.getVarFloat(idxCache_.LatAccel);
    f.LFtempCL = sdk_.getVarFloat(idxCache_.LFtempCL);
    f.LFtempCM = sdk_.getVarFloat(idxCache_.LFtempCM);
    f.LFtempCR = sdk_.getVarFloat(idxCache_.LFtempCR);
    f.LFwearL = sdk_.getVarFloat(idxCache_.LFwearL);
    f.LFwearM = sdk_.getVarFloat(idxCache_.LFwearM);
    f.LFwearR = sdk_.getVarFloat(idxCache_.LFwearR);
    f.LongAccel = sdk_.getVarFloat(idxCache_.LongAccel);
    f.LRtempCL = sdk_.getVarFloat(idxCache_.LRtempCL);
    f.LRtempCM = sdk_.getVarFloat(idxCache_.LRtempCM);
    f.LRtempCR = sdk_.getVarFloat(idxCache_.LRtempCR);
    f.LRwearL = sdk_.getVarFloat(idxCache_.LRwearL);
    f.LRwearM = sdk_.getVarFloat(idxCache_.LRwearM);
    f.LRwearR = sdk_.getVarFloat(idxCache_.LRwearR);
    f.OnPitRoad = sdk_.getVarBool(idxCache_.OnPitRoad);
    f.PitOptRepairLeft = sdk_.getVarFloat(idxCache_.PitOptRepairLeft);
    f.PitRepairLeft = sdk_.getVarFloat(idxCache_.PitRepairLeft);
    f.PitstopActive = sdk_.getVarBool(idxCache_.PitstopActive);
    f.PitSvFlags = sdk_.getVarInt(idxCache_.PitSvFlags);
    f.PitSvFuel = sdk_.getVarFloat(idxCache_.PitSvFuel);
    f.PlayerCarClass = sdk_.getVarInt(idxCache_.PlayerCarClass);
    f.PlayerCarClassPosition = sdk_.getVarInt(idxCache_.PlayerCarClassPosition);
    f.PlayerCarDriverIncidentCount = sdk_.getVarInt(idxCache_.PlayerCarDriverIncidentCount);
    f.PlayerCarIdx = sdk_.getVarInt(idxCache_.PlayerCarIdx);
    f.PlayerCarInPitStall = sdk_.getVarBool(idxCache_.PlayerCarInPitStall);
    f.PlayerCarMyIncidentCount = sdk_.getVarInt(idxCache_.PlayerCarMyIncidentCount);
    f.PlayerCarPitSvStatus = sdk_.getVarInt(idxCache_.PlayerCarPitSvStatus);
    f.PlayerCarPosition = sdk_.getVarInt(idxCache_.PlayerCarPosition);
    f.PlayerCarPowerAdjust = sdk_.getVarFloat(idxCache_.PlayerCarPowerAdjust);
    f.PlayerCarTeamIncidentCount = sdk_.getVarInt(idxCache_.PlayerCarTeamIncidentCount);
    f.PlayerCarTowTime = sdk_.getVarFloat(idxCache_.PlayerCarTowTime);
    f.PlayerCarWeightPenalty = sdk_.getVarFloat(idxCache_.PlayerCarWeightPenalty);
    f.PlayerTireCompound = sdk_.getVarInt(idxCache_.PlayerTireCompound);
    f.PlayerTrackSurface = sdk_.getVarInt(idxCache_.PlayerTrackSurface);
    f.Precipitation = sdk_.getVarFloat(idxCache_.Precipitation);
    f.RaceLaps = sdk_.getVarInt(idxCache_.RaceLaps);
    f.RelativeHumidity = sdk_.getVarFloat(idxCache_.RelativeHumidity);
    f.ReplaySessionTime = sdk_.getVarFloat(idxCache_.ReplaySessionTime);
    f.RFtempCL = sdk_.getVarFloat(idxCache_.RFtempCL);
    f.RFtempCM = sdk_.getVarFloat(idxCache_.RFtempCM);
    f.RFtempCR = sdk_.getVarFloat(idxCache_.RFtempCR);
    f.RFwearL = sdk_.getVarFloat(idxCache_.RFwearL);
    f.RFwearM = sdk_.getVarFloat(idxCache_.RFwearM);
    f.RFwearR = sdk_.getVarFloat(idxCache_.RFwearR);
    f.RRtempCL = sdk_.getVarFloat(idxCache_.RRtempCL);
    f.RRtempCM = sdk_.getVarFloat(idxCache_.RRtempCM);
    f.RRtempCR = sdk_.getVarFloat(idxCache_.RRtempCR);
    f.RRwearL = sdk_.getVarFloat(idxCache_.RRwearL);
    f.RRwearM = sdk_.getVarFloat(idxCache_.RRwearM);
    f.RRwearR = sdk_.getVarFloat(idxCache_.RRwearR);
    f.SessionFlags = sdk_.getVarInt(idxCache_.SessionFlags);
    f.SessionLapsRemainEx = sdk_.getVarInt(idxCache_.SessionLapsRemainEx);
    f.SessionLapsTotal = sdk_.getVarInt(idxCache_.SessionLapsTotal);
    f.SessionState = sdk_.getVarInt(idxCache_.SessionState);
    f.SessionTime = sdk_.getVarDouble(idxCache_.SessionTime);
    f.SessionTimeOfDay = sdk_.getVarFloat(idxCache_.SessionTimeOfDay);
    f.SessionTimeRemain = sdk_.getVarDouble(idxCache_.SessionTimeRemain);
    f.SessionTimeTotal = sdk_.getVarDouble(idxCache_.SessionTimeTotal);
    f.Skies = sdk_.getVarInt(idxCache_.Skies);
    f.Speed = sdk_.getVarFloat(idxCache_.Speed);
    f.Throttle = sdk_.getVarFloat(idxCache_.Throttle);
    f.ThrottleRaw = sdk_.getVarFloat(idxCache_.ThrottleRaw);
    f.TrackTempCrew = sdk_.getVarFloat(idxCache_.TrackTempCrew);
    f.TrackWetness = sdk_.getVarInt(idxCache_.TrackWetness);
    f.VelocityX = sdk_.getVarFloat(idxCache_.VelocityX);
    f.VelocityY = sdk_.getVarFloat(idxCache_.VelocityY);
    f.VelocityZ = sdk_.getVarFloat(idxCache_.VelocityZ);
    f.VertAccel = sdk_.getVarFloat(idxCache_.VertAccel);
    f.WeatherDeclaredWet = sdk_.getVarBool(idxCache_.WeatherDeclaredWet);
    f.WindVel = sdk_.getVarFloat(idxCache_.WindVel);

    return f;
}

void Backend::cacheVarIndices() {
    idxCache_.frameTickCount = sdk_.getVarIdx("SessionTick"); // no exact "frameTickCount" var - closest match is SessionTick
    idxCache_.AirTemp = sdk_.getVarIdx("AirTemp");
    idxCache_.Brake = sdk_.getVarIdx("Brake");
    idxCache_.BrakeRaw = sdk_.getVarIdx("BrakeRaw");
    idxCache_.CarIdxBestLapNum = sdk_.getVarIdx("CarIdxBestLapNum");
    idxCache_.CarIdxBestLapTime = sdk_.getVarIdx("CarIdxBestLapTime");
    idxCache_.CarIdxClass = sdk_.getVarIdx("CarIdxClass");
    idxCache_.CarIdxClassPosition = sdk_.getVarIdx("CarIdxClassPosition");
    idxCache_.CarIdxEstTime = sdk_.getVarIdx("CarIdxEstTime");
    idxCache_.CarIdxF2Time = sdk_.getVarIdx("CarIdxF2Time");
    idxCache_.CarIdxGear = sdk_.getVarIdx("CarIdxGear");
    idxCache_.CarIdxLap = sdk_.getVarIdx("CarIdxLap");
    idxCache_.CarIdxLapCompleted = sdk_.getVarIdx("CarIdxLapCompleted");
    idxCache_.CarIdxLapDistPct = sdk_.getVarIdx("CarIdxLapDistPct");
    idxCache_.CarIdxLastLapTime = sdk_.getVarIdx("CarIdxLastLapTime");
    idxCache_.CarIdxOnPitRoad = sdk_.getVarIdx("CarIdxOnPitRoad");
    idxCache_.CarIdxPosition = sdk_.getVarIdx("CarIdxPosition");
    idxCache_.CarIdxRPM = sdk_.getVarIdx("CarIdxRPM");
    idxCache_.CarIdxSessionFlags = sdk_.getVarIdx("CarIdxSessionFlags");
    idxCache_.CarIdxSteer = sdk_.getVarIdx("CarIdxSteer");
    idxCache_.CarIdxTireCompound = sdk_.getVarIdx("CarIdxTireCompound");
    idxCache_.CarIdxTrackSurface = sdk_.getVarIdx("CarIdxTrackSurface");
    idxCache_.DCDriversSoFar = sdk_.getVarIdx("DCDriversSoFar");
    idxCache_.DCLapStatus = sdk_.getVarIdx("DCLapStatus");
    idxCache_.FuelLevel = sdk_.getVarIdx("FuelLevel");
    idxCache_.FuelLevelPct = sdk_.getVarIdx("FuelLevelPct");
    idxCache_.FuelUsePerHour = sdk_.getVarIdx("FuelUsePerHour");
    idxCache_.Gear = sdk_.getVarIdx("Gear");
    idxCache_.IsInGarage = sdk_.getVarIdx("IsInGarage");
    idxCache_.IsOnTrackCar = sdk_.getVarIdx("IsOnTrackCar");
    idxCache_.Lap = sdk_.getVarIdx("Lap");
    idxCache_.LapBestLap = sdk_.getVarIdx("LapBestLap");
    idxCache_.LapBestLapTime = sdk_.getVarIdx("LapBestLapTime");
    idxCache_.LapCompleted = sdk_.getVarIdx("LapCompleted");
    idxCache_.LapCurrentLapTime = sdk_.getVarIdx("LapCurrentLapTime");
    idxCache_.LapDeltaToBestLap = sdk_.getVarIdx("LapDeltaToBestLap");
    idxCache_.LapDist = sdk_.getVarIdx("LapDist");
    idxCache_.LapDistPct = sdk_.getVarIdx("LapDistPct");
    idxCache_.LapLastLapTime = sdk_.getVarIdx("LapLastLapTime");
    idxCache_.LapLastNLapTime = sdk_.getVarIdx("LapLastNLapTime");
    idxCache_.LatAccel = sdk_.getVarIdx("LatAccel");
    idxCache_.LFtempCL = sdk_.getVarIdx("LFtempCL");
    idxCache_.LFtempCM = sdk_.getVarIdx("LFtempCM");
    idxCache_.LFtempCR = sdk_.getVarIdx("LFtempCR");
    idxCache_.LFwearL = sdk_.getVarIdx("LFwearL");
    idxCache_.LFwearM = sdk_.getVarIdx("LFwearM");
    idxCache_.LFwearR = sdk_.getVarIdx("LFwearR");
    idxCache_.LongAccel = sdk_.getVarIdx("LongAccel");
    idxCache_.LRtempCL = sdk_.getVarIdx("LRtempCL");
    idxCache_.LRtempCM = sdk_.getVarIdx("LRtempCM");
    idxCache_.LRtempCR = sdk_.getVarIdx("LRtempCR");
    idxCache_.LRwearL = sdk_.getVarIdx("LRwearL");
    idxCache_.LRwearM = sdk_.getVarIdx("LRwearM");
    idxCache_.LRwearR = sdk_.getVarIdx("LRwearR");
    idxCache_.OnPitRoad = sdk_.getVarIdx("OnPitRoad");
    idxCache_.PitOptRepairLeft = sdk_.getVarIdx("PitOptRepairLeft");
    idxCache_.PitRepairLeft = sdk_.getVarIdx("PitRepairLeft");
    idxCache_.PitstopActive = sdk_.getVarIdx("PitstopActive");
    idxCache_.PitSvFlags = sdk_.getVarIdx("PitSvFlags");
    idxCache_.PitSvFuel = sdk_.getVarIdx("PitSvFuel");
    idxCache_.PlayerCarClass = sdk_.getVarIdx("PlayerCarClass");
    idxCache_.PlayerCarClassPosition = sdk_.getVarIdx("PlayerCarClassPosition");
    idxCache_.PlayerCarDriverIncidentCount = sdk_.getVarIdx("PlayerCarDriverIncidentCount");
    idxCache_.PlayerCarIdx = sdk_.getVarIdx("PlayerCarIdx");
    idxCache_.PlayerCarInPitStall = sdk_.getVarIdx("PlayerCarInPitStall");
    idxCache_.PlayerCarMyIncidentCount = sdk_.getVarIdx("PlayerCarMyIncidentCount");
    idxCache_.PlayerCarPitSvStatus = sdk_.getVarIdx("PlayerCarPitSvStatus");
    idxCache_.PlayerCarPosition = sdk_.getVarIdx("PlayerCarPosition");
    idxCache_.PlayerCarPowerAdjust = sdk_.getVarIdx("PlayerCarPowerAdjust");
    idxCache_.PlayerCarTeamIncidentCount = sdk_.getVarIdx("PlayerCarTeamIncidentCount");
    idxCache_.PlayerCarTowTime = sdk_.getVarIdx("PlayerCarTowTime");
    idxCache_.PlayerCarWeightPenalty = sdk_.getVarIdx("PlayerCarWeightPenalty");
    idxCache_.PlayerTireCompound = sdk_.getVarIdx("PlayerTireCompound");
    idxCache_.PlayerTrackSurface = sdk_.getVarIdx("PlayerTrackSurface");
    idxCache_.Precipitation = sdk_.getVarIdx("Precipitation");
    idxCache_.RaceLaps = sdk_.getVarIdx("RaceLaps");
    idxCache_.RelativeHumidity = sdk_.getVarIdx("RelativeHumidity");
    idxCache_.ReplaySessionTime = sdk_.getVarIdx("ReplaySessionTime");
    idxCache_.RFtempCL = sdk_.getVarIdx("RFtempCL");
    idxCache_.RFtempCM = sdk_.getVarIdx("RFtempCM");
    idxCache_.RFtempCR = sdk_.getVarIdx("RFtempCR");
    idxCache_.RFwearL = sdk_.getVarIdx("RFwearL");
    idxCache_.RFwearM = sdk_.getVarIdx("RFwearM");
    idxCache_.RFwearR = sdk_.getVarIdx("RFwearR");
    idxCache_.RRtempCL = sdk_.getVarIdx("RRtempCL");
    idxCache_.RRtempCM = sdk_.getVarIdx("RRtempCM");
    idxCache_.RRtempCR = sdk_.getVarIdx("RRtempCR");
    idxCache_.RRwearL = sdk_.getVarIdx("RRwearL");
    idxCache_.RRwearM = sdk_.getVarIdx("RRwearM");
    idxCache_.RRwearR = sdk_.getVarIdx("RRwearR");
    idxCache_.SessionFlags = sdk_.getVarIdx("SessionFlags");
    idxCache_.SessionLapsRemainEx = sdk_.getVarIdx("SessionLapsRemainEx");
    idxCache_.SessionLapsTotal = sdk_.getVarIdx("SessionLapsTotal");
    idxCache_.SessionState = sdk_.getVarIdx("SessionState");
    idxCache_.SessionTime = sdk_.getVarIdx("SessionTime");
    idxCache_.SessionTimeOfDay = sdk_.getVarIdx("SessionTimeOfDay");
    idxCache_.SessionTimeRemain = sdk_.getVarIdx("SessionTimeRemain");
    idxCache_.SessionTimeTotal = sdk_.getVarIdx("SessionTimeTotal");
    idxCache_.Skies = sdk_.getVarIdx("Skies");
    idxCache_.Speed = sdk_.getVarIdx("Speed");
    idxCache_.Throttle = sdk_.getVarIdx("Throttle");
    idxCache_.ThrottleRaw = sdk_.getVarIdx("ThrottleRaw");
    idxCache_.TrackTempCrew = sdk_.getVarIdx("TrackTempCrew");
    idxCache_.TrackWetness = sdk_.getVarIdx("TrackWetness");
    idxCache_.VelocityX = sdk_.getVarIdx("VelocityX");
    idxCache_.VelocityY = sdk_.getVarIdx("VelocityY");
    idxCache_.VelocityZ = sdk_.getVarIdx("VelocityZ");
    idxCache_.VertAccel = sdk_.getVarIdx("VertAccel");
    idxCache_.WeatherDeclaredWet = sdk_.getVarIdx("WeatherDeclaredWet");
    idxCache_.WindVel = sdk_.getVarIdx("WindVel");

    idxCached_ = true;
}
