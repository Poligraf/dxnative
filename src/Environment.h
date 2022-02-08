#ifndef DXNATIVE_ENVIRONMENT_H
#define DXNATIVE_ENVIRONMENT_H


#include <string>

class Environment {

public:
    std::string getExecutablePath();
    std::string getExternalCorePath();
    bool isLateDX12();
    bool isEarlyDX12();
    std::string getWorkingDirectory();

protected:
    std::string getVersionHash();
};


#endif //DXNATIVE_ENVIRONMENT_H
