#ifndef DXNATIVE_DXNATIVE_H
#define DXNATIVE_DXNATIVE_H
#include "CommandLineArguments.h"
#include "BindMounter.h"
#include "Branding.h"
#include "MenuSounds.h"
#include "SaveData.h"
#include "FilePatcher.h"
#include "Environment.h"
#include "EmulatorSettings.h"
#include "Logger.h"
#include "GameListManager.h"
#include "GlitchFix.h"
#include "RetroArchPlayer.h"

class DXNative {
protected:
    CommandLineArguments args = CommandLineArguments(0, nullptr);
    GlitchFix glitchFix{};
    BindMounter bindMounter;
    Branding branding{};
    MenuSounds menuSounds{};
    SaveData saveData;
    Environment environment;
    Tools tools;
    EmulatorSettings emulatorSettings{};
    Logger logger;
    SettingsManager settingsManager;
public:
    DXNative(int i, char **pString);
    void main();
};
#endif //DXNATIVE_DXNATIVE_H