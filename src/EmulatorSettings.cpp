#include <string>
#include "EmulatorSettings.h"
#include "Dajoho.h"

void EmulatorSettings::disableAutoCredits() {
    /* No credits to everyone, except Macs :-) */
    filePatcher.patch("/tmp/retro_tmp", 552, 1, "\\x00");
}

void EmulatorSettings::disableHdFilter() {
    /* No HQ filter, even on the KOA2 */
    filePatcher.patch("/tmp/retro_tmp", 768, 1, "\\x00");
}

std::string EmulatorSettings::getCurrentRom() {
    std::system("strings '/tmp/retro_tmp' | grep / | tail -1 > /tmp/pandory_rom");
    std::string currentRom = dajoho::file_get_contents("/tmp/pandory_rom");
    currentRom = currentRom.substr(0, currentRom.length() -1 );
    return currentRom;
}




std::string EmulatorSettings::getCurrentResolution() {
    std::string resolution = dajoho::file_get_contents("/tmp/drm_mode.cfg");
    resolution = resolution.substr(0, resolution.length() -1 );
    return resolution;
}

void EmulatorSettings::disableScanlines() {
    /* Turn off them grubby scanlines */
    filePatcher.patch("/tmp/retro_tmp", 772, 1, "\\x00");
}

void EmulatorSettings::enableScanlines() {
    /* Turn on scanlines */
    filePatcher.patch("/tmp/retro_tmp", 772, 1, "\\x01");
}

uint8_t EmulatorSettings::getSetting(int offset) {
    FILE *fp;
    fp = fopen("/tmp/retro_tmp", "rb");
    fseek(fp, offset, SEEK_SET);
    uint8_t value;
    fread(&value, 1, 1, fp);
    return value;
}

bool EmulatorSettings::scanlinesEnabled() {
    return (getSetting(772) == 1);
}

bool EmulatorSettings::hdmiConnected() {
    tools.shell("cat /sys/class/drm/card0-HDMI-A-1/status > /tmp/pandory_display");
    std::string display = dajoho::file_get_contents("/tmp/pandory_display");
    display = display.substr(0, display.length() -1 );
    if (display == "disconnected") {
        return false;
    }
    return true;
}