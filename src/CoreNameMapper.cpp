#include <cstring>
#include "CoreNameMapper.h"

constexpr unsigned int hash(const char *s, int off = 0) {
    return !s[off] ? 5381 : (hash(s, off+1)*33) ^ s[off];
}

std::string CoreNameMapper::getNameForCore(const std::string &core) {
    std::string base;
    base = basename(core.c_str());

    switch( hash(base.c_str()) ) {
        case hash("cap32_libretro.so"):
            return "cap32";
        case hash("fba-external_libretro.so"):
        case hash("fbalpha2012_libretro.so"):
            return "FB Alpha 2012";
        case hash("fbneo_libretro.so"):
            return "FinalBurn Neo";
        case hash("mednafen_pce_fast_libretro.so"):
            return "Beetle PCE Fast";
        case hash("pcsx_rearmed_libretro.so"):
            return "PCSX-ReARMed";
        case hash("mame2003_plus_libretro.so"):
            return "MAME 2003-Plus";
        case hash("mame2003_libretro.so"):
            return "mame2003";
        case hash("tgbdual_libretro.so"):
            return "TGB Dual";
        case hash("gambatte_libretro.so"):
            return "Gambatte";
        case hash("stella2014_libretro.so"):
            return "Stella 2014";
        case hash("atari800_libretro.so"):
            return "Atari800";
        case hash("mgba_libretro.so"):
            return "mGBA";
        case hash("puae_libretro.so"):
            return "PUAE";
    }
    return "";
}
