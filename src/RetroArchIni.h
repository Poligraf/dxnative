#ifndef DXNATIVE_RETROARCHINI_H
#define DXNATIVE_RETROARCHINI_H

#include <string>
#include <map>
#include "Logger.h"
#include "RetroArchConfigAbstract.h"

class RetroArchIni : public RetroArchConfigAbstract {
protected:
    std::string getConfigFileName() override;

public:
    RetroArchIni();
};
#endif //DXNATIVE_RETROARCHINI_H