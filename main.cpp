#include <iostream>
#include "backend.h"

#ifdef USE_MOCK_IRSDK
#include "irsdk_mock_source.h"
#else
#include "irsdk_live_source.h"
#endif

int main() {
#ifdef USE_MOCK_IRSDK
    IrsdkMockSource source(MOCK_IBT_PATH);
#else
    IrsdkLiveSource source;
#endif

    Backend backend(source);
    backend.run();
}
