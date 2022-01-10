#include <string>
#include <iostream>
#include "FilePatcher.h"

int FilePatcher::patch(std::string filename, int start, int length, std::string hex) {
    std::string cmd = "printf '"+hex+"' | dd of="+filename+" bs=1 seek="+std::to_string(start)+" count="+std::to_string(length)+" conv=notrunc";
    std::cout << "BINARY PATCHING:" << cmd << std::endl;
    system(cmd.c_str());
    return 0;
}
