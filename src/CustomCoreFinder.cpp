#include "CustomCoreFinder.h"
#include "Dajoho.h"
#include "Logger.h"

std::string CustomCoreFinder::getCustomCorePath(const std::string &coreName) {
    std::string externalCore = environment.getExternalCorePath() + coreName + "_libretro.so";
    if (dajoho::file_exists(externalCore)) {
        return externalCore;
    }
    std::string internalCore = "/usr/lib/libretro/" + coreName;
    if (internalCore.find("_libretro.so") == -1) {
        internalCore.append("_libretro.so");
    }
    return internalCore;
}
