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

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_OUTPUT_STRING) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN CHAR16				*String
	);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_TEST_STRING) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN CHAR16				*String
	);

typedef
EFI_STATUS
(EFIAPI *EFI_QUERY_MODE) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN UINTN				ModeNumber,
	OUT UINTN				*Columns,
	OUT UINTN				*Rows
	)

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_SET_ATTRIBUTE) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN UINTN				Attribute
	);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_CLEAR_SCREEN) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_SET_CURSOR_POSITION) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN UINTN				Column,
	IN UINTN				Row
	);

typedef
EFI_STATUS
(EFIAPI *EFI_TEXT_ENABLE_CURSOR) (
	IN struct _SIMPLE_TEXT_OUTPUT_INTERFACE	*This,
	IN BOOLEAN				Enable
	);

typedef struct {
	INT32		MaxMode;
	// current settings
	INT32		Mode;
	INT32		Attribute;
	INT32		cursorColumn;
	INT32		CursorRow;
	INT32		CursorVisible;
} SIMPLE_TEXT_OUTPUT_MODE;


typedef struct _SIMPLE_TEXT_OUTPUT_INTERFACE {
	EFI_TEXT_RESET		Reset;

	EFI_TEXT_OUTPUT_STRING	OutputString;
	EFI_TEXT_TEST_STRING	TestString;

	EFI_TEXT_QUERY_MODE	QueryMode;
	EFI_TEXT_SET_ATTRIBUTE	SetAttribute;

	EFI_TEXT_CLEAR_SCREEN	ClearScreen;
	EFI_TEXT_SET_CURSOR_POSITION	SetCursorPosition;
	EFI_TEXT_ENABLE_CURSOR	EnableCursor;

	// Current mode
	SIMPLE_TEXT_OUTPUT_MODE	*Mode;
} SIMPLE_TEXT_OUTPUT_INTERFACE, EFI_SIMPLE_TEXT_OUT_PROTOCOL;

typedef struct {
	UINT16	year;
	UINT8	Month;
	UINT8	Day;
	UINT8	Hour;
	UINT8	Minute;
	UINT8	Second;
	UINT8	Pad1;
	UINT8	Nanosecond;
	UINT8	TimeZone; // -1440 to 1440 or 2047
	UINT8	Daylight;
	UINT8	Pad2;
} EFI_TIME;

typedef struct {
	UINT32		Resolution; // 1e-6 parts per million
	UINT32		Accuracy; //hertz
	BOOLEAN		SetsToZero;
} EFI_TIME_CAPABILITIES;

#define OPTIONAL

typedef
EFI_STATUS
(EFIAPI *EFI_GET_TIME) (
	OUT EFI_TIME			*Time,
	OUT EFI_TIME_CAPABILITIES	*Capbilities OPTIONAL
	);

typedef
EFI_STATUS
(EFIAPI *EFI_SET_TIME) (
	OUT EFI_TIME			*Time,
	OUT EFI_TIME_CAPABILITIES	*Capabilities OPTIONAL
	);

typedef
EFI_STATUS
(EFIAPI *EFI_GET_WAKEUP_TIME) (
	OUT BOOLEAN			*Enabled,
	OUT BOOLEAN			*Pending,
	OUT EFI_TIME			*Time,
	);

typedef
EFI_STATUS
(EFIAPI *EFI_SET_WAKEUP_TIME) (
	IN BOOLEAN			Enable,
	IN EFI_TIME			*Time OPTIONAL
	);

#define EFI_MEMORY_DESCRNumberOfPagesIPTIOR_VERSION	1
typedef UINT64		EFI_PHYSICAL_ADDRESS;
typedef UINT64		EFI_VIRTUAL_ADDRESS;

typedef struct {
	UINT32		Type;
	UINT32		Pad;
	EFI_PHISICAL_ADDRESS		PhysicalStart;
	EFI_VIRTUAL_ADDRESS		VirtualStart;
	UINT64		NumberOfPages;
	UINT64		Attribute;
} EFI_MEMORY_DESCRIPTOR;

typedef
EFI_STATUS
(EFIAPI *EFI_SET_VIRTUAL_ADDRESS_MAP) (
	IN UINTN			MemoryMapSize,
	IN UINTN			DescriptorSize,
	IN UINT32			DescriptorVersion,
	IN EFI_MEMORY_DESCRIPTOR	*VirtualMap
	);

typedef
EFI_STATUS
(EFIAPI *EFI_CONTENT_POINTER) (
	IN UINTN		DebugDisposition,
	IN OUT VOID		**Address
	);

typedef
EFI_STATUS
(EFIAPI *EFI_GET_VAIABLE) (
	IN CHAR16		*VarialeName,
	IN EFI_GUID		*VendorGuid,
	OUT UINT32		*Attributes OPTIONAL,
	IN OUT UINTN		*DataSize,
	OUT VOID		*Data,
	); // =================================================26.12.26

typedef struct {
	EFI_TABLE_HEADER	Hdr;
	
	// time services

	EFI_GET_TIME		GetTime;
	EFI_SET_TIME		SetTime;
	EFI_GET_WAKEUP_TIME	GetWakeupTime;
	EFI_SET_WAKEUP_TIME	SetWakeupTime;

	// Virtual memory services

	EFI_SET_VIRTUAL_ADDRESS_MAP	SetVirtualAddressMap;
	EFI_CONVERT_POINTER		ConvertPointer;

	// Variable serviers
	EFI_GET_VARIABLE		GetVariable; // ======26.12.26
	EFI_GET_NEXT_VARIABLE_NAME	GetNextVariableName;
	EFI_SET_VARIABLE		SetVariable;

typedef struct _EFI_SYSTEM_TABLE {
	EFI_TABLE_HEADER	Hdr;
	
	CHAR16			*FirmwareVendor;
	UINT32			FirmwareRevision;

	EFI_HANDLE		ConsoleInHandle;
	SIMPLE_INPUT_INTERFACE	*ConIn;

	EFI_HANDLE		ConsoleOutHandle;
	SIMPLE_TEXT_OUTPUT_INTERFACE	*ConOut;

	EFI_RUNTIME_SERVICES	*RuntimeServices; // todo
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
