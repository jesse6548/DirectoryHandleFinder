#pragma once

#include "HandleFinder.h"
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>

// Enhanced logging levels
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3
};

// Volume information structure
struct VolumeInfo {
    std::string driveLetter;
    std::string ntPath;
    std::string volumeName;
};

// Enhanced version with better error handling and logging
class EnhancedDirectoryHandleFinder : public DirectoryHandleFinder {
private:
    std::ofstream logFile;
    LogLevel currentLogLevel;
    bool enableFileLogging;
    std::vector<VolumeInfo> systemVolumes;

public:
    EnhancedDirectoryHandleFinder();
    ~EnhancedDirectoryHandleFinder();

    // Enhanced initialization with privilege checking
    bool InitializeEnhanced();

    // Logging functions
    void SetLogLevel(LogLevel level);
    void EnableFileLogging(const std::string& logFileName = "");
    void Log(LogLevel level, const std::string& message);

    // Privilege and system checks
    bool CheckPrivileges();
    bool IsRunningAsAdmin();

    // Enhanced path resolution
    bool LoadVolumeInformation();
    std::string ResolveNTPath(const std::string& dosPath);
    std::string ResolveDosPath(const std::string& ntPath);

    // Enhanced directory validation
    bool ValidateDirectory(const std::string& path);

    // Enhanced handle finding with progress reporting
    bool FindDirectoryHandlesEnhanced();

    // Statistics and reporting
    void PrintStatistics();
    void ExportResults(const std::string& fileName);

private:
    // Helper functions
    std::string GetCurrentTimeString();
    std::string GetLastErrorString(DWORD error = 0);
    bool EnableDebugPrivilege();

    // Enhanced handle enumeration with timeout
    std::string GetObjectNameWithTimeout(HANDLE sourceProcess, HANDLE handle, DWORD timeoutMs = 1000);

    // Statistics
    struct Statistics {
        size_t totalHandles = 0;
        size_t processedHandles = 0;
        size_t accessDeniedCount = 0;
        size_t timeoutCount = 0;
        size_t matchingHandles = 0;
        DWORD executionTimeMs = 0;
    } stats;
};