rm -rf build || true
mkdir build
cd build || exit
cmake .. -DCMAKE_TOOLCHAIN_FILE=/home/dajoho/.toolchains/linaroDX/toolchain-arm-linux-gnueabihf.cmake
make
/home/dajoho/.toolchains/linaroDX/bin/arm-linux-gnueabihf-strip pandory
cp -f pandory /run/media/dajoho/DX/pandory/
sync
date