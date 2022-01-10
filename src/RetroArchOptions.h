#ifndef DXNATIVE_RETROARCHOPTIONS_H
#define DXNATIVE_RETROARCHOPTIONS_H
#include "RetroArchConfigAbstract.h"

class RetroArchOptions : public RetroArchConfigAbstract {
    std::string getConfigFileName() override;
public:
    RetroArchOptions();
};

#endif //DXNATIVE_RETROARCHOPTIONS_H
