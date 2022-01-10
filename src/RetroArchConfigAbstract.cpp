#include <fstream>
#include "RetroArchConfigAbstract.h"
void RetroArchConfigAbstract::generate() {
    std::string iniTarget = getConfigFileName();

    std::ofstream iniStream;
    iniStream.open(iniTarget);
    for (const auto& kv : defaultSettings) {
        std::string configLine;
        std::string writeKey = kv.first;
        std::string writeValue = kv.second;

        if (customSettings.find(writeKey) != customSettings.end()) {
            std::string customValue = customSettings.at(writeKey);
            writeValue = customValue;
        }

        // only write placeholders if necessary
        if (writeValue != "@@@") {
            configLine.append(writeKey);
            configLine.append(" = \"");
            configLine.append(writeValue);
            configLine.append("\"\n");
        }
        iniStream << configLine.c_str();
    }
    iniStream.close();
}

void RetroArchConfigAbstract::setCustomSetting(const std::string &key, const std::string &value) {
    customSettings[key] = value;
}

std::string RetroArchConfigAbstract::getConfigFileName() {
    return "";
}

