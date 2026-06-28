#include "telemetry_data.h"
#include "domain_state.h"
#include "session_info.h"

namespace DomainSystem {
    void update(const TelemetryFrame& prev, const SessionInfo& sessionInfo, const TelemetryFrame& curr, DomainState& state);
}
