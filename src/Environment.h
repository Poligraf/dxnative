#ifndef DXNATIVE_ENVIRONMENT_H
#define DXNATIVE_ENVIRONMENT_H


#include <string>

class Environment {

public:
    std::string getExecutablePath();
    std::string getExternalCorePath();
    bool isDX12();


    std::string getWorkingDirectory();
};


#endif //DXNATIVE_ENVIRONMENT_H
