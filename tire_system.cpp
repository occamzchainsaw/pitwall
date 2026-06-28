#include "tire_system.h"

void TireSystem::onTiresChanged(const TelemetryFrame &frame, PlayerDomainState &state) {
    auto& stint = state.tireStint;

    stint.wearLeftFrontL    = frame.LFwearL;
    stint.wearLeftFrontM    = frame.LFwearM;
    stint.wearLeftFrontR    = frame.LFwearR;
    stint.wearRightFrontL   = frame.RFwearL;
    stint.wearRightFrontM   = frame.RFwearM;
    stint.wearRightFrontR   = frame.RFwearR;
    stint.wearRightRearL    = frame.RRwearL;
    stint.wearRightRearM    = frame.RRwearM;
    stint.wearRightRearR    = frame.RRwearR;
    stint.wearLeftRearL     = frame.LRwearL;
    stint.wearLeftRearM     = frame.LRwearM;
    stint.wearLeftRearR     = frame.LRwearR;

    stint.tempLeftFrontL    = frame.LFtempCL;
    stint.tempLeftFrontM    = frame.LFtempCM;
    stint.tempLeftFrontR    = frame.LFtempCR;
    stint.tempRightFrontL   = frame.RFtempCL;
    stint.tempRightFrontM   = frame.RFtempCM;
    stint.tempRightFrontR   = frame.RFtempCR;
    stint.tempRightRearL    = frame.RRtempCL;
    stint.tempRightRearM    = frame.RRtempCM;
    stint.tempRightRearR    = frame.RRtempCR;
    stint.tempLeftRearL     = frame.LRtempCL;
    stint.tempLeftRearM     = frame.LRtempCM;
    stint.tempLeftRearR     = frame.LRtempCR;
}
