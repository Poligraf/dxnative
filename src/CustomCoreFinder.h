#ifndef DXNATIVE_CUSTOMCOREFINDER_H
#define DXNATIVE_CUSTOMCOREFINDER_H

#include "SettingsManager.h"
#include "Environment.h"

class CustomCoreFinder {
protected:
    SettingsManager settingsManager;
    Environment environment;
public:
    std::string getCustomCorePath(std::string const &coreName);
};
#endif //DXNATIVE_CUSTOMCOREFINDER_H
