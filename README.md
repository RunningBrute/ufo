# UFO

Minimal UEFI playground built with GNU-EFI, QEMU and OVMF.

## Installation of needed softwere:

* QEMU - pc emulator
* OVMF - uefi firmware
* mtools + dosfstools - for creating EFI disk image

```Bash
sudo apt install -y \
build-essential \
clang \
lld \
qemu-system-x86 \
ovmf \
mtools \
dosfstools \
nasm \
uuid-dev

sudo apt install -y gnu-efi
```

## Build

```Bash
mkdir build
cd build

cmake ..
cmake --build .
```

## Run

```Bash
cmake --build . --target run
```
