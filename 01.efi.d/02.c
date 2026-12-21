typedef uint64_t	UINTN;
typedef UINTN		EFI_STATUS;
#define EFIAPI

typedef void		VOID;
typedef VOID		*EFI_HANDLE;

typedef uint64_t	UINT64;
typedef uint32_t	UINT32;

typedef struct _EFI_TABLE_HEADER {
	UINT64		Signature;
	UINT32		Revision;
	UINT32		HeaderSize;
	UINT32		Reserved;
} EFI_TABLE_HEADER;

typedef uint16_t	CHAR16;

typedef bool		BOOLEAN;

/*
===============================================
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

int (*calc)(int, int);

calc = add;
calc(1, 2); // 1 + 2
calc = sub;
calc(1, 2); // 1 - 2
===============================================
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

typedef int (*CalcFunc)(int, int);
CalcFunc calc;

calc = add;
calc(1, 2); // 1 + 2
calc = sub;
calc(1, 2); // 1 - 2
===============================================
*/
#define IN

typedef
EFI_STATUS
(EFIAPI *EFI_INPUT_RESET) (
	IN struct _SIMPLE_INPUT_INTERFACE	*This,
	IN BOOLEAN				ExtendedVerification
	);

#define OUT

typedef
EFI_STATUS
(EFIAPI *EFI_INPUT_READ_KEY) (
	IN struct _SIMPLE_INPUT_INTERFACE	*This,
	OUT EFI_INPUT_KEY			*Key
	);

typedef struct _SIMPLE_INPUT_INTERFACE {
	EFI_INPUT_RESET		Reset;
	EFI_INPUT_READ_KEY	ReadKeyStroke;
	EFI_EVENT		WaitForKey;
} SIMPLE_INPUT_INTERFACE, EFI_SIMPLE_TEXT_IN_PROTOCOL;

typedef struct _EFI_SYSTEM_TABLE {
	EFI_TABLE_HEADER	Hdr;
	
	CHAR16			*FirmwareVendor;
	UINT32			FirmwareRevision;

	EFI_HANDLE		ConsoleInHandle;
	SIMPLE_INPUT_INTERFACE	*ConIn;

	EFI_HANDLE		ConsoleOutHandle;
	SIMPLE_TEXT_OUTPUT_INTERFACE	*ConOut; =================== todo

	EFI_RUNTIME_SERVICES	*RuntimeServices;
	EFI_BOOT_SERVICES	*BootServices;

	UINTN			NumberOfTableEntries;
	EFI_CONFIGURATION_TABLE	*ConfigurationTable;
} EFI_SYSTEM_TGABLE;

efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
	InitializeLib(ImageHandle, SystemTable);
	Print(L"Hello, world!\n");
	return EFI_SUCCESS;
}
