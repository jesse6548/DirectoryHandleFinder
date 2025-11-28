#include "HandleFinder.h"
#include <psapi.h>
#include <algorithm>
#include <cctype>

#pragma comment(lib, "psapi.lib")

DirectoryHandleFinder::DirectoryHandleFinder()
    : hNtdll(nullptr)
    , NtQuerySystemInformation(nullptr)
    , NtQueryObject(nullptr)
    , NtDuplicateObject(nullptr)
{
}

DirectoryHandleFinder::~DirectoryHandleFinder()
{
    if (hNtdll) {
        FreeLibrary(hNtdll);
    }
}

bool DirectoryHandleFinder::Initialize()
{
    return LoadNTAPI();
}

bool DirectoryHandleFinder::LoadNTAPI()
{
    hNtdll = LoadLibraryA("ntdll.dll");
    if (!hNtdll) {
        std::cerr << "Failed to load ntdll.dll" << std::endl;
        return false;
    }

    NtQuerySystemInformation = reinterpret_cast<NtQuerySystemInformation_t>(
        GetProcAddress(hNtdll, "NtQuerySystemInformation"));

    NtQueryObject = reinterpret_cast<NtQueryObject_t>(
        GetProcAddress(hNtdll, "NtQueryObject"));

    NtDuplicateObject = reinterpret_cast<NtDuplicateObject_t>(
        GetProcAddress(hNtdll, "NtDuplicateObject"));

    if (!NtQuerySystemInformation || !NtQueryObject || !NtDuplicateObject) {
        std::cerr << "Failed to get NT API function addresses" << std::endl;
        return false;
    }

    return true;
}

bool DirectoryHandleFinder::SetTargetDirectory(const std::string& directory)
{
    targetDirectory = NormalizePath(directory);
    if (targetDirectory.empty()) {
        std::cerr << "Invalid directory path" << std::endl;
        return false;
    }
    return true;
}

std::string DirectoryHandleFinder::NormalizePath(const std::string& path)
{
    // Convert to uppercase for case-insensitive comparison
    std::string normalized = path;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::toupper);

    // Remove trailing backslash if present
    if (!normalized.empty() && normalized.back() == '\\') {
        normalized.pop_back();
    }

    // Convert DOS path to NT path format for comparison
    if (normalized.length() >= 3 && normalized[1] == ':' && normalized[2] == '\\') {
        normalized = "\\DEVICE\\HARDDISKVOLUME" + normalized.substr(2);
        // Note: This is simplified - real implementation would need to resolve the actual volume
    }

    return normalized;
}

std::vector<SYSTEM_HANDLE_ENTRY> DirectoryHandleFinder::GetSystemHandles()
{
    std::vector<SYSTEM_HANDLE_ENTRY> handles;
    ULONG bufferSize = 0x10000; // Start with 64KB
    std::unique_ptr<BYTE[]> buffer;
    NTSTATUS status;

    do {
        buffer = std::make_unique<BYTE[]>(bufferSize);
        status = NtQuerySystemInformation(
            SystemHandleInformation,
            buffer.get(),
            bufferSize,
            &bufferSize
        );

        if (status == STATUS_INFO_LENGTH_MISMATCH) {
            bufferSize *= 2;  // Double the buffer size
        }
    } while (status == STATUS_INFO_LENGTH_MISMATCH && bufferSize < 0x1000000); // Max 16MB

    if (status != STATUS_SUCCESS) {
        std::cerr << "Failed to query system handle information. Status: 0x"
                  << std::hex << status << std::endl;
        return handles;
    }

    PSYSTEM_HANDLE_INFORMATION handleInfo = reinterpret_cast<PSYSTEM_HANDLE_INFORMATION>(buffer.get());

    for (ULONG i = 0; i < handleInfo->NumberOfHandles; i++) {
        handles.push_back(handleInfo->Handles[i]);
    }

    return handles;
}

