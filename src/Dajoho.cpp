#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include "Dajoho.h"

std::string dajoho::file_get_contents(const std::string &filename) {
    std::ostringstream ss;
    ss << std::ifstream(filename.c_str()).rdbuf();
    return ss.str();
}

bool dajoho::file_exists(const std::string &filename) {
    struct stat buffer{};
    int result = (stat (filename.c_str(), &buffer) == 0);
    return (bool)result;
}

void dajoho::file_put_contents(const std::string &filename, const std::string &data) {
    std::ofstream destination;
    destination.open(filename);
    destination << data.c_str();
    destination.close();
}

void dajoho::shell(const std::string &cmd) {
    system(cmd.c_str());
}

bool dajoho::is_dir(const std::string &filename) {
    struct stat s{};
    if (stat(filename.c_str(),&s) == 0) {
        if( s.st_mode & S_IFDIR ) {
            return true;
        }
    }
    return false;
}

