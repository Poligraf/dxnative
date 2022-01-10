#ifndef DXNATIVE_TOOLS_H
#define DXNATIVE_TOOLS_H


#include <string>
#include "Logger.h"

class Tools {
protected:
    Logger logger;
public:
    void shell(std::string const& cmd);
};


#endif //DXNATIVE_TOOLS_H
