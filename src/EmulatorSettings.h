#ifndef DXNATIVE_EMULATORSETTINGS_H
#define DXNATIVE_EMULATORSETTINGS_H


#include "FilePatcher.h"
#include "Tools.h"

class EmulatorSettings {
protected:
    Tools tools;
    FilePatcher filePatcher;
    uint8_t getSetting(int offset);
public:
    void disableHdFilter();
    void disableAutoCredits();
    void disableScanlines();
    void enableScanlines();
    bool scanlinesEnabled();
    bool hdmiConnected();

    std::string getCurrentRom();
    std::string getCurrentResolution();
};

#endif //DXNATIVE_EMULATORSETTINGS_H
