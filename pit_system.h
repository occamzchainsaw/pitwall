#include "domain_state.h"

namespace PitSystem {
        void onPitEntry(int idx, float currentSessionTime, DomainState& state);
        void onPitExit(int idx, float currentSessionTime, int currentLap, DomainState& state);
        void onPitStallEntry(int idx, float currentSessionTime, DomainState& state);
        void onPitStallExit(int idx, float currentSessionTime, DomainState& state);
}
