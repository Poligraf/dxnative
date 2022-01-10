#include <string>
#include "Branding.h"

bool Branding::brand() {
    // retroarch support
    system("mkdir /tmp/retroarch");
    bindMounter.mount("../pandory/retroarch", "/tmp/retroarch");

    bindMounter.mount("main_logo_384x224.png", "/usr/retroarch/logo/main_logo_384x224.png");
    bindMounter.mount("main_logo_640x480.png", "/usr/retroarch/logo/main_logo_640x480.png");
    bindMounter.mount("main_logo_640x480v.png", "/usr/retroarch/logo/main_logo_640x480v.png");
    bindMounter.mount("main_logo_1024x600.png", "/usr/retroarch/logo/main_logo_1024x600.png");
    bindMounter.mount("main_logo_1024x600v.png", "/usr/retroarch/logo/main_logo_1024x600v.png");
    bindMounter.mount("main_logo_1280x720.png", "/usr/retroarch/logo/main_logo_1280x720.png");
    bindMounter.mount("main_logo_1280x720v.png", "/usr/retroarch/logo/main_logo_1280x720v.png");
    return false;
}
