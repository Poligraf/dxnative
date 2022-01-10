#ifndef DXNATIVE_XMLCONFIGWRITER_H
#define DXNATIVE_XMLCONFIGWRITER_H

#include <string>
#include "RomMapper.h"

class XMLConfigWriter {

public:
    void write(const std::string &romHash, const std::string &coreBase, RomMap &coreData, const std::string &romName);
};
#endif //DXNATIVE_XMLCONFIGWRITER_H
