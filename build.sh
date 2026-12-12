#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p build
CFLAGS="--target=aarch64-none-elf -mcpu=cortex-a78 -O2 -fPIC -fno-plt -ffreestanding -fno-builtin \
 -fno-exceptions -fno-rtti -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-stack-protector \
 -fvisibility=hidden -fno-threadsafe-statics -nostdlib -Wall -Wextra -std=c++17"
clang $CFLAGS -c src/module.cpp -o build/module.o
clang --target=aarch64-none-elf -mcpu=cortex-a78 -fPIC -c src/crt0.S -o build/crt0.o
clang --target=aarch64-none-elf -mcpu=cortex-a78 -fPIC -c src/vthunk.S -o build/vthunk.o
ld.lld -shared -z now -z text -z max-page-size=0x1000 --hash-style=both \
 -init=dkp_module_init --build-id=none -T link.ld build/crt0.o build/vthunk.o build/module.o -o build/subsdk0.elf
python3 tools/elf2nso.py build/subsdk0.elf build/subsdk0
