#!/bin/bash
export PATH="/opt/gcc-linaro-6.3.1-2017.05-x86_64_arm-linux-gnueabihf/bin/:$PATH"
rm -rf build || true
mkdir build
export TOOLCHAIN_FILE="/opt/gcc-linaro-6.3.1-2017.05-x86_64_arm-linux-gnueabihf/armv7-teampandory_pandoradx_gcc7-linux-gnueabihf.cmake"
cd build || exit
cmake .. -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE" -DCMAKE_CXX_FLAGS="-I/opt/sysroot-glibc-linaro-2.23-2017.05-arm-linux-gnueabihf/include" \
    -DCMAKE_EXE_LINKER_FLAGS="-L/opt/sysroot-glibc-linaro-2.23-2017.05-arm-linux-gnueabihf/lib"



make
arm-linux-gnueabihf-strip pandory
sync
date