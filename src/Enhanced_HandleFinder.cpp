#include "Enhanced_HandleFinder.h"
#include <windows.h>
#include <winioctl.h>
#include <iostream>
#include <algorithm>

EnhancedDirectoryHandleFinder::EnhancedDirectoryHandleFinder()
    : DirectoryHandleFinder()
    , currentLogLevel(LogLevel::INFO)
    , enableFileLogging(false)
{
    memset(&stats, 0, sizeof(stats));
}

EnhancedDirectoryHandleFinder::~EnhancedDirectoryHandleFinder()
{
    if (logFile.is_open()) {
        Log(LogLevel::INFO, "Enhanced Directory Handle Finder session ended");
        logFile.close();
    }
}

bool EnhancedDirectoryHandleFinder::InitializeEnhanced()
{
    Log(LogLevel::INFO, "Initializing Enhanced Directory Handle Finder");

    // Check administrative privileges
    if (!IsRunningAsAdmin()) {
        Log(LogLevel::WARNING, "Not running with administrative privileges. Some handles may be inaccessible.");
    }

    // Try to enable debug privilege
    if (!EnableDebugPrivilege()) {
        Log(LogLevel::WARNING, "Failed to enable SeDebugPrivilege. Some processes may be inaccessible.");
    }

    // Load volume information
    if (!LoadVolumeInformation()) {
        Log(LogLevel::WARNING, "Failed to load complete volume information. Path resolution may be limited.");
    }

    // Initialize base class
    if (!Initialize()) {
        Log(LogLevel::ERROR, "Failed to initialize base handle finder");
        return false;
    }

    Log(LogLevel::INFO, "Initialization completed successfully");
    return true;
}

void EnhancedDirectoryHandleFinder::SetLogLevel(LogLevel level)
{
    currentLogLevel = level;
}

void EnhancedDirectoryHandleFinder::EnableFileLogging(const std::string& logFileName)
{
    std::string fileName = logFileName;
    if (fileName.empty()) {
        fileName = "DirectoryHandleFinder_" + GetCurrentTimeString() + ".log";
        // Remove invalid characters for filename
        std::replace(fileName.begin(), fileName.end(), ':', '-');
        std::replace(fileName.begin(), fileName.end(), ' ', '_');
    }

    logFile.open(fileName, std::ios::app);
    if (logFile.is_open()) {
        enableFileLogging = true;
        Log(LogLevel::INFO, "File logging enabled: " + fileName);
    }
}

void EnhancedDirectoryHandleFinder::Log(LogLevel level, const std::string& message)
{
    if (level < currentLogLevel) {
        return;
    }

    std::string levelStr;
    switch (level) {
    case LogLevel::DEBUG:   levelStr = "DEBUG"; break;
    case LogLevel::INFO:    levelStr = "INFO"; break;
    case LogLevel::WARNING: levelStr = "WARN"; break;
    case LogLevel::ERROR:   levelStr = "ERROR"; break;
    }

    std::string logMessage = GetCurrentTimeString() + " [" + levelStr + "] " + message;

    // Console output
    if (level >= LogLevel::WARNING) {
        std::cerr << logMessage << std::endl;
    } else {
        std::cout << logMessage << std::endl;
    }

    // File output
    if (enableFileLogging && logFile.is_open()) {
        logFile << logMessage << std::endl;
        logFile.flush();
    }
}

bool EnhancedDirectoryHandleFinder::CheckPrivileges()
{
    return IsRunningAsAdmin() && EnableDebugPrivilege();
}

bool EnhancedDirectoryHandleFinder::IsRunningAsAdmin()
{
    BOOL isAdmin = FALSE;
    PSID adminGroup = nullptr;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(&ntAuthority, 2,
        SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS,
        0, 0, 0, 0, 0, 0,
        &adminGroup)) {

        CheckTokenMembership(nullptr, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }

    return isAdmin != FALSE;
}

bool EnhancedDirectoryHandleFinder::EnableDebugPrivilege()
{
    HANDLE token;
    TOKEN_PRIVILEGES privileges;
    LUID luid;

    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) {
        return false;
    }

    if (!LookupPrivilegeValue(nullptr, SE_DEBUG_NAME, &luid)) {
        CloseHandle(token);
        return false;
    }

    privileges.PrivilegeCount = 1;
    privileges.Privileges[0].Luid = luid;
    privileges.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    bool result = AdjustTokenPrivileges(token, FALSE, &privileges, sizeof(privileges), nullptr, nullptr) != FALSE;
    CloseHandle(token);

    return result && GetLastError() == ERROR_SUCCESS;
}

