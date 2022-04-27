#include <string>
#include <dirent.h>
#include <cstring>
#include "RomFolderTransmogrifier.h"

void RomFolderTransmogrifier::parseRom(std::string const &romFolder, std::string const &romFileName) {
    logger.log(romFolder + " " + romFileName);
    std::string storage = environment.getWorkingDirectory();
    std::string romPath = storage;
    std::string coreBase = storage;
    romPath.append("/../roms_pandory/" + romFolder + "/" + romFileName);
    coreBase.append("/cores/");
    RomMap coreInformation = romMapper.getCoreForFolder(romFolder);

    SettingsManager settingsManager;
    logger.log("TRYING TO IDENTIFY CUSTOM CORE FOR: "+ romFileName);
    std::string customCore = settingsManager.getRomSetting(romFileName, "core");
    if (!customCore.empty()) {
        coreInformation.core = customCore;
    }

    if (!coreInformation.core.empty()) {
        std::string romHash = gameListManager.addGameToList(romFolder, romFileName, coreInformation.suffix);
        if (!romHash.empty()) {
            xmlConfigWriter.write(romHash, coreBase, coreInformation, romPath);
        }
    }
}

void RomFolderTransmogrifier::scanFolder(std::string const &romFolder) {
    /* The original code from Macs used a different method but did not
     * sort roms. This alternate method ensures that roms are added in
     * the correct order from their respective folders
     **/
    struct dirent **fileList;
    int n,i;
    n = scandir(romFolder.c_str(), &fileList, nullptr, versionsort);
    if (n > 0) {
        for (i =0 ; i < n; ++i) {
            std::string romName = fileList[i]->d_name;
            if (romName != "." && romName != "..") {
                std::string romFolderBase = basename(romFolder.c_str());
                parseRom(romFolderBase, romName);
            }
            free(fileList[i]);
        }
        free(fileList);
    }
}

void RomFolderTransmogrifier::scanFolders(const std::string &root) {
    std::vector<std::string> folders = romMapper.getEmulatorFolders();
    for (const std::string& folder: folders) {
        std::string fullPath;
        fullPath += root + "/";
        fullPath += folder;
        scanFolder(fullPath);
    }
}