#ifndef DXNATIVE_SETTINGSMANAGER_H
#define DXNATIVE_SETTINGSMANAGER_H

#include <tinyxml2.h>
#include <string>

class SettingsManager {
protected:
    std::string path = "pandory.xml";
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLElement *systemSettings;
    tinyxml2::XMLElement *romSettings;
    tinyxml2::XMLElement *emulatorSettings;
public:
    SettingsManager();
    std::string getSetting(const std::string &settingName);
    std::string getRomSetting(const std::string &romFileName, const std::string &property);
    std::string getCoreSetting(const std::string &coreName, const std::string &property);

    void addSetting(tinyxml2::XMLPrinter *pPrinter, const char *settingName, const char *settingValue);
    void addEmulator(tinyxml2::XMLPrinter *xml, const char *emulator, const char *folder, const char *core);

    tinyxml2::XMLElement * getEmulatorMap();
};


#endif //DXNATIVE_SETTINGSMANAGER_H