bool EnhancedDirectoryHandleFinder::LoadVolumeInformation()
{
    systemVolumes.clear();

    // Get all drive letters
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (drives & (1 << i)) {
            char driveLetter = 'A' + i;
            std::string drive = std::string(1, driveLetter) + ":";

            VolumeInfo volume;
            volume.driveLetter = drive;

            // Get NT path for this drive
            char ntPath[MAX_PATH];
            if (QueryDosDevice(drive.c_str(), ntPath, sizeof(ntPath))) {
                volume.ntPath = ntPath;
            }

            // Get volume name
            char volumeName[MAX_PATH];
            if (GetVolumeInformation((drive + "\\").c_str(), volumeName, sizeof(volumeName),
                nullptr, nullptr, nullptr, nullptr, 0)) {
                volume.volumeName = volumeName;
            }

            systemVolumes.push_back(volume);
        }
    }

    Log(LogLevel::DEBUG, "Loaded " + std::to_string(systemVolumes.size()) + " volume entries");
    return !systemVolumes.empty();
}

std::string EnhancedDirectoryHandleFinder::ResolveNTPath(const std::string& dosPath)
{
    if (dosPath.length() < 3 || dosPath[1] != ':') {
        return dosPath; // Not a standard DOS path
    }

    std::string drive = dosPath.substr(0, 2);
    std::transform(drive.begin(), drive.end(), drive.begin(), ::toupper);

    for (const auto& volume : systemVolumes) {
        if (volume.driveLetter == drive && !volume.ntPath.empty()) {
            return volume.ntPath + dosPath.substr(2);
        }
    }

    return dosPath; // Fallback to original path
}

std::string EnhancedDirectoryHandleFinder::ResolveDosPath(const std::string& ntPath)
{
    for (const auto& volume : systemVolumes) {
        if (!volume.ntPath.empty() && ntPath.substr(0, volume.ntPath.length()) == volume.ntPath) {
            return volume.driveLetter + ntPath.substr(volume.ntPath.length());
        }
    }

    return ntPath; // Fallback to original path
}

bool EnhancedDirectoryHandleFinder::ValidateDirectory(const std::string& path)
{
    DWORD attributes = GetFileAttributes(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        Log(LogLevel::ERROR, "Directory does not exist: " + path + " (" + GetLastErrorString() + ")");
        return false;
    }

    if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        Log(LogLevel::ERROR, "Path is not a directory: " + path);
        return false;
    }

    Log(LogLevel::INFO, "Directory validated: " + path);
    return true;
}

std::string EnhancedDirectoryHandleFinder::GetObjectNameWithTimeout(HANDLE sourceProcess, HANDLE handle, DWORD timeoutMs)
{
    // For now, use the base implementation
    // In a full implementation, this would use threading and timeout mechanisms
    return GetObjectName(sourceProcess, handle);
}

