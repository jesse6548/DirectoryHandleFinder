#include "HandleFinder.h"
#include <iostream>
#include <string>

void PrintUsage(const char* programName)
{
    std::cout << "Directory Handle Finder - Find processes with handles to a directory" << std::endl;
    std::cout << "Usage: " << programName << " <directory_path>" << std::endl;
    std::cout << "Example: " << programName << " C:\\Windows\\System32" << std::endl;
    std::cout << "Example: " << programName << " \"C:\\Program Files\"" << std::endl;
}

int main(int argc, char* argv[])
{
    std::cout << "Directory Handle Finder v1.0" << std::endl;
    std::cout << "============================" << std::endl;

    // Check command line arguments
    if (argc != 2) {
        PrintUsage(argv[0]);
        return 1;
    }

    std::string targetDirectory = argv[1];

    // Create and initialize the handle finder
    DirectoryHandleFinder finder;

    if (!finder.Initialize()) {
        std::cerr << "Failed to initialize handle finder" << std::endl;
        return 1;
    }

    // Set target directory
    if (!finder.SetTargetDirectory(targetDirectory)) {
        std::cerr << "Failed to set target directory: " << targetDirectory << std::endl;
        return 1;
    }

    // Find handles
    std::cout << "Note: This tool requires administrative privileges for best results." << std::endl;
    std::cout << "Scanning system handles..." << std::endl;

    if (!finder.FindDirectoryHandles()) {
        std::cerr << "Failed to find directory handles" << std::endl;
        return 1;
    }

    // Print results
    finder.PrintResults();

    std::cout << "\nScan completed successfully." << std::endl;
    return 0;
}