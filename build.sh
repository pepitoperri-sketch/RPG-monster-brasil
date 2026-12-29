#!/bin/sh
set -e
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}
export PATH=$DEVKITPRO/devkitARM/bin:$DEVKITPRO/tools/bin:$PATH
arm-none-eabi-gcc -O2 -Wall -mthumb -mthumb-interwork -mcpu=arm7tdmi -specs=gba.specs main.c -o lendas.elf
arm-none-eabi-objcopy -O binary lendas.elf lendas.gba
gbafix lendas.gba
