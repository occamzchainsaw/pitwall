#pragma once

#include "telemetry_source.h"
#include "irsdk-1.20/irsdk_client.h"

class IrsdkLiveSource : public ITelemetrySource {
    public:
        bool nextFrame() override { return irsdkClient::instance().waitForData(); }
        bool isConnected() override { return irsdkClient::instance().isConnected(); }

        int getVarIdx(const char* name) override { return irsdkClient::instance().getVarIdx(name); }
        bool getVarBool(int idx, int entry = 0) override { return irsdkClient::instance().getVarBool(idx, entry); }
        int getVarInt(int idx, int entry = 0) override { return irsdkClient::instance().getVarInt(idx, entry); }
        float getVarFloat(int idx, int entry = 0) override { return irsdkClient::instance().getVarFloat(idx, entry); }
        double getVarDouble(int idx, int entry = 0) override { return irsdkClient::instance().getVarDouble(idx, entry); }

        int getVarType(int idx) override { return irsdkClient::instance().getVarType(idx); }
        int getVarCount(int idx) override { return irsdkClient::instance().getVarCount(idx); }

        int getSessionCt() override { return irsdkClient::instance().getSessionCt(); }
        bool wasSessionStrUpdated() override { return irsdkClient::instance().wasSessionStrUpdated(); }
        const char* getSessionStr() override { return irsdkClient::instance().getSessionStr(); }
        int getSessionStrVal(const char* path, char* val, int valLen) override { return irsdkClient::instance().getSessionStrVal(path, val, valLen); }
        bool isSessionStrUTF8() override { return irsdkClient::instance().isSessionStrUTF8(); }
};
