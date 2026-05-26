cmake_minimum_required(VERSION 3.20)

project(uefi_hello C)

set(CMAKE_C_STANDARD 11)

# ELF build
add_library(uefi_app OBJECT src/main.c)

target_include_directories(uefi_app PRIVATE
    /usr/include/efi
    /usr/include/efi/x86_64
)

target_compile_options(uefi_app PRIVATE
    -fpic
    -fshort-wchar
    -mno-red-zone
    -Wall
    -Wextra
)

add_custom_command(
    OUTPUT uefi_app.so

    COMMAND ld
        -nostdlib
        -znocombreloc
        -T /usr/lib/elf_x86_64_efi.lds
        -shared
        -Bsymbolic
        /usr/lib/crt0-efi-x86_64.o
        $<TARGET_OBJECTS:uefi_app>
        -L/usr/lib
        -lefi
        -lgnuefi
        -o uefi_app.so

    DEPENDS uefi_app
)

# ELF -> EFI
add_custom_command(
    OUTPUT BOOTX64.EFI

    COMMAND objcopy
        -j .text
        -j .sdata
        -j .data
        -j .dynamic
        -j .dynsym
        -j .rel
        -j .rela
        -j .reloc
        --target=efi-app-x86_64
        uefi_app.so
        BOOTX64.EFI

    DEPENDS uefi_app.so
)

add_custom_target(build_efi ALL
    DEPENDS BOOTX64.EFI
)

# FAT image
add_custom_command(
    OUTPUT fat.img

    COMMAND dd if=/dev/zero of=fat.img bs=1M count=64
    COMMAND mkfs.vfat fat.img

    COMMAND mmd -i fat.img ::EFI
    COMMAND mmd -i fat.img ::EFI/BOOT

    COMMAND mcopy -i fat.img BOOTX64.EFI ::EFI/BOOT/BOOTX64.EFI

    DEPENDS build_efi
)

add_custom_target(image ALL
    DEPENDS fat.img
)

# Run QEMU
add_custom_target(run
    COMMAND cp /usr/share/OVMF/OVMF_VARS_4M.fd OVMF_VARS.fd

    COMMAND qemu-system-x86_64
        -drive if=pflash,format=raw,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd
        -drive if=pflash,format=raw,file=OVMF_VARS.fd
        -drive format=raw,file=fat.img

    DEPENDS image
)