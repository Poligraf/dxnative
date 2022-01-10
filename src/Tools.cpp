#include "Tools.h"
#include "Dajoho.h"

void Tools::shell(const std::string &cmd) {
    logger.log("EXECUTING SHELL: "+cmd);
    dajoho::shell(cmd);
}
