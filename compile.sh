#!/bin/bash
export PATH="/opt/gcc-linaro-6.3.1-2017.05-x86_64_arm-linux-gnueabihf/bin/:$PATH"
rm -rf build-arm || true
mkdir build-arm
export TOOLCHAIN_FILE="/opt/gcc-linaro-6.3.1-2017.05-x86_64_arm-linux-gnueabihf/armv7-teampandory_pandoradx_gcc7-linux-gnueabihf.meson"


export PKG_CONFIG_PATH="/opt/sysroot-glibc-linaro-2.23-2017.05-arm-linux-gnueabihf/lib/pkgconfig"

meson setup build-arm --cross-file "$TOOLCHAIN_FILE"
cd build-arm
meson compile
arm-linux-gnueabihf-strip pandory
sync
date
