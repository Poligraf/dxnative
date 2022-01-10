#include "SettingsManager.h"
#include "Dajoho.h"

SettingsManager::SettingsManager() {
    if (!dajoho::file_exists(path)) {
        FILE *fp;
        fp = fopen(path.c_str(), "w");
        tinyxml2::XMLPrinter xml(fp);
        xml.PushDeclaration(R"(xml version="1.0" encoding="UTF-8")");
        xml.OpenElement("pandory");
            xml.OpenElement("system" );
                addSetting(&xml, "scanlineOpacity", "0.3");
                addSetting(&xml, "useBetterScanlines", "true");
                addSetting(&xml, "disableAutomaticCredits", "true");
                addSetting(&xml, "disableForcedQualityFilter", "true");
            xml.CloseElement(); //settings

            xml.OpenElement("emulators" );
                addEmulator(&xml, "A800",  "atari800", "atari800");
                addEmulator(&xml, "A2600", "atari2600","stella2014");
                addEmulator(&xml, "GBA",   "gba",      "mgba");
                addEmulator(&xml, "GBC",   "gbc",      "gambatte");
                addEmulator(&xml, "GB",    "gb",       "gambatte");
                addEmulator(&xml, "PCE",   "pce",      "mednafen_pce_fast");
                addEmulator(&xml, "DOS",   "msdos",    "dosbox_svn");
                addEmulator(&xml, "Script","scripts",  "shell");
            xml.CloseElement(); //emulators
        xml.CloseElement(); //pandory

        fclose(fp);
    }
    doc.LoadFile(path.c_str());
    if (!doc.Error()) {
        tinyxml2::XMLElement *pandory = doc.FirstChildElement("pandory");

        romSettings = pandory->FirstChildElement("roms");
        systemSettings = pandory->FirstChildElement("system");
        emulatorSettings = pandory->FirstChildElement("emulators");
    }
}

std::string SettingsManager::getSetting(const std::string &settingName) {
    std::string xmlName;
    std::string xmlValue;
    if (!doc.Error()) {
        tinyxml2::XMLElement *setting = systemSettings->FirstChildElement("setting");
        for (; setting != nullptr; setting = setting->NextSiblingElement("setting")) {
            const char *rawSettingName = setting->Attribute("name");
            const char *rawSettingValue = setting->Attribute("value");
            if (rawSettingName != nullptr && rawSettingValue != nullptr) {
                xmlName = std::string(rawSettingName);
                if (xmlName == settingName) {
                    xmlValue = std::string(rawSettingValue);
                    break;
                }
            }
        }
    }
    return xmlValue;
}

void SettingsManager::addSetting(tinyxml2::XMLPrinter *xml, const char *settingName, const char *settingValue) {
    xml->OpenElement("setting");
    xml->PushAttribute("name", settingName);
    xml->PushAttribute("value", settingValue);
    xml->CloseElement();
}

void SettingsManager::addEmulator(tinyxml2::XMLPrinter *xml, const char *emulator, const char *folder, const char *core) {
    xml->OpenElement("emulator");
    xml->PushAttribute("suffix", emulator);
    xml->PushAttribute("folder", folder);
    xml->PushAttribute("core", core);
    xml->CloseElement();
}

tinyxml2::XMLElement * SettingsManager::getEmulatorMap() {
    return emulatorSettings;
}

std::string SettingsManager::getRomSetting(const std::string &romFileName, const std::string &property) {
    std::string xmlName;
    std::string xmlValue;
    if (!doc.Error()) {
        if (romSettings != nullptr) {
            tinyxml2::XMLElement *rom = romSettings->FirstChildElement("rom");
            for (; rom != nullptr; rom = rom->NextSiblingElement("rom")) {
                const char *rawRomName = rom->Attribute("name");
                const char *rawPropertyValue = rom->Attribute(property.c_str());
                if (rawRomName != nullptr && rawPropertyValue != nullptr) {
                    xmlName = std::string(rawRomName);
                    if (xmlName == romFileName) {
                        xmlValue = std::string(rawPropertyValue);
                        break;
                    }
                }
            }
        }
    }
    return xmlValue;
}

std::string SettingsManager::getCoreSetting(const std::string &coreName, const std::string &property) {
    std::string xmlName;
    std::string xmlValue;

    std::string baseCore = basename(coreName.c_str());
    std::string baseCoreWithoutExtension = baseCore.substr(0, baseCore.length()-12);


    if (!doc.Error()) {
        if (emulatorSettings != nullptr) {
            tinyxml2::XMLElement *emulator = emulatorSettings->FirstChildElement("emulator");
            if (property == "keymap") {
                int x = 1;
            }
            for (; emulator != nullptr; emulator = emulator->NextSiblingElement("emulator")) {
                const char *rawCoreName = emulator->Attribute("core");
                const char *rawPropertyValue = emulator->Attribute(property.c_str());
                if (rawCoreName != nullptr && rawPropertyValue != nullptr) {
                    xmlName = std::string(rawCoreName);
                    if (xmlName == baseCoreWithoutExtension) {
                        xmlValue = std::string(rawPropertyValue);
                        break;
                    }
                }
            }
        }
    }
    return xmlValue;
}

