#include "Environment.h"
#include "Dajoho.h"
#include "MD5.h"
#include <libgen.h>
#include <unistd.h>
std::string Environment::getExecutablePath() {
    char result[512];
    ssize_t count = readlink("/proc/self/exe", result, 512);
    const char *path;
    if (count != -1) {
        path = dirname(result);
    }
    std::string pathName;
    pathName.append(path);
    return pathName;
}

std::string Environment::getExternalCorePath() {
    return getWorkingDirectory() + "/cores/";
}

std::string Environment::getWorkingDirectory() {
    if (dajoho::file_exists("/tmp/pandory_root")) {
        std::string root = dajoho::file_get_contents("/tmp/pandory_root");
        root = root.substr(0, root.length() - 1);
        return root;
    }
    return getExecutablePath();
}



bool Environment::isLateDX12() {
    // TODO: migrate to getVersionHash()?
    // poor man's check to determine DX version. take an md5 of the version png :-)
    std::string verFile = "/usr/retroarch/ver.png";
    if (dajoho::file_exists(verFile)) {
        std::string content = dajoho::file_get_contents(verFile);
        std::string hash = GetMD5String(content);
        if (hash == "f2af55cda0f15e1f89c1ee16f3ada0f0") {
            return true;
        }
    }
    return false;
}

bool Environment::isEarlyDX12() {
    std::string sysHash = getVersionHash();
    return (sysHash == "a3aa39288b959e3b9590b2ed77ebc13d" || sysHash == "f4306e9a5d9edd29d8206cbea81b4ff6");
}

std::string Environment::getVersionHash() {
    // poor man's check to determine DX version. take an md5 of the version png :-)
    std::string verFile = "/timestamp";
    if (dajoho::file_exists(verFile)) {
        std::string content = dajoho::file_get_contents(verFile);
        std::string hash = GetMD5String(content);
        return hash;
    }
    return "";
}
