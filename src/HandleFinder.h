#pragma once

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// NT API declarations (not in standard headers)
typedef LONG NTSTATUS;
typedef ULONG SYSTEM_INFORMATION_CLASS;

#define STATUS_SUCCESS                   ((NTSTATUS)0x00000000L)
#define STATUS_INFO_LENGTH_MISMATCH      ((NTSTATUS)0xC0000004L)
#define STATUS_BUFFER_OVERFLOW           ((NTSTATUS)0x80000005L)

// System Information Classes
#define SystemHandleInformation          16
#define SystemExtendedHandleInformation  64

// Object Information Classes
#define ObjectBasicInformation           0
#define ObjectNameInformation            1
#define ObjectTypeInformation            2

// Structures for system handle enumeration
typedef struct _SYSTEM_HANDLE_ENTRY {
    ULONG ProcessId;
    BYTE ObjectTypeNumber;
    BYTE Flags;
    USHORT Handle;
    PVOID Object;
    ACCESS_MASK GrantedAccess;
} SYSTEM_HANDLE_ENTRY, *PSYSTEM_HANDLE_ENTRY;

typedef struct _SYSTEM_HANDLE_INFORMATION {
    ULONG NumberOfHandles;
    SYSTEM_HANDLE_ENTRY Handles[1];
} SYSTEM_HANDLE_INFORMATION, *PSYSTEM_HANDLE_INFORMATION;

typedef struct _OBJECT_NAME_INFORMATION {
    UNICODE_STRING Name;
} OBJECT_NAME_INFORMATION, *POBJECT_NAME_INFORMATION;

typedef struct _OBJECT_TYPE_INFORMATION {
    UNICODE_STRING TypeName;
    ULONG TotalNumberOfHandles;
    ULONG TotalNumberOfObjects;
    // ... other fields we don't need
} OBJECT_TYPE_INFORMATION, *POBJECT_TYPE_INFORMATION;

// NT API function prototypes
typedef NTSTATUS(WINAPI *NtQuerySystemInformation_t)(
    SYSTEM_INFORMATION_CLASS SystemInformationClass,
    PVOID SystemInformation,
    ULONG SystemInformationLength,
    PULONG ReturnLength
    );

typedef NTSTATUS(WINAPI *NtQueryObject_t)(
    HANDLE Handle,
    ULONG ObjectInformationClass,
    PVOID ObjectInformation,
    ULONG ObjectInformationLength,
    PULONG ReturnLength
    );

typedef NTSTATUS(WINAPI *NtDuplicateObject_t)(
    HANDLE SourceProcessHandle,
    HANDLE SourceHandle,
    HANDLE TargetProcessHandle,
    PHANDLE TargetHandle,
    ACCESS_MASK DesiredAccess,
    ULONG HandleAttributes,
    ULONG Options
    );

// Process information structure
struct ProcessInfo {
    DWORD processId;
    std::string processName;
    std::string handleName;
    HANDLE handle;
};

// Main class for directory handle finding
class DirectoryHandleFinder {
private:
    HMODULE hNtdll;
    NtQuerySystemInformation_t NtQuerySystemInformation;
    NtQueryObject_t NtQueryObject;
    NtDuplicateObject_t NtDuplicateObject;

    std::string targetDirectory;
    std::vector<ProcessInfo> foundProcesses;

public:
    DirectoryHandleFinder();
    ~DirectoryHandleFinder();

    bool Initialize();
    bool SetTargetDirectory(const std::string& directory);
    bool FindDirectoryHandles();
    void PrintResults();

private:
    bool LoadNTAPI();
    std::vector<SYSTEM_HANDLE_ENTRY> GetSystemHandles();
    std::string GetObjectName(HANDLE sourceProcess, HANDLE handle);
    std::string GetProcessName(DWORD processId);
    bool IsDirectoryHandle(const std::string& objectName);
    std::string NormalizePath(const std::string& path);
};