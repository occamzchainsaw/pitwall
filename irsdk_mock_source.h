#pragma once

#include <string>
#include "telemetry_source.h"
#include "irsdk-1.20/irsdk_diskclient.h"

// Replays a recorded .ibt file as a stand-in for live telemetry.
// Frame data is whatever iRacing wrote at record time - may not match
// every live-only field (e.g. broadcast/session-control state).
class IrsdkMockSource : public ITelemetrySource {
    public:
        explicit IrsdkMockSource(const std::string& ibtPath) : disk_(ibtPath.c_str()) {}

        bool nextFrame() override { return disk_.getNextData(); }
        bool isConnected() override { return disk_.isFileOpen(); }

        int getVarIdx(const char* name) override { return disk_.getVarIdx(name); }
        int getVarType(int idx) override { return disk_.getVarType(idx); }
        int getVarCount(int idx) override { return disk_.getVarCount(idx); }

        bool getVarBool(int idx, int entry = 0) override { return disk_.getVarBool(idx, entry); }
        int getVarInt(int idx, int entry = 0) override { return disk_.getVarInt(idx, entry); }
        float getVarFloat(int idx, int entry = 0) override { return disk_.getVarFloat(idx, entry); }
        double getVarDouble(int idx, int entry = 0) override { return disk_.getVarDouble(idx, entry); }

        // .ibt session info is written once per file and doesn't change frame to frame,
        // so there's no real update counter to track - report "updated" once, then never again.
        int getSessionCt() override { return 1; }
        bool wasSessionStrUpdated() override {
            bool wasUpdated = !sessionStrRead_;
            sessionStrRead_ = true;
            return wasUpdated;
        }
        const char* getSessionStr() override { return disk_.getSessionStr(); }
        int getSessionStrVal(const char* path, char* val, int valLen) override { return disk_.getSessionStrVal(path, val, valLen); }
        bool isSessionStrUTF8() override { return disk_.isSessionStrUTF8(); }

    private:
        irsdkDiskClient disk_;
        bool sessionStrRead_ = false;
};
