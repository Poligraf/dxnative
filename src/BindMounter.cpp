#include <string>
#include <iostream>
#include "BindMounter.h"

void BindMounter::mount(const std::string &src, const std::string &dest) {
    std::string cmd;
    cmd = "mount -o bind \"" + src + "\" \"" + dest + "\" 2>&1";
    std::cout << "BIND MOUNTING: " <<  cmd << std::endl;
    tools.shell(cmd);
}

void BindMounter::dismount(const std::string &src) {
    std::string cmd;
    cmd = "umount \"" + std::string(src) + "\" 2>&1";
    std::cout << "UNMOUNTING: " <<  cmd << std::endl;
    tools.shell(cmd);
}
