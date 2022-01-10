#ifndef DXNATIVE_RETROARCHPLAYER_H
#define DXNATIVE_RETROARCHPLAYER_H

#include <string>
#include "EmulatorSettings.h"
#include "Logger.h"
#include "BindMounter.h"
#include "Environment.h"
#include "RetroArchIni.h"
#include "SettingsManager.h"
#include "RetroArchOptions.h"
#include "CoreNameMapper.h"
#include "CustomRomInfo.h"
#include "Tools.h"

class RetroArchPlayer {
protected:
    std::string token = "hhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhh";
    Environment environment;
    EmulatorSettings emulatorSettings;
    SettingsManager settingsManager;
    Logger logger;
    Tools tools;
    CoreNameMapper coreNameMapper;
    romData romInformation;
    BindMounter bindMounter;
    std::string core;
    RetroArchIni retroArchIni;
    RetroArchOptions retroArchOptions;
    std::string findCustomSetting(std::string const& settingName, std::string const& romName);
public:
    void setCore(std::string &customCore);
    void start();
    void setRomInformation(romData data);
};
#endif //DXNATIVE_RETROARCHPLAYER_H
