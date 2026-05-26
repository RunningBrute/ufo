#include <efi.h>
#include <efilib.h>

// efi_main - just a main like in c++
// EFI_SYSTEM_TABLE - firmware services/interface
// Print - UEFI console output and L"..." is UTF-16 string
EFI_STATUS efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    InitializeLib(ImageHandle, SystemTable);

    Print(L"Hello from UEFI!\n");
    Print(L"Press any key to continue...\n");

    SystemTable->ConIn->Reset(SystemTable->ConIn, FALSE);

    EFI_INPUT_KEY key;
    UINTN index;

    const UINTN waitForSingleEvent = 1;
    EFI_BOOT_SERVICES* bootServices = SystemTable->BootServices;
    bootServices->WaitForEvent(
        waitForSingleEvent,
        &SystemTable->ConIn->WaitForKey,
        &index
    );

    EFI_SIMPLE_TEXT_IN_PROTOCOL* connIn = SystemTable->ConIn;
    connIn->ReadKeyStroke(
        SystemTable->ConIn,
        &key
    );

    return EFI_SUCCESS;
}