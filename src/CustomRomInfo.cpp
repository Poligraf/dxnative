#include <cstring>
#include <tinyxml2.h>
#include "CustomRomInfo.h"
#include "Dajoho.h"

romData CustomRomInfo::getRomInfo(const std::string &defaultCore) {
    std::string currentRom = emulatorSettings.getCurrentRom();
    // for debugging purposes
    if (dajoho::file_exists("/home/dajoho")) {
        currentRom = "/tmp/1d60.zip";
    }
    std::size_t found = currentRom.find("/tmp/");

    romData romInfo;
    romInfo.custom = false;
    romInfo.core = defaultCore;
    romInfo.fullPathName = currentRom;
    romInfo.baseFileName = basename(currentRom.c_str());
    romInfo.originalName = currentRom;
    std::string customCore = defaultCore;
    std::string baseRomName = std::string(basename(romInfo.fullPathName.c_str()));

    if (found != std::string::npos) {
        std::string xmlPath = currentRom.substr(found);
        FILE *xmlFile;
        if ((xmlFile = fopen(xmlPath.c_str(), "r")) != nullptr) {
            tinyxml2::XMLDocument doc;
            doc.LoadFile(xmlFile);
            tinyxml2::XMLElement *rom = doc.FirstChildElement("rom");

            if (rom != nullptr) {
                if (rom->Attribute("core") != nullptr) {
                    customCore = basename(rom->Attribute("core"));
                    std::string customPath = rom->Attribute("path");
                    std::string chk;
                    if (customCore.length() >= 5) {
                        chk = customCore.substr(customCore.length() - 5, 5);
                    }
                    romInfo.custom = true;
                    baseRomName = std::string(basename(customPath.c_str()));
                    romInfo.originalName = customPath;
                    romInfo.baseOriginalName = baseRomName;
                    if (chk == "shell") {
                        romInfo.core = "shell";
                        fclose(xmlFile);
                        return romInfo;
                    }
                }
            }
            fclose(xmlFile);
        }
    }
    std::string userDefinedCore = settingsManager.getRomSetting(std::string(baseRomName), "core");
    if (defaultCore == "fbalpha2012" && userDefinedCore.empty()) {
        userDefinedCore = "fbalpha2012";
    }
    if (!userDefinedCore.empty()) {
        romInfo.custom = true;
        customCore = userDefinedCore;
    }
    romInfo.core = customCoreFinder.getCustomCorePath(customCore);
    return romInfo;
}

