#include "src/DXNative.h"
#include "src/Dajoho.h"
#include <unistd.h>

int main(int argc, char *argv[]) {
    // we get copied to /tmp, so we need to chdir back to SD/USB.
    Environment environment;
    chdir(environment.getWorkingDirectory().c_str());

    DXNative app(argc, argv);
    app.main();
    return 0;
}