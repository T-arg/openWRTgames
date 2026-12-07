#!/bin/sh
# Escaper Droid for OpenWrt - builds static binaries without a C library (clang + lld).
#   bin/escaper-droid-armv7    OpenWrt ipq40xx and other 32-bit ARMv7 routers (Cortex-A7 and up)
#   bin/escaper-droid-x86_64   64-bit x86 Linux / OpenWrt x86_64
# On a Mac, to play locally instead:
#   clang++ -std=c++17 -O2 -w -Isrc/platform src/platform/term_mac.cpp -o escaper-droid-mac
set -e
cd "$(dirname "$0")"
mkdir -p bin
FLAGS="-std=c++17 -O2 -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-stack-protector \
 -fno-asynchronous-unwind-tables -fno-unwind-tables -nostdlib -static -fno-pic -no-pie -Isrc/platform -w \
 -fuse-ld=lld -ffunction-sections -fdata-sections -Wl,--gc-sections -Wl,-s"
clang++ --target=armv7a-linux-gnueabihf -mcpu=cortex-a7 -marm -mfloat-abi=soft $FLAGS src/platform/term.cpp -o bin/escaper-droid-armv7
clang++ --target=x86_64-linux-gnu $FLAGS src/platform/term.cpp -o bin/escaper-droid-x86_64
ls -l bin
