#include <cstdlib>
#include "SaveData.h"

bool SaveData::moveSaveStates() {
    system("mv -f savedata/*.srm \"../romsp/\"");
    system("mv -f savedata/*.fs \"../roms/\"");
    system("mv -f savedata/*.nv \"../roms/\"");
    system("mv -f configs/mame2003/* \"../roms/mame2003/cfg/\"");
    return false;
}
