#pragma once
#include "type/alias.hh"

struct LIST_ENTRY
{
    LIST_ENTRY* Flink;
    LIST_ENTRY* Blink;
};

struct UNICODE_STRING
{
    u16 Length;
    u16 MaximumLength;
    c16* Buffer;
};

struct LDR_DATA_TABLE_ENTRY
{
    LIST_ENTRY InLoadOrderLinks;
    LIST_ENTRY InMemoryOrderLinks;
    LIST_ENTRY InInitializationOrderLinks;
    void*  DllBase;
    void*  EntryPoint;
    u32  SizeOfImage;
    UNICODE_STRING FullDllName;
    UNICODE_STRING BaseDllName;
};

struct PEB_LDR_DATA
{
    u32 Length;
    u32 Initialized;
    void* SsHandle;
    LIST_ENTRY InLoadOrderModuleList;
};

struct IMAGE_DOS_HEADER
{
    u16 e_magic;
    u16 pad1[29];
    i32 e_lfanew;
};

struct IMAGE_DATA_DIRECTORY
{
    u32 VirtualAddress;
    u32 Size;
};

struct IMAGE_OPTIONAL_HEADER64
{
    u16 pad0;
    u08 pad1[110];
    IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_FILE_HEADER
{
    u16 pad0;
    u16 pad1;
    u32 pad2;
    u32 pad3;
    u32 pad4;
    u16 pad5;
    u16 pad6;
};

struct IMAGE_NT_HEADERS64
{
    u32 Signature;
    IMAGE_FILE_HEADER FileHeader;
    IMAGE_OPTIONAL_HEADER64 OptionalHeader;
};

struct IMAGE_EXPORT_DIRECTORY
{
    u32 Characteristics;
    u32 TimeDateStamp;
    u16 MajorVersion;
    u16 MinorVersion;
    u32 Name;
    u32 Base;
    u32 NumberOfFunctions;
    u32 NumberOfNames;
    u32 AddressOfFunctions;
    u32 AddressOfNames;
    u32 AddressOfNameOrdinals;
};

using NTSTATUS = long;
using PVOID = void *;
using ULONG = unsigned long;
using boolean = unsigned char;
using BOOLEAN = boolean;
union _LARGE_INTEGER;
using LARGE_INTEGER = union _LARGE_INTEGER;
using PLARGE_INTEGER = LARGE_INTEGER *;
struct _UNICODE_STRING;
using PCUNICODE_STRING = const UNICODE_STRING *;
using WCHAR = wchar_t;
using PWSTR = WCHAR *;
using USHORT = unsigned short;
using PUSHORT = USHORT *;
struct _GUID;
using GUID = struct _GUID;
using PCGUID = const GUID *;
using PULONG = ULONG *;
struct _BOOT_ENTRY;
using PBOOT_ENTRY = struct _BOOT_ENTRY *;
struct _BOOT_OPTIONS;
using PBOOT_OPTIONS = struct _BOOT_OPTIONS *;
struct _FILE_PATH;
using PFILE_PATH = struct _FILE_PATH *;
struct _EFI_DRIVER_ENTRY;
using PEFI_DRIVER_ENTRY = struct _EFI_DRIVER_ENTRY *;
enum _FILTER_BOOT_OPTION_OPERATION { };
using FILTER_BOOT_OPTION_OPERATION = enum _FILTER_BOOT_OPTION_OPERATION;
using HANDLE = void *;
using PHANDLE = HANDLE *;
using DWORD = unsigned long;
using ACCESS_MASK = DWORD;
struct _OBJECT_ATTRIBUTES;
using POBJECT_ATTRIBUTES = struct _OBJECT_ATTRIBUTES *;
enum _EVENT_TYPE { };
using EVENT_TYPE = enum _EVENT_TYPE;
using LONG = long;
using PLONG = LONG *;
struct _RTL_SRWLOCK;
using PRTL_SRWLOCK = struct _RTL_SRWLOCK *;
enum _EVENT_INFORMATION_CLASS { };
using EVENT_INFORMATION_CLASS = enum _EVENT_INFORMATION_CLASS;
struct OBJECT_ATTRIBUTES
{
    u32  Length;
    void*  RootDirectory;
    UNICODE_STRING* ObjectName;
    u32  Attributes;
    void*  SecurityDescriptor;
    void*  SecurityQualityOfService;
};
using PCOBJECT_ATTRIBUTES = const OBJECT_ATTRIBUTES *;
enum _MUTANT_INFORMATION_CLASS { };
using MUTANT_INFORMATION_CLASS = enum _MUTANT_INFORMATION_CLASS;
enum _SEMAPHORE_INFORMATION_CLASS { };
using SEMAPHORE_INFORMATION_CLASS = enum _SEMAPHORE_INFORMATION_CLASS;
enum _TIMER_TYPE { };
using TIMER_TYPE = enum _TIMER_TYPE;
using PTIMER_APC_ROUTINE = void (*)(void *, unsigned long, long);
using PBOOLEAN = BOOLEAN *;
enum _TIMER_SET_INFORMATION_CLASS { };
using TIMER_SET_INFORMATION_CLASS = enum _TIMER_SET_INFORMATION_CLASS;
enum _TIMER_INFORMATION_CLASS { };
using TIMER_INFORMATION_CLASS = enum _TIMER_INFORMATION_CLASS;
struct _T2_SET_PARAMETERS_V0;
using PT2_SET_PARAMETERS = struct _T2_SET_PARAMETERS_V0 *;
using PT2_CANCEL_PARAMETERS = PVOID;
using ULONG_PTR = unsigned long long;
using SIZE_T = ULONG_PTR;
enum _KPROFILE_SOURCE { };
using KPROFILE_SOURCE = enum _KPROFILE_SOURCE;
using KAFFINITY = ULONG_PTR;
struct _GROUP_AFFINITY;
using PGROUP_AFFINITY = struct _GROUP_AFFINITY *;
struct _WNF_STATE_NAME;
using PWNF_STATE_NAME = struct _WNF_STATE_NAME *;
enum _WNF_STATE_NAME_LIFETIME { };
using WNF_STATE_NAME_LIFETIME = enum _WNF_STATE_NAME_LIFETIME;
enum _WNF_DATA_SCOPE { };
using WNF_DATA_SCOPE = enum _WNF_DATA_SCOPE;
struct _WNF_TYPE_ID;
using WNF_TYPE_ID = struct _WNF_TYPE_ID;
using PCWNF_TYPE_ID = const WNF_TYPE_ID *;
using PSECURITY_DESCRIPTOR = PVOID;
using WNF_STATE_NAME = struct _WNF_STATE_NAME;
using PCWNF_STATE_NAME = const WNF_STATE_NAME *;
struct _SID;
using SID = struct _SID;
using PCSID = const SID *;
using WNF_CHANGE_STAMP = ULONG;
using LOGICAL = ULONG;
using PWNF_CHANGE_STAMP = ULONG *;
enum _WNF_STATE_NAME_INFORMATION { };
using WNF_STATE_NAME_INFORMATION = enum _WNF_STATE_NAME_INFORMATION;
using PULONG64 = unsigned long long *;
using ULONG64 = unsigned long long;
struct _WNF_DELIVERY_DESCRIPTOR;
using PWNF_DELIVERY_DESCRIPTOR = struct _WNF_DELIVERY_DESCRIPTOR *;
enum _WORKERFACTORYINFOCLASS { };
using WORKERFACTORYINFOCLASS = enum _WORKERFACTORYINFOCLASS;
struct _FILE_IO_COMPLETION_INFORMATION;
using PFILE_IO_COMPLETION_INFORMATION = struct _FILE_IO_COMPLETION_INFORMATION *;
struct _LUID;
using PLUID = struct _LUID *;
using CHAR = char;
using PCHAR = CHAR *;
typedef i64 LONGLONG;
typedef u64 ULONGLONG;
typedef union _LARGE_INTEGER {
    struct {
    DWORD LowPart;
    LONG HighPart;
    } DUMMYSTRUCTNAME;
    struct {
    DWORD LowPart;
    LONG HighPart;
    } u;
    LONGLONG QuadPart;
} LARGE_INTEGER;
typedef union _ULARGE_INTEGER {
    struct {
    DWORD LowPart;
    DWORD HighPart;
    } DUMMYSTRUCTNAME;
    struct {
    DWORD LowPart;
    DWORD HighPart;
    } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER;
using PULARGE_INTEGER = ULARGE_INTEGER *;
enum _SYSTEM_INFORMATION_CLASS { };
using SYSTEM_INFORMATION_CLASS = enum _SYSTEM_INFORMATION_CLASS;
enum _SYSDBG_COMMAND { };
using SYSDBG_COMMAND = enum _SYSDBG_COMMAND;
using ULONGLONG = unsigned long long;
using PDWORD = DWORD *;
using PLCID = PDWORD;
using LCID = DWORD;
using WORD = unsigned short;
using LANGID = WORD;
using PCWSTR = const WCHAR *;
using PRTL_ATOM = USHORT *;
using RTL_ATOM = USHORT;
enum _ATOM_INFORMATION_CLASS { };
using ATOM_INFORMATION_CLASS = enum _ATOM_INFORMATION_CLASS;
enum _SHUTDOWN_ACTION { };
using SHUTDOWN_ACTION = enum _SHUTDOWN_ACTION;
enum _HOT_PATCH_INFORMATION_CLASS { };
using HOT_PATCH_INFORMATION_CLASS = enum _HOT_PATCH_INFORMATION_CLASS;
using PSIZE_T = ULONG_PTR *;
struct MEM_EXTENDED_PARAMETER;
using PMEM_EXTENDED_PARAMETER = struct MEM_EXTENDED_PARAMETER *;
using PULONGLONG = ULONGLONG *;
enum _MEMORY_INFORMATION_CLASS { };
using MEMORY_INFORMATION_CLASS = enum _MEMORY_INFORMATION_CLASS;
struct _IO_STATUS_BLOCK;
using PIO_STATUS_BLOCK = struct _IO_STATUS_BLOCK *;
enum _VIRTUAL_MEMORY_INFORMATION_CLASS { };
using VIRTUAL_MEMORY_INFORMATION_CLASS = enum _VIRTUAL_MEMORY_INFORMATION_CLASS;
struct _MEMORY_RANGE_ENTRY;
using PMEMORY_RANGE_ENTRY = struct _MEMORY_RANGE_ENTRY *;
enum _SECTION_INHERIT { };
using SECTION_INHERIT = enum _SECTION_INHERIT;
enum _SECTION_INFORMATION_CLASS { };
using SECTION_INFORMATION_CLASS = enum _SECTION_INFORMATION_CLASS;
enum _PARTITION_INFORMATION_CLASS { };
using PARTITION_INFORMATION_CLASS = enum _PARTITION_INFORMATION_CLASS;
using PULONG_PTR = unsigned long long *;
using LPVOID = void *;
using PENCLAVE_ROUTINE = void * (*)(void *);
enum _OBJECT_INFORMATION_CLASS { };
using OBJECT_INFORMATION_CLASS = enum _OBJECT_INFORMATION_CLASS;
enum _WAIT_TYPE { };
using WAIT_TYPE = enum _WAIT_TYPE;
using SECURITY_INFORMATION = DWORD;
struct _OBJECT_BOUNDARY_DESCRIPTOR;
using POBJECT_BOUNDARY_DESCRIPTOR = struct _OBJECT_BOUNDARY_DESCRIPTOR *;
using PUNICODE_STRING = struct _UNICODE_STRING *;
enum _SYMBOLIC_LINK_INFO_CLASS { };
using SYMBOLIC_LINK_INFO_CLASS = enum _SYMBOLIC_LINK_INFO_CLASS;
struct _CLIENT_ID;
using PCLIENT_ID = struct _CLIENT_ID *;
enum _PROCESSINFOCLASS { };
using PROCESSINFOCLASS = enum _PROCESSINFOCLASS;
enum _PROCESS_STATE_CHANGE_TYPE { };
using PROCESS_STATE_CHANGE_TYPE = enum _PROCESS_STATE_CHANGE_TYPE;
enum _THREAD_STATE_CHANGE_TYPE { };
using THREAD_STATE_CHANGE_TYPE = enum _THREAD_STATE_CHANGE_TYPE;
struct _CONTEXT;
using PCONTEXT = struct _CONTEXT *;
struct _INITIAL_TEB;
using PINITIAL_TEB = struct _INITIAL_TEB *;
struct _PROCESSOR_NUMBER;
using PPROCESSOR_NUMBER = struct _PROCESSOR_NUMBER *;
enum _THREADINFOCLASS { };
using THREADINFOCLASS = enum _THREADINFOCLASS;
struct _PS_ALERT_THREAD_EXTENDED_PARAMETER;
using PPS_ALERT_THREAD_EXTENDED_PARAMETER = struct _PS_ALERT_THREAD_EXTENDED_PARAMETER *;
struct _SECURITY_QUALITY_OF_SERVICE;
using PSECURITY_QUALITY_OF_SERVICE = struct _SECURITY_QUALITY_OF_SERVICE *;
using PPS_APC_ROUTINE = void (*)(void *, void *, void *);
struct _PS_CREATE_INFO;
using PPS_CREATE_INFO = struct _PS_CREATE_INFO *;
struct _PS_ATTRIBUTE_LIST;
using PPS_ATTRIBUTE_LIST = struct _PS_ATTRIBUTE_LIST *;
using PUSER_THREAD_START_ROUTINE = long (*)(void *);
struct _JOB_SET_ARRAY;
using PJOB_SET_ARRAY = struct _JOB_SET_ARRAY *;
enum _MEMORY_RESERVE_TYPE { };
using MEMORY_RESERVE_TYPE = enum _MEMORY_RESERVE_TYPE;
struct _NTPSS_MEMORY_BULK_INFORMATION;
using PNTPSS_MEMORY_BULK_INFORMATION = struct _NTPSS_MEMORY_BULK_INFORMATION *;
enum _DEBUGOBJECTINFOCLASS { };
using DEBUGOBJECTINFOCLASS = enum _DEBUGOBJECTINFOCLASS;
struct _DBGUI_WAIT_STATE_CHANGE;
using PDBGUI_WAIT_STATE_CHANGE = struct _DBGUI_WAIT_STATE_CHANGE *;
enum _FILE_INFORMATION_CLASS {
    FileDirectoryInformation = 1,
    FileFullDirectoryInformation = 2,
    FileBothDirectoryInformation = 3,
    FileBasicInformation = 4,
    FileStandardInformation = 5,
    FileInternalInformation = 6,
    FileEaInformation = 7,
    FileAccessInformation = 8,
    FileNameInformation = 9,
    FileRenameInformation = 10,
    FileLinkInformation = 11,
    FileNamesInformation = 12,
    FileDispositionInformation = 13,
    FilePositionInformation = 14,
    FileFullEaInformation = 15,
    FileModeInformation = 16,
    FileAlignmentInformation = 17,
    FileAllInformation = 18,
    FileAllocationInformation = 19,
    FileEndOfFileInformation = 20,
    FileAlternateNameInformation = 21,
    FileStreamInformation = 22,
    FilePipeInformation = 23,
    FilePipeLocalInformation = 24,
    FilePipeRemoteInformation = 25,
    FileMailslotQueryInformation = 26,
    FileMailslotSetInformation = 27,
    FileCompressionInformation = 28,
    FileObjectIdInformation = 29,
    FileCompletionInformation = 30,
    FileMoveClusterInformation = 31,
    FileQuotaInformation = 32,
    FileReparsePointInformation = 33,
    FileNetworkOpenInformation = 34,
    FileAttributeTagInformation = 35,
    FileTrackingInformation = 36,
    FileIdBothDirectoryInformation = 37,
    FileIdFullDirectoryInformation = 38,
    FileValidDataLengthInformation = 39,
    FileShortNameInformation = 40,
    FileIoCompletionNotificationInformation = 41,
    FileIoStatusBlockRangeInformation = 42,
    FileIoPriorityHintInformation = 43,
    FileSfioReserveInformation = 44,
    FileSfioVolumeInformation = 45,
    FileHardLinkInformation = 46,
    FileProcessIdsUsingFileInformation = 47,
    FileNormalizedNameInformation = 48,
    FileNetworkPhysicalNameInformation = 49,
    FileIdGlobalTxDirectoryInformation = 50,
    FileIsRemoteDeviceInformation = 51,
    FileUnusedInformation = 52,
    FileNumaNodeInformation = 53,
    FileStandardLinkInformation = 54,
    FileRemoteProtocolInformation = 55,
    FileRenameInformationBypassAccessCheck = 56,
    FileLinkInformationBypassAccessCheck = 57,
    FileVolumeNameInformation = 58,
    FileIdInformation = 59,
    FileIdExtdDirectoryInformation = 60,
    FileReplaceCompletionInformation = 61,
    FileHardLinkFullIdInformation = 62,
    FileIdExtdBothDirectoryInformation = 63,
    FileDispositionInformationEx = 64,
    FileRenameInformationEx = 65,
    FileRenameInformationExBypassAccessCheck = 66,
    FileDesiredStorageClassInformation = 67,
    FileStatInformation = 68,
    FileMemoryPartitionInformation = 69,
    FileStatLxInformation = 70,
    FileCaseSensitiveInformation = 71,
    FileLinkInformationEx = 72,
    FileLinkInformationExBypassAccessCheck = 73,
    FileStorageReserveIdInformation = 74,
    FileCaseSensitiveInformationForceAccessCheck = 75,
    FileKnownFolderInformation = 76,
    FileStatBasicInformation = 77,
    FileId64ExtdDirectoryInformation = 78,
    FileId64ExtdBothDirectoryInformation = 79,
    FileIdAllExtdDirectoryInformation = 80,
    FileIdAllExtdBothDirectoryInformation = 81,
    FileStreamReservationInformation,
    FileMupProviderInfo,
    FileMaximumInformation
};
using FILE_INFORMATION_CLASS = enum _FILE_INFORMATION_CLASS;
using PIO_APC_ROUTINE = void (*)(void *, _IO_STATUS_BLOCK *, unsigned long);
using PSID = PVOID;
enum _FSINFOCLASS { };
using FSINFOCLASS = enum _FSINFOCLASS;
union _FILE_SEGMENT_ELEMENT;
using PFILE_SEGMENT_ELEMENT = union _FILE_SEGMENT_ELEMENT *;
typedef struct _FILETIME
{
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME, * PFILETIME, * LPFILETIME;
struct FILE_BASIC_INFORMATION
{
    FILETIME CreationTime;
    FILETIME LastAccessTime;
    FILETIME LastWriteTime;
    FILETIME ChangeTime;
    u32 FileAttributes;
};
using PFILE_BASIC_INFORMATION = struct FILE_BASIC_INFORMATION *;
typedef unsigned char BYTE;
typedef struct _FILE_ID_128 {
    BYTE Identifier[16];
} FILE_ID_128, * PFILE_ID_128;
struct FILE_STAT_BASIC_INFORMATION {
    LARGE_INTEGER FileId;
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER LastWriteTime;
    LARGE_INTEGER ChangeTime;
    LARGE_INTEGER AllocationSize;
    LARGE_INTEGER EndOfFile;
    ULONG  FileAttributes;
    ULONG  ReparseTag;
    ULONG  NumberOfLinks;
    ULONG  DeviceType;
    ULONG  DeviceCharacteristics;
    ULONG  Reserved;
    LARGE_INTEGER VolumeSerialNumber;
    FILE_ID_128 FileId128;
};
using PFILE_STAT_BASIC_INFORMATION = struct FILE_STAT_BASIC_INFORMATION *;
struct _FILE_NETWORK_OPEN_INFORMATION;
using PFILE_NETWORK_OPEN_INFORMATION = struct _FILE_NETWORK_OPEN_INFORMATION *;
enum _DIRECTORY_NOTIFY_INFORMATION_CLASS { };
using DIRECTORY_NOTIFY_INFORMATION_CLASS = enum _DIRECTORY_NOTIFY_INFORMATION_CLASS;
enum _IO_COMPLETION_INFORMATION_CLASS { };
using IO_COMPLETION_INFORMATION_CLASS = enum _IO_COMPLETION_INFORMATION_CLASS;
struct _PORT_VIEW;
using PPORT_VIEW = struct _PORT_VIEW *;
struct _REMOTE_PORT_VIEW;
using PREMOTE_PORT_VIEW = struct _REMOTE_PORT_VIEW *;
struct _PORT_MESSAGE;
using PPORT_MESSAGE = struct _PORT_MESSAGE *;
enum _PORT_INFORMATION_CLASS { };
using PORT_INFORMATION_CLASS = enum _PORT_INFORMATION_CLASS;
struct _ALPC_PORT_ATTRIBUTES;
using PALPC_PORT_ATTRIBUTES = struct _ALPC_PORT_ATTRIBUTES *;
enum _ALPC_PORT_INFORMATION_CLASS { };
using ALPC_PORT_INFORMATION_CLASS = enum _ALPC_PORT_INFORMATION_CLASS;
using PALPC_HANDLE = HANDLE *;
using ALPC_HANDLE = HANDLE;
struct _ALPC_DATA_VIEW_ATTR;
using PALPC_DATA_VIEW_ATTR = struct _ALPC_DATA_VIEW_ATTR *;
struct _ALPC_SECURITY_ATTR;
using PALPC_SECURITY_ATTR = struct _ALPC_SECURITY_ATTR *;
enum _ALPC_MESSAGE_INFORMATION_CLASS { };
using ALPC_MESSAGE_INFORMATION_CLASS = enum _ALPC_MESSAGE_INFORMATION_CLASS;
struct _ALPC_MESSAGE_ATTRIBUTES;
using PALPC_MESSAGE_ATTRIBUTES = struct _ALPC_MESSAGE_ATTRIBUTES *;
struct _ALPC_CONTEXT_ATTR;
using PALPC_CONTEXT_ATTR = struct _ALPC_CONTEXT_ATTR *;
enum _AHC_SERVICE_CLASS { };
using AHC_SERVICE_CLASS = enum _AHC_SERVICE_CLASS;
enum _VDMSERVICECLASS { };
using VDMSERVICECLASS = enum _VDMSERVICECLASS;
enum _IO_SESSION_EVENT { };
using IO_SESSION_EVENT = enum _IO_SESSION_EVENT;
enum _IO_SESSION_STATE { };
using IO_SESSION_STATE = enum _IO_SESSION_STATE;
enum _SECURE_SETTING_VALUE_TYPE { };
using SECURE_SETTING_VALUE_TYPE = enum _SECURE_SETTING_VALUE_TYPE;
using LPCGUID = const GUID *;
enum _PLUGPLAY_CONTROL_CLASS { };
using PLUGPLAY_CONTROL_CLASS = enum _PLUGPLAY_CONTROL_CLASS;
using EXECUTION_STATE = DWORD;
enum POWER_ACTION { };
using POWER_ACTION = enum POWER_ACTION;
enum _SYSTEM_POWER_STATE { };
using SYSTEM_POWER_STATE = enum _SYSTEM_POWER_STATE;
enum _DEVICE_POWER_STATE { };
using PDEVICE_POWER_STATE = enum _DEVICE_POWER_STATE *;
enum _KEY_INFORMATION_CLASS { };
using KEY_INFORMATION_CLASS = enum _KEY_INFORMATION_CLASS;
enum _KEY_SET_INFORMATION_CLASS { };
using KEY_SET_INFORMATION_CLASS = enum _KEY_SET_INFORMATION_CLASS;
enum _KEY_VALUE_INFORMATION_CLASS { };
using KEY_VALUE_INFORMATION_CLASS = enum _KEY_VALUE_INFORMATION_CLASS;
struct _KEY_VALUE_ENTRY;
using PKEY_VALUE_ENTRY = struct _KEY_VALUE_ENTRY *;
struct _CM_EXTENDED_PARAMETER;
using PCM_EXTENDED_PARAMETER = struct _CM_EXTENDED_PARAMETER *;
enum _TOKEN_TYPE { };
using TOKEN_TYPE = enum _TOKEN_TYPE;
struct _TOKEN_USER;
using PTOKEN_USER = struct _TOKEN_USER *;
struct _TOKEN_GROUPS;
using PTOKEN_GROUPS = struct _TOKEN_GROUPS *;
struct _TOKEN_PRIVILEGES;
using PTOKEN_PRIVILEGES = struct _TOKEN_PRIVILEGES *;
struct _TOKEN_OWNER;
using PTOKEN_OWNER = struct _TOKEN_OWNER *;
struct _TOKEN_PRIMARY_GROUP;
using PTOKEN_PRIMARY_GROUP = struct _TOKEN_PRIMARY_GROUP *;
struct _TOKEN_DEFAULT_DACL;
using PTOKEN_DEFAULT_DACL = struct _TOKEN_DEFAULT_DACL *;
struct _TOKEN_SOURCE;
using PTOKEN_SOURCE = struct _TOKEN_SOURCE *;
struct _SID_AND_ATTRIBUTES;
using PSID_AND_ATTRIBUTES = struct _SID_AND_ATTRIBUTES *;
struct _TOKEN_SECURITY_ATTRIBUTES_INFORMATION;
using PTOKEN_SECURITY_ATTRIBUTES_INFORMATION = struct _TOKEN_SECURITY_ATTRIBUTES_INFORMATION *;
struct _TOKEN_MANDATORY_POLICY;
using PTOKEN_MANDATORY_POLICY = struct _TOKEN_MANDATORY_POLICY *;
typedef enum _TOKEN_INFORMATION_CLASS {
    TokenUser = 1,
    TokenGroups,
    TokenPrivileges,
    TokenOwner,
    TokenPrimaryGroup,
    TokenDefaultDacl,
    TokenSource,
    TokenType,
    TokenImpersonationLevel,
    TokenStatistics,
    TokenRestrictedSids,
    TokenSessionId,
    TokenGroupsAndPrivileges,
    TokenSessionReference,
    TokenSandBoxInert,
    TokenAuditPolicy,
    TokenOrigin,
    TokenElevationType,
    TokenLinkedToken,
    TokenElevation,
    TokenHasRestrictions,
    TokenAccessInformation,
    TokenVirtualizationAllowed,
    TokenVirtualizationEnabled,
    TokenIntegrityLevel,
    TokenUIAccess,
    TokenMandatoryPolicy,
    TokenLogonSid,
    TokenIsAppContainer,
    TokenCapabilities,
    TokenAppContainerSid,
    TokenAppContainerNumber,
    TokenUserClaimAttributes,
    TokenDeviceClaimAttributes,
    TokenRestrictedUserClaimAttributes,
    TokenRestrictedDeviceClaimAttributes,
    TokenDeviceGroups,
    TokenRestrictedDeviceGroups,
    TokenSecurityAttributes,
    TokenIsRestricted,
    TokenProcessTrustLevel,
    TokenPrivateNameSpace,
    TokenSingletonAttributes,
    TokenBnoIsolation,
    TokenChildProcessFlags,
    TokenIsLessPrivilegedAppContainer,
    TokenIsSandboxed,
    TokenIsAppSilo,
    TokenLoggingInformation,
    TokenLearningMode,
    TokenIsSystemManagedAdmin,
    TokenIsInstaller,
    TokenHasTamperProtection,
    TokenAppIdentitySid,
    TokenAppInstanceSid,
    TokenAppSuiteSid,
    TokenEntitlements,
    TokenAgentId,
    MaxTokenInfoClass // MaxTokenInfoClass should always be the last enum
} TOKEN_INFORMATION_CLASS, *PTOKEN_INFORMATION_CLASS;
struct _PRIVILEGE_SET;
using PPRIVILEGE_SET = struct _PRIVILEGE_SET *;
struct _GENERIC_MAPPING;
using GENERIC_MAPPING = struct _GENERIC_MAPPING;
using PGENERIC_MAPPING = GENERIC_MAPPING *;
using PACCESS_MASK = ACCESS_MASK *;
using PNTSTATUS = NTSTATUS *;
struct _OBJECT_TYPE_LIST;
using POBJECT_TYPE_LIST = struct _OBJECT_TYPE_LIST *;
using BYTE = unsigned char;
using PSE_SIGNING_LEVEL = BYTE *;
using UCHAR = unsigned char;
using PUCHAR = UCHAR *;
using SE_SIGNING_LEVEL = BYTE;
struct _SE_SET_FILE_CACHE_INFORMATION;
using SE_SET_FILE_CACHE_INFORMATION = struct _SE_SET_FILE_CACHE_INFORMATION;
enum _AUDIT_EVENT_TYPE { };
using AUDIT_EVENT_TYPE = enum _AUDIT_EVENT_TYPE;
using LPGUID = GUID *;
enum _TRANSACTIONMANAGER_INFORMATION_CLASS { };
using TRANSACTIONMANAGER_INFORMATION_CLASS = enum _TRANSACTIONMANAGER_INFORMATION_CLASS;
enum _KTMOBJECT_TYPE { };
using KTMOBJECT_TYPE = enum _KTMOBJECT_TYPE;
struct _KTMOBJECT_CURSOR;
using PKTMOBJECT_CURSOR = struct _KTMOBJECT_CURSOR *;
enum _TRANSACTION_INFORMATION_CLASS { };
using TRANSACTION_INFORMATION_CLASS = enum _TRANSACTION_INFORMATION_CLASS;
using NOTIFICATION_MASK = ULONG;
enum _ENLISTMENT_INFORMATION_CLASS { };
using ENLISTMENT_INFORMATION_CLASS = enum _ENLISTMENT_INFORMATION_CLASS;
struct _TRANSACTION_NOTIFICATION;
using PTRANSACTION_NOTIFICATION = struct _TRANSACTION_NOTIFICATION *;
enum _RESOURCEMANAGER_INFORMATION_CLASS { };
using RESOURCEMANAGER_INFORMATION_CLASS = enum _RESOURCEMANAGER_INFORMATION_CLASS;
using PCRM_PROTOCOL_ID = GUID *;
using BOOL = int;
struct HDC__;
using HDC = struct HDC__ *;
struct HWND__;
using HWND = struct HWND__ *;
struct tagPAINTSTRUCT;
using LPPAINTSTRUCT = struct tagPAINTSTRUCT *;
struct HWINSTA__;
using HWINSTA = struct HWINSTA__ *;
struct tagPOINT {
    LONG x;
    LONG y;
};
using POINT = struct tagPOINT;
struct tagSIZE;
using SIZE = struct tagSIZE;
struct tagRECT;
using RECT = struct tagRECT;
enum _CONSOLECONTROL { };
using CONSOLECONTROL = enum _CONSOLECONTROL;
struct HICON__;
using HICON = struct HICON__ *;
struct _ICONINFO;
using ICONINFO = struct _ICONINFO;
using PICONINFO = ICONINFO *;
using HGDIOBJ = void *;
struct _PROCESS_UICONTEXT_INFORMATION;
using PPROCESS_UICONTEXT_INFORMATION = struct _PROCESS_UICONTEXT_INFORMATION *;
using LPWSTR = WCHAR *;
enum _WINDOWINFOCLASS { };
using WINDOWINFOCLASS = enum _WINDOWINFOCLASS;
enum _USERTHREADINFOCLASS { };
using USERTHREADINFOCLASS = enum _USERTHREADINFOCLASS;
struct _USER_PROCESS_CAP_ENTRY;
using USER_PROCESS_CAP_ENTRY = struct _USER_PROCESS_CAP_ENTRY;
struct tagWINDOWPLACEMENT;
using WINDOWPLACEMENT = struct tagWINDOWPLACEMENT;
struct HDESK__;
using HDESK = struct HDESK__ *;
struct HACCEL__;
using HACCEL = struct HACCEL__ *;
struct tagACCEL;
using LPACCEL = struct tagACCEL *;
struct HMENU__;
using HMENU = struct HMENU__ *;
using HCURSOR = HICON;
using PAINTSTRUCT = struct tagPAINTSTRUCT;
using LPCRECT = const RECT *;
struct HMONITOR__;
using HMONITOR = struct HMONITOR__ *;
using LPRECT = struct tagRECT *;
using LONG_PTR = long long;
using LPARAM = LONG_PTR;
using MONITORENUMPROC = int (*)(HMONITOR__ *, HDC__ *, tagRECT *, long long);
struct HRGN__;
using HRGN = struct HRGN__ *;
struct FLASHWINFO;
using PFLASHWINFO = struct FLASHWINFO *;
using LPPOINT = struct tagPOINT *;
struct tagCOMBOBOXINFO;
using PCOMBOBOXINFO = struct tagCOMBOBOXINFO *;
struct tagINPUT_MESSAGE_SOURCE;
using INPUT_MESSAGE_SOURCE = struct tagINPUT_MESSAGE_SOURCE;
struct tagCURSORINFO;
using PCURSORINFO = struct tagCURSORINFO *;
enum ORIENTATION_PREFERENCE { };
using ORIENTATION_PREFERENCE = enum ORIENTATION_PREFERENCE;
struct tagGUITHREADINFO;
using PGUITHREADINFO = struct tagGUITHREADINFO *;
using COLORREF = DWORD;
using PBYTE = BYTE *;
struct tagMENUBARINFO;
using PMENUBARINFO = struct tagMENUBARINFO *;
using PRECT = struct tagRECT *;
struct tagMOUSEMOVEPOINT;
using LPMOUSEMOVEPOINT = struct tagMOUSEMOVEPOINT *;
struct HRAWINPUT__;
using HRAWINPUT = struct HRAWINPUT__ *;
struct tagRAWINPUTDEVICELIST;
using PRAWINPUTDEVICELIST = struct tagRAWINPUTDEVICELIST *;
struct tagRAWINPUTDEVICE;
using PRAWINPUTDEVICE = struct tagRAWINPUTDEVICE *;
struct tagTITLEBARINFO;
using PTITLEBARINFO = struct tagTITLEBARINFO *;
using PWINDOWPLACEMENT = WINDOWPLACEMENT *;
struct tagMSG;
using PMSG = struct tagMSG *;
struct tagINPUT;
using LPINPUT = struct tagINPUT *;
using UINT = unsigned int;
using UINT_PTR = unsigned long long;
using TIMERPROC = void (*)(HWND__ *, unsigned int, unsigned long long, unsigned long);
struct tagTRACKMOUSEEVENT;
using LPTRACKMOUSEEVENT = struct tagTRACKMOUSEEVENT *;
struct tagTPMPARAMS;
using TPMPARAMS = struct tagTPMPARAMS;
using LPTPMPARAMS = TPMPARAMS *;
struct HWINEVENTHOOK__;
using HWINEVENTHOOK = struct HWINEVENTHOOK__ *;
using HDWP = HANDLE;
struct tagWSINFO;
using PWSINFO = struct tagWSINFO *;
struct _DOCONNECTDATA;
struct CACHE_STATISTICS;
struct _DONOTIFYDATA;
using LRESULT = LONG_PTR;
using PPOINT = struct tagPOINT *;
using PFNW32ET = void (*)();
using WPARAM = UINT_PTR;
using HOOKPROC = long long (*)(int, unsigned long long, long long);
enum _ETWTRACECONTROLCODE { };
using ETWTRACECONTROLCODE = enum _ETWTRACECONTROLCODE;
struct _EXCEPTION_RECORD;
using EXCEPTION_RECORD = struct _EXCEPTION_RECORD;
using PEXCEPTION_RECORD = EXCEPTION_RECORD *;
struct _DOCONNECTDATA;
struct CACHE_STATISTICS;
struct _DONOTIFYDATA;

typedef struct _CURDIR
{
    UNICODE_STRING DosPath;
    HANDLE Handle;
} CURDIR, * PCURDIR;

typedef struct _STRING
{
    USHORT Length;
    USHORT MaximumLength;
    PCHAR Buffer;
} STRING, * PSTRING, ANSI_STRING, * PANSI_STRING, OEM_STRING, * POEM_STRING;

typedef struct _RTL_DRIVE_LETTER_CURDIR
{
    USHORT Flags;
    USHORT Length;
    ULONG TimeStamp;
    STRING DosPath;
} RTL_DRIVE_LETTER_CURDIR, * PRTL_DRIVE_LETTER_CURDIR;

#define RTL_MAX_DRIVE_LETTERS 32
typedef struct _RTL_USER_PROCESS_PARAMETERS
{
    ULONG MaximumLength;
    ULONG Length;

    ULONG Flags; // RTL_USER_PROC_FLAGS
    ULONG DebugFlags; // RTL_USER_DEBUG_FLAGS

    HANDLE ConsoleHandle;
    ULONG ConsoleFlags; // RTL_USER_PROC_CONSOLE_FLAGS
    HANDLE StandardInput;
    HANDLE StandardOutput;
    HANDLE StandardError;

    CURDIR CurrentDirectory;
    UNICODE_STRING DllPath;
    UNICODE_STRING ImagePathName;
    UNICODE_STRING CommandLine;
    PVOID Environment;

    ULONG StartingX;
    ULONG StartingY;
    ULONG CountX;
    ULONG CountY;
    ULONG CountCharsX;
    ULONG CountCharsY;
    ULONG FillAttribute;

    ULONG WindowFlags; // RTL_USER_PROC_WINDOW_FLAGS
    ULONG ShowWindowFlags;
    UNICODE_STRING WindowTitle;
    UNICODE_STRING DesktopInfo;
    UNICODE_STRING ShellInfo;
    UNICODE_STRING RuntimeData;
    RTL_DRIVE_LETTER_CURDIR CurrentDirectories[RTL_MAX_DRIVE_LETTERS];

    ULONG_PTR EnvironmentSize;
    ULONG_PTR EnvironmentVersion;

    PVOID PackageDependencyData;
    ULONG ProcessGroupId;
    ULONG LoaderThreads; // THRESHOLD
    UNICODE_STRING RedirectionDllName; // REDSTONE5
    UNICODE_STRING HeapPartitionName; // 19H1
    PULONGLONG DefaultThreadpoolCpuSetMasks;
    ULONG DefaultThreadpoolCpuSetMaskCount;
    ULONG DefaultThreadpoolThreadMaximum; // 20H1
    ULONG HeapMemoryTypeMask; // WIN11 22H2
    PVOID AttributeList;
} RTL_USER_PROCESS_PARAMETERS, * PRTL_USER_PROCESS_PARAMETERS;
struct PEB
{
    unsigned char Reserved1[2];
    unsigned char BeingDebugged;
    unsigned char Reserved2[21];
    PEB_LDR_DATA* Ldr;
    PRTL_USER_PROCESS_PARAMETERS ProcessParameters;
    unsigned char Reserved3[520];
    void* PostProcessInitRoutine;
    unsigned char Reserved4[136];
    unsigned long SessionId;
};

typedef struct _IO_STATUS_BLOCK {
    union {
    NTSTATUS Status;
    void * Pointer;
    };
    unsigned long long Information;
} IO_STATUS_BLOCK;

struct TEB {
    PVOID Reserved1[12];
    PEB * ProcessEnvironmentBlock;
    PVOID Reserved2[399];
    BYTE Reserved3[1952];
    PVOID TlsSlots[64];
    BYTE Reserved4[8];
    PVOID Reserved5[26];
    PVOID ReservedForOle;
    PVOID Reserved6[4];
    PVOID TlsExpansionSlots;
};

typedef PVOID PSID;
typedef struct _SID_AND_ATTRIBUTES {
    PSID Sid;
    DWORD Attributes;
} SID_AND_ATTRIBUTES, *PSID_AND_ATTRIBUTES;
typedef struct _TOKEN_USER {
    SID_AND_ATTRIBUTES User;
} TOKEN_USER, *PTOKEN_USER;
typedef struct _TOKEN_PRIMARY_GROUP {
    PSID PrimaryGroup;
} TOKEN_PRIMARY_GROUP, *PTOKEN_PRIMARY_GROUP;
typedef struct _ACL
{
    UCHAR AclRevision;
    UCHAR Sbz1;
    USHORT AclSize;
    USHORT AceCount;
    USHORT Sbz2;
} ACL;
typedef ACL *PACL;
typedef struct _ACE_HEADER {
    BYTE AceType;
    BYTE AceFlags;
    WORD AceSize;
} ACE_HEADER;
typedef ACE_HEADER *PACE_HEADER;
typedef struct _ACCESS_ALLOWED_ACE {
    ACE_HEADER Header;
    ACCESS_MASK Mask;
    DWORD SidStart;
} ACCESS_ALLOWED_ACE;

typedef ACCESS_ALLOWED_ACE *PACCESS_ALLOWED_ACE;
typedef USHORT SECURITY_DESCRIPTOR_CONTROL;
typedef struct _SECURITY_DESCRIPTOR
{
    UCHAR Revision;
    UCHAR Sbz1;
    SECURITY_DESCRIPTOR_CONTROL Control;
    PSID Owner;
    PSID Group;
    PACL Sacl;
    PACL Dacl;
} SECURITY_DESCRIPTOR;
typedef struct _SECURITY_DESCRIPTOR *PISECURITY_DESCRIPTOR;