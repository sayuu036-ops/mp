#include "./ignore.gnu-efi-4.0.4/inc/efi.h"
#include "./ignore.gnu-efi-4.0.4/inc/efilib.h"

EFI_STATUS
EFIAPI
efi_main (EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
	InitializeLib(ImageHandle, SystemTable);
	Print(L"Hello, world!\n");
	return EFI_SUCCESS;
}
