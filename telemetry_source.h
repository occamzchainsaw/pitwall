#pragma once

class ITelemetrySource {
    public:
        virtual ~ITelemetrySource() = default;

        virtual bool nextFrame() = 0;
        virtual bool isConnected() = 0;

        virtual int getVarIdx(const char* name) = 0;
        virtual int getVarType(int idx) = 0;
        virtual int getVarCount(int idx) = 0;

        virtual bool getVarBool(int idx, int entry = 0) = 0;
        virtual int getVarInt(int idx, int entry = 0) = 0;
        virtual float getVarFloat(int idx, int entry = 0) = 0;
        virtual double getVarDouble(int idx, int entry = 0) = 0;

        virtual int getSessionCt() = 0;
        virtual bool wasSessionStrUpdated() = 0;
        virtual const char* getSessionStr() = 0;
        virtual int getSessionStrVal(const char* path, char* val, int valLen) = 0;
        virtual bool isSessionStrUTF8() = 0;
};
