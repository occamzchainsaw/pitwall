# Yaml

## library

yaml-cpp - [tutorial](https://github.com/jbeder/yaml-cpp/wiki/Tutorial)

## logic

`sessionInfoUpdate` ticks every time there is an update to the session info string - use that

```cpp
void Backend::checkYAMLUpdate() {
    int ver = sdk_.getHeader().sessionInfoUpdate;
    if (ver == lastYAMLVer_) return;
    lastYAMLVer_ = ver;

    YAML::Node root = YAML::Load(sdk_.getSessionStr());
    parseSession(root, session_);
    ws_.sendSessionInfo(session_);  // push to all connected clients immediately
}
```

directly traverse the nodes to parse the contents

```cpp
void parseSession(const YAML::Node& root, SessionInfo& out) {
    auto weekend = root["WeekendInfo"];
    out.track.displayName    = weekend["TrackDisplayName"].as<std::string>();
    out.track.numTurns       = weekend["TrackNumTurns"].as<int>();
    // NOTE: TrackLength comes as "3.20 km" — strip the unit
    float km;
    sscanf(weekend["TrackLength"].as<std::string>().c_str(), "%f", &km);
    out.track.lengthKm = km;

    out.playerCarIdx = root["DriverInfo"]["DriverCarIdx"].as<int>();

    out.drivers.clear();
    for (const auto& d : root["DriverInfo"]["Drivers"]) {
        if (d["IsSpectator"].as<int>() != 0) continue;  // skip spectators + pace car
        out.drivers.push_back({
            .carIdx    = d["CarIdx"].as<int>(),
            .userName  = d["UserName"].as<std::string>(),
            .carNumber = d["CarNumber"].as<std::string>(),
            .carClass  = d["CarClassShortName"].as<std::string>(),
            .iRating   = d["IRating"].as<int>(),
        });
    }

    // O(1) carIdx → driver lookup used constantly by systems + serializer
    out.driversByIdx.clear();
    for (const auto& e : out.drivers)
        out.driversByIdx[e.carIdx] = &e;

    out.sectors.clear();
    for (const auto& s : root["SplitTimeInfo"]["Sectors"])
        out.sectors.push_back({ s["SectorNum"].as<int>(), s["SectorStartPct"].as<float>() });
}
```
