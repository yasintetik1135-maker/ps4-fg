#!/data/data/com.termux/files/usr/bin/bash
set -e

OO_PS4_TOOLCHAIN="$HOME/ps4_fg/OpenOrbis-PS4-Toolchain"
mkdir -p build pkg/sce_sys

echo "[1/3] ui_app/main.cpp derleniyor..."
clang++ --target=x86_64-pc-freebsd12-elf -fPIC -nostdinc -fno-exceptions -fno-rtti \
  -isysroot "$OO_PS4_TOOLCHAIN" \
  -isystem "$OO_PS4_TOOLCHAIN/include" \
  -I. \
  -c main.cpp -o build/main.o

echo "[2/3] ELF baglaniyor (sifir bagimlilik)..."
ld.lld -m elf_x86_64 -pie \
  --script "$OO_PS4_TOOLCHAIN/link.x" \
  -e _start --eh-frame-hdr \
  build/main.o \
  -o build/eboot.elf

echo "[3/3] eboot.bin (FSELF) uretiliyor..."
python3 "$OO_PS4_TOOLCHAIN/scripts/make_fself.py" \
  --paid 0x3800000000000011 \
  build/eboot.elf \
  pkg/eboot.bin

ls -lh pkg/eboot.bin
