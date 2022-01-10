#ifndef DXNATIVE_CORENAMEMAPPER_H
#define DXNATIVE_CORENAMEMAPPER_H


#include <string>
#include "Logger.h"

class CoreNameMapper {
protected:
    Logger logger;
public:
    std::string getNameForCore(std::string const& core);
};


#endif //DXNATIVE_CORENAMEMAPPER_H
