#ifndef DXNATIVE_RETROARCHCONFIGABSTRACT_H
#define DXNATIVE_RETROARCHCONFIGABSTRACT_H

#include <map>
#include "Logger.h"

class RetroArchConfigAbstract {
protected:
    Logger logger;
    virtual std::string getConfigFileName();
    std::map<std::string, std::string> customSettings;
    std::map<std::string, std::string> defaultSettings;
public:
    virtual void generate();
    virtual void setCustomSetting(std::string const& key, std::string const& value);
};

#endif //DXNATIVE_RETROARCHCONFIGABSTRACT_H
