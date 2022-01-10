#ifndef DXNATIVE_ROMFOLDERTRANSMOGRIFIER_H
#define DXNATIVE_ROMFOLDERTRANSMOGRIFIER_H

#include "GameListManager.h"
#include "XMLConfigWriter.h"
#include "Logger.h"
#include "RomMapper.h"
#include "Environment.h"

class RomFolderTransmogrifier {
protected:
    Environment environment;
    GameListManager gameListManager;
    XMLConfigWriter xmlConfigWriter;
    Logger logger;
    RomMapper romMapper;
    void parseRom(std::string const &romFolder, std::string const &romFileName);
    void scanFolder(std::string const &romFolder);
public:
    void scanFolders(std::string const &root);
};
#endif //DXNATIVE_ROMFOLDERTRANSMOGRIFIER_H
