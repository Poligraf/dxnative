#ifndef DXNATIVE_BINDMOUNTER_H
#define DXNATIVE_BINDMOUNTER_H

#include <string>
#include "Tools.h"

class BindMounter {
protected:
    Tools tools;
public:
    void mount(std::string const &src, std::string const &dest);
    void dismount(std::string const &src);
};
#endif //DXNATIVE_BINDMOUNTER_H