std::string DirectoryHandleFinder::GetObjectName(HANDLE sourceProcess, HANDLE handle)
{
    HANDLE duplicatedHandle = nullptr;

    // Duplicate the handle to our process
    NTSTATUS status = NtDuplicateObject(
        sourceProcess,
        handle,
        GetCurrentProcess(),
        &duplicatedHandle,
        GENERIC_READ,
        0,
        0
    );

    if (status != STATUS_SUCCESS) {
        return "";
    }

    // Query object name
    ULONG bufferSize = 1024;
    std::unique_ptr<BYTE[]> buffer;

    do {
        buffer = std::make_unique<BYTE[]>(bufferSize);
        status = NtQueryObject(
            duplicatedHandle,
            ObjectNameInformation,
            buffer.get(),
            bufferSize,
            &bufferSize
        );

        if (status == STATUS_INFO_LENGTH_MISMATCH) {
            bufferSize *= 2;
        }
    } while (status == STATUS_INFO_LENGTH_MISMATCH && bufferSize < 0x10000);

    std::string objectName;
    if (status == STATUS_SUCCESS) {
        POBJECT_NAME_INFORMATION nameInfo = reinterpret_cast<POBJECT_NAME_INFORMATION>(buffer.get());
        if (nameInfo->Name.Buffer && nameInfo->Name.Length > 0) {
            // Convert Unicode to ASCII
            int len = WideCharToMultiByte(CP_UTF8, 0, nameInfo->Name.Buffer,
                nameInfo->Name.Length / sizeof(WCHAR), nullptr, 0, nullptr, nullptr);
            if (len > 0) {
                objectName.resize(len);
                WideCharToMultiByte(CP_UTF8, 0, nameInfo->Name.Buffer,
                    nameInfo->Name.Length / sizeof(WCHAR), &objectName[0], len, nullptr, nullptr);
            }
        }
    }

    CloseHandle(duplicatedHandle);
    return objectName;
}

std::string DirectoryHandleFinder::GetProcessName(DWORD processId)
{
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!hProcess) {
        return "Unknown";
    }

    char processName[MAX_PATH] = { 0 };
    DWORD size = sizeof(processName);

    if (GetModuleBaseNameA(hProcess, nullptr, processName, size)) {
        CloseHandle(hProcess);
        return std::string(processName);
    }

    CloseHandle(hProcess);
    return "Unknown";
}

bool DirectoryHandleFinder::IsDirectoryHandle(const std::string& objectName)
{
    if (objectName.empty()) {
        return false;
    }

    // Convert to uppercase for comparison
    std::string upperObjectName = objectName;
    std::transform(upperObjectName.begin(), upperObjectName.end(), upperObjectName.begin(), ::toupper);

    // Check if the object name matches or is a parent/child of our target directory
    return upperObjectName.find(targetDirectory) != std::string::npos ||
           targetDirectory.find(upperObjectName) != std::string::npos;
}

bool DirectoryHandleFinder::FindDirectoryHandles()
{
    if (targetDirectory.empty()) {
        std::cerr << "Target directory not set" << std::endl;
        return false;
    }

    std::cout << "Searching for handles to directory: " << targetDirectory << std::endl;
    std::cout << "Enumerating system handles..." << std::endl;

    auto handles = GetSystemHandles();
    if (handles.empty()) {
        std::cerr << "Failed to enumerate system handles" << std::endl;
        return false;
    }

    std::cout << "Found " << handles.size() << " system handles. Analyzing..." << std::endl;

    foundProcesses.clear();

    for (const auto& handleEntry : handles) {
        // Skip system process and current process
        if (handleEntry.ProcessId <= 4 || handleEntry.ProcessId == GetCurrentProcessId()) {
            continue;
        }

        HANDLE hProcess = OpenProcess(PROCESS_DUP_HANDLE, FALSE, handleEntry.ProcessId);
        if (!hProcess) {
            continue;
        }

        std::string objectName = GetObjectName(hProcess, reinterpret_cast<HANDLE>(handleEntry.Handle));

        if (IsDirectoryHandle(objectName)) {
            ProcessInfo info;
            info.processId = handleEntry.ProcessId;
            info.processName = GetProcessName(handleEntry.ProcessId);
            info.handleName = objectName;
            info.handle = reinterpret_cast<HANDLE>(handleEntry.Handle);

            foundProcesses.push_back(info);
        }

        CloseHandle(hProcess);
    }

    return true;
}

void DirectoryHandleFinder::PrintResults()
{
    std::cout << "\n=== Directory Handle Finder Results ===" << std::endl;
    std::cout << "Target Directory: " << targetDirectory << std::endl;
    std::cout << "Found " << foundProcesses.size() << " process(es) with handles to the directory:\n" << std::endl;

    if (foundProcesses.empty()) {
        std::cout << "No processes found with handles to the specified directory." << std::endl;
        return;
    }

    for (const auto& process : foundProcesses) {
        std::cout << "Process ID: " << process.processId << std::endl;
        std::cout << "Process Name: " << process.processName << std::endl;
        std::cout << "Handle: 0x" << std::hex << reinterpret_cast<uintptr_t>(process.handle) << std::dec << std::endl;
        std::cout << "Object Name: " << process.handleName << std::endl;
        std::cout << "----------------------------------------" << std::endl;
    }
}