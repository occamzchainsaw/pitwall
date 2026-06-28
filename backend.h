#include "domain_state.h"
#include "session_info.h"
#include "telemetry_data.h"
#include "telemetry_source.h"
#include "var_index_cache.h"

class Backend {
    public:
        explicit Backend(ITelemetrySource& source) : sdk_(source) {}

        void run();

    private:
        TelemetryFrame readFrame();
        void cacheVarIndices();

        ITelemetrySource& sdk_;

        VarIdxCache idxCache_{};
        TelemetryFrame curr_{};
        TelemetryFrame prev_{};

        DomainState state_{};
        SessionInfo session_{};

        bool shutdown_;
        bool idxCached_;

        //WSServer ws_;
};
