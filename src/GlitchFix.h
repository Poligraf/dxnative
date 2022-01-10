#ifndef DXNATIVE_GLITCHFIX_H
#define DXNATIVE_GLITCHFIX_H

#include "BindMounter.h"

class GlitchFix {
protected:
    BindMounter bindMounter;
public:
    void fixLoadingScreenGlitch();
};
#endif //DXNATIVE_GLITCHFIX_H
