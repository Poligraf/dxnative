#ifndef DXNATIVE_BRANDING_H
#define DXNATIVE_BRANDING_H

#include "BindMounter.h"
#include "SettingsManager.h"
#include "EmulatorSettings.h"

class Branding {
protected:
    EmulatorSettings emulatorSettings;
    SettingsManager settingsManager;
    BindMounter bindMounter;
public:
    bool brand();
};
#endif //DXNATIVE_BRANDING_H