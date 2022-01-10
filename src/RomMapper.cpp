#include "RomMapper.h"

RomMapper::RomMapper() {
    tinyxml2::XMLElement *emulatorMap = settingsManager.getEmulatorMap();
    if (emulatorMap != nullptr) {
        tinyxml2::XMLElement *emulator = emulatorMap->FirstChildElement("emulator");
        for (; emulator != nullptr; emulator = emulator->NextSiblingElement("emulator")) {
            const char *rawCore = emulator->Attribute("core");
            const char *rawFolder = emulator->Attribute("folder");
            const char *rawSuffix = emulator->Attribute("suffix");
            if (rawCore != nullptr && rawFolder != nullptr && rawSuffix != nullptr) {
                mapList[rawFolder] = {rawFolder, rawCore, rawSuffix };
            }
        }
    }
}

RomMap RomMapper::getCoreForFolder(std::string const &folderName) {

    std::map<std::string, RomMap>::iterator it;
    for (it = mapList.begin(); it != mapList.end(); it++) {
        if (folderName == it->second.folder) {
            return it->second;
        }
    }
    return RomMap{};
}

std::vector<std::string> RomMapper::getEmulatorFolders() {
    std::vector<std::string> romNames;
    std::map<std::string, RomMap>::iterator it;
    for (it = mapList.begin(); it != mapList.end(); it++) {
        romNames.push_back(it->second.folder);
    }
    return romNames;
}
