#ifndef DXNATIVE_CUSTOMROMINFO_H
#define DXNATIVE_CUSTOMROMINFO_H

#include <string>
#include "EmulatorSettings.h"
#include "SettingsManager.h"
#include "CustomCoreFinder.h"

struct romData {
    bool custom;
    std::string fullPathName;
    std::string baseFileName;
    std::string originalName;
    std::string core;
    std::string baseOriginalName;
};

class CustomRomInfo {
protected:
    SettingsManager settingsManager;
    EmulatorSettings emulatorSettings;
    CustomCoreFinder customCoreFinder;
public:
    romData getRomInfo(const std::string &defaultCore);
};
#endif //DXNATIVE_CUSTOMROMINFO_H