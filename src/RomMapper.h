#ifndef DXNATIVE_ROMMAPPER_H
#define DXNATIVE_ROMMAPPER_H

#include <string>
#include <vector>
#include <map>
#include "SettingsManager.h"

struct RomMap
{
    std::string folder;
    std::string core;
    std::string suffix;
};

class RomMapper {
protected:
    SettingsManager settingsManager;
    std::map<std::string, RomMap> mapList;
public:
    RomMapper();
    std::vector<std::string> getEmulatorFolders();
    RomMap getCoreForFolder(std::string const &folderName);
};



#endif //DXNATIVE_ROMMAPPER_H
