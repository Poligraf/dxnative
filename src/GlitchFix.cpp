#include <cstdlib>
#include "GlitchFix.h"

void GlitchFix::fixLoadingScreenGlitch() {
    // solves graphical glitching on the loading screens of 1.2 and 1.3 units.
    // this copies the theme files to /tmp/logo, removes the loading screens and
    // bind mounts the folder back to the original location, causing the firmware
    // to behave as if it is firmware 1.1, without any glitching.
    // This displays the 1.1 loading screens, which still exist on 1.2+
    system("mkdir /tmp/logo && busybox cp -f /usr/retroarch/logo/* /tmp/logo/ && rm -rf /tmp/logo/load*");
    bindMounter.mount("/tmp/logo/", "/usr/retroarch/logo/");
}
