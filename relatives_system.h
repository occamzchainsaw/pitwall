#include "domain_state.h"
#include "session_info.h"
#include "telemetry_data.h"

namespace RelativesSystem {
    struct CarGap {
        int carIdx;
        float gap;
        float sortKey;
        int lapDelta;
    };

    void calculateRelatives(const TelemetryFrame& frame, const SessionInfo& sessionInfo, DomainState& state);
}
