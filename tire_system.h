#include "domain_state.h"
#include "telemetry_data.h"

namespace TireSystem {
    void onTiresChanged(const TelemetryFrame& frame, PlayerDomainState& state);
}