bool EnhancedDirectoryHandleFinder::FindDirectoryHandlesEnhanced()
{
    Log(LogLevel::INFO, "Starting enhanced directory handle search");
    DWORD startTime = GetTickCount();

    if (targetDirectory.empty()) {
        Log(LogLevel::ERROR, "Target directory not set");
        return false;
    }

    // Resolve target directory to NT path
    std::string ntTargetPath = ResolveNTPath(targetDirectory);
    std::transform(ntTargetPath.begin(), ntTargetPath.end(), ntTargetPath.begin(), ::toupper);

    Log(LogLevel::INFO, "Target directory (NT path): " + ntTargetPath);
    Log(LogLevel::INFO, "Enumerating system handles...");

    auto handles = GetSystemHandles();
    if (handles.empty()) {
        Log(LogLevel::ERROR, "Failed to enumerate system handles");
        return false;
    }

    stats.totalHandles = handles.size();
    Log(LogLevel::INFO, "Found " + std::to_string(stats.totalHandles) + " system handles");

    foundProcesses.clear();

    size_t processedCount = 0;
    for (const auto& handleEntry : handles) {
        processedCount++;

        // Progress reporting
        if (processedCount % 1000 == 0) {
            Log(LogLevel::DEBUG, "Processed " + std::to_string(processedCount) + "/" +
                std::to_string(stats.totalHandles) + " handles");
        }

        // Skip system process and current process
        if (handleEntry.ProcessId <= 4 || handleEntry.ProcessId == GetCurrentProcessId()) {
            continue;
        }

        HANDLE hProcess = OpenProcess(PROCESS_DUP_HANDLE, FALSE, handleEntry.ProcessId);
        if (!hProcess) {
            stats.accessDeniedCount++;
            continue;
        }

        std::string objectName = GetObjectNameWithTimeout(hProcess, reinterpret_cast<HANDLE>(handleEntry.Handle));

        if (!objectName.empty()) {
            std::string upperObjectName = objectName;
            std::transform(upperObjectName.begin(), upperObjectName.end(), upperObjectName.begin(), ::toupper);

            // Check if this matches our target directory
            if (upperObjectName.find(ntTargetPath) != std::string::npos ||
                ntTargetPath.find(upperObjectName) != std::string::npos) {

                ProcessInfo info;
                info.processId = handleEntry.ProcessId;
                info.processName = GetProcessName(handleEntry.ProcessId);
                info.handleName = objectName;
                info.handle = reinterpret_cast<HANDLE>(handleEntry.Handle);

                foundProcesses.push_back(info);
                stats.matchingHandles++;

                Log(LogLevel::DEBUG, "Found match: PID " + std::to_string(info.processId) +
                    " (" + info.processName + ") -> " + info.handleName);
            }
        }

        CloseHandle(hProcess);
        stats.processedHandles++;
    }

    stats.executionTimeMs = GetTickCount() - startTime;
    Log(LogLevel::INFO, "Handle search completed in " + std::to_string(stats.executionTimeMs) + "ms");

    return true;
}

void EnhancedDirectoryHandleFinder::PrintStatistics()
{
    std::cout << "\n=== Enhanced Directory Handle Finder Statistics ===" << std::endl;
    std::cout << "Execution Time: " << stats.executionTimeMs << " ms" << std::endl;
    std::cout << "Total System Handles: " << stats.totalHandles << std::endl;
    std::cout << "Processed Handles: " << stats.processedHandles << std::endl;
    std::cout << "Access Denied: " << stats.accessDeniedCount << std::endl;
    std::cout << "Timeouts: " << stats.timeoutCount << std::endl;
    std::cout << "Matching Handles: " << stats.matchingHandles << std::endl;
    std::cout << "Success Rate: " << std::fixed << std::setprecision(2)
              << (stats.totalHandles > 0 ? (double)stats.processedHandles / stats.totalHandles * 100.0 : 0.0)
              << "%" << std::endl;
}

void EnhancedDirectoryHandleFinder::ExportResults(const std::string& fileName)
{
    std::ofstream file(fileName);
    if (!file.is_open()) {
        Log(LogLevel::ERROR, "Failed to create export file: " + fileName);
        return;
    }

    file << "Directory Handle Finder Results\n";
    file << "==============================\n";
    file << "Target Directory: " << targetDirectory << "\n";
    file << "Scan Time: " << GetCurrentTimeString() << "\n";
    file << "Execution Time: " << stats.executionTimeMs << " ms\n\n";

    file << "Found Processes:\n";
    for (const auto& process : foundProcesses) {
        file << "PID: " << process.processId << "\n";
        file << "Name: " << process.processName << "\n";
        file << "Handle: 0x" << std::hex << reinterpret_cast<uintptr_t>(process.handle) << std::dec << "\n";
        file << "Path: " << process.handleName << "\n\n";
    }

    file.close();
    Log(LogLevel::INFO, "Results exported to: " + fileName);
}

std::string EnhancedDirectoryHandleFinder::GetCurrentTimeString()
{
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string EnhancedDirectoryHandleFinder::GetLastErrorString(DWORD error)
{
    if (error == 0) {
        error = GetLastError();
    }

    LPSTR messageBuffer = nullptr;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&messageBuffer, 0, nullptr
    );

    std::string message = messageBuffer ? messageBuffer : "Unknown error";
    LocalFree(messageBuffer);

    return message;
}