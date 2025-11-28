#include "Enhanced_HandleFinder.h"
#include <iostream>
#include <string>

void PrintUsage(const char* programName)
{
    std::cout << "Enhanced Directory Handle Finder v2.0" << std::endl;
    std::cout << "====================================" << std::endl;
    std::cout << "Find processes with handles to a directory" << std::endl;
    std::cout << std::endl;
    std::cout << "Usage: " << programName << " [options] <directory_path>" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -v, --verbose     Enable verbose logging (DEBUG level)" << std::endl;
    std::cout << "  -q, --quiet       Suppress info messages (WARNING+ only)" << std::endl;
    std::cout << "  -l, --log FILE    Enable file logging to specified file" << std::endl;
    std::cout << "  -e, --export FILE Export results to file" << std::endl;
    std::cout << "  -s, --stats       Show detailed statistics" << std::endl;
    std::cout << "  -c, --check       Check privileges and system configuration" << std::endl;
    std::cout << "  -h, --help        Show this help message" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  " << programName << " C:\\Windows\\System32" << std::endl;
    std::cout << "  " << programName << " --verbose --log scan.log \"C:\\Program Files\"" << std::endl;
    std::cout << "  " << programName << " --export results.txt --stats D:\\MyProject" << std::endl;
}

int main(int argc, char* argv[])
{
    std::cout << "Enhanced Directory Handle Finder v2.0" << std::endl;
    std::cout << "====================================" << std::endl;

    // Parse command line arguments
    std::string targetDirectory;
    std::string logFile;
    std::string exportFile;
    LogLevel logLevel = LogLevel::INFO;
    bool showStats = false;
    bool checkConfig = false;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            PrintUsage(argv[0]);
            return 0;
        }
        else if (arg == "-v" || arg == "--verbose") {
            logLevel = LogLevel::DEBUG;
        }
        else if (arg == "-q" || arg == "--quiet") {
            logLevel = LogLevel::WARNING;
        }
        else if (arg == "-s" || arg == "--stats") {
            showStats = true;
        }
        else if (arg == "-c" || arg == "--check") {
            checkConfig = true;
        }
        else if (arg == "-l" || arg == "--log") {
            if (i + 1 < argc) {
                logFile = argv[++i];
            } else {
                std::cerr << "Error: --log requires a filename" << std::endl;
                return 1;
            }
        }
        else if (arg == "-e" || arg == "--export") {
            if (i + 1 < argc) {
                exportFile = argv[++i];
            } else {
                std::cerr << "Error: --export requires a filename" << std::endl;
                return 1;
            }
        }
        else if (arg[0] != '-') {
            if (targetDirectory.empty()) {
                targetDirectory = arg;
            } else {
                std::cerr << "Error: Multiple directory paths specified" << std::endl;
                return 1;
            }
        }
        else {
            std::cerr << "Error: Unknown option " << arg << std::endl;
            PrintUsage(argv[0]);
            return 1;
        }
    }

    // Create and configure the enhanced finder
    EnhancedDirectoryHandleFinder finder;

    // Set logging options
    finder.SetLogLevel(logLevel);
    if (!logFile.empty()) {
        finder.EnableFileLogging(logFile);
    }

    // Initialize
    if (!finder.InitializeEnhanced()) {
        std::cerr << "Failed to initialize enhanced handle finder" << std::endl;
        return 1;
    }

    // Check configuration if requested
    if (checkConfig) {
        std::cout << "\nSystem Configuration Check:" << std::endl;
        std::cout << "Running as Administrator: " << (finder.IsRunningAsAdmin() ? "YES" : "NO") << std::endl;
        std::cout << "Privileges Check: " << (finder.CheckPrivileges() ? "OK" : "LIMITED") << std::endl;

        if (!finder.IsRunningAsAdmin()) {
            std::cout << "\nRecommendation: Run as Administrator for complete results" << std::endl;
        }

        if (!checkConfig || targetDirectory.empty()) {
            return 0;
        }
    }

    // Validate directory argument
    if (targetDirectory.empty()) {
        std::cerr << "Error: Directory path required" << std::endl;
        PrintUsage(argv[0]);
        return 1;
    }

    // Validate directory exists
    if (!finder.ValidateDirectory(targetDirectory)) {
        return 1;
    }

    // Set target directory
    if (!finder.SetTargetDirectory(targetDirectory)) {
        std::cerr << "Failed to set target directory: " << targetDirectory << std::endl;
        return 1;
    }

    // Find handles
    std::cout << "\nNote: This tool requires administrative privileges for best results." << std::endl;
    std::cout << "Scanning system handles for directory: " << targetDirectory << std::endl;

    if (!finder.FindDirectoryHandlesEnhanced()) {
        std::cerr << "Failed to find directory handles" << std::endl;
        return 1;
    }

    // Print results
    finder.PrintResults();

    // Show statistics if requested
    if (showStats) {
        finder.PrintStatistics();
    }

    // Export results if requested
    if (!exportFile.empty()) {
        finder.ExportResults(exportFile);
    }

    std::cout << "\nScan completed successfully." << std::endl;
    return 0;
}