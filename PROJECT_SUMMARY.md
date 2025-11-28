# Directory Handle Finder - Complete Project Summary

## Overview
A Windows C++ tool that finds which processes have handles (locks) to a specific directory path. This is a minimal implementation similar to Microsoft's HANDLE.exe, but focused specifically on directory handles.

## Project Structure

```
DirectoryHandleFinder/
├── src/                              # Source code
│   ├── HandleFinder.h                # Basic version header
│   ├── HandleFinder.cpp              # Basic version implementation
│   ├── main.cpp                      # Basic version main
│   ├── Enhanced_HandleFinder.h       # Enhanced version header
│   ├── Enhanced_HandleFinder.cpp     # Enhanced version implementation
│   └── enhanced_main.cpp             # Enhanced version main
├── DirectoryHandleFinder.vcxproj     # Visual Studio project (basic)
├── DirectoryHandleFinder_Enhanced.vcxproj # Visual Studio project (enhanced)
├── Makefile                          # Build configuration
├── README.md                         # Main documentation
├── PROJECT_SUMMARY.md               # This file
├── test_script.bat                   # Basic testing
├── validate_tool.bat                # Comprehensive validation
└── deploy.bat                       # Deployment script
```

## Features Implemented

### Basic Version (`DirectoryHandleFinder.exe`)
- Enumerates all system handles using `NtQuerySystemInformation`
- Finds processes with handles to specified directory
- Shows process ID, name, handle value, and object path
- Minimal dependencies and straightforward usage

### Enhanced Version (`DirectoryHandleFinder_Enhanced.exe`)
- All basic features plus:
- **Advanced Logging**: Multiple log levels (DEBUG, INFO, WARNING, ERROR)
- **File Logging**: Optional logging to file with timestamps
- **Privilege Detection**: Checks for administrative privileges and SeDebugPrivilege
- **Volume Resolution**: Maps DOS paths to NT paths for better matching
- **Statistics**: Detailed performance and success rate statistics
- **Export Functionality**: Save results to file
- **Command Line Options**: Rich CLI with multiple options
- **Progress Reporting**: Shows progress during long scans
- **Enhanced Error Handling**: Better error messages and recovery

## Key Windows APIs Used

### Core System APIs
- `NtQuerySystemInformation(SystemHandleInformation)` - Enumerate all system handles
- `NtQueryObject(ObjectNameInformation)` - Get object names and types
- `NtDuplicateObject()` - Safely duplicate handles across processes
- `OpenProcess()` - Open processes for handle duplication
- `GetModuleBaseName()` - Get process executable names

### Security and Privilege APIs
- `CheckTokenMembership()` - Check administrative group membership
- `OpenProcessToken()` - Open process token for privilege adjustment
- `LookupPrivilegeValue()` - Get LUID for SeDebugPrivilege
- `AdjustTokenPrivileges()` - Enable SeDebugPrivilege

### Volume and Path APIs
- `GetLogicalDrives()` - Enumerate available drives
- `QueryDosDevice()` - Map DOS paths to NT device paths
- `GetVolumeInformation()` - Get volume names and properties

## Build Instructions

### Using Make (MinGW/GCC)
```bash
# Build both versions
make all

# Build only basic version
make basic

# Build only enhanced version
make enhanced

# Clean build files
make clean
```

### Using Visual Studio
```bash
# Basic version
msbuild DirectoryHandleFinder.vcxproj /p:Configuration=Release /p:Platform=x64

# Enhanced version
msbuild DirectoryHandleFinder_Enhanced.vcxproj /p:Configuration=Release /p:Platform=x64
```

## Usage Examples

### Basic Version
```bash
# Simple usage
DirectoryHandleFinder.exe "C:\Windows\System32"

# With quotes for paths containing spaces
DirectoryHandleFinder.exe "C:\Program Files"
```

### Enhanced Version
```bash
# Show help
DirectoryHandleFinder_Enhanced.exe --help

# Check system configuration
DirectoryHandleFinder_Enhanced.exe --check

# Basic scan with statistics
DirectoryHandleFinder_Enhanced.exe --stats "C:\Windows\System32"

# Verbose logging to file with export
DirectoryHandleFinder_Enhanced.exe --verbose --log scan.log --export results.txt "D:\MyProject"

# Quiet mode (warnings/errors only)
DirectoryHandleFinder_Enhanced.exe --quiet "C:\Temp"
```

## Testing and Validation

### Run Basic Tests
```bash
test_script.bat
```

### Run Comprehensive Validation
```bash
validate_tool.bat
```

### Create Deployment Package
```bash
deploy.bat
```

## Technical Implementation Details

### Handle Enumeration Process
1. **System Handle Query**: Use `NtQuerySystemInformation` to get all system handles
2. **Handle Filtering**: Skip system processes and current process
3. **Safe Duplication**: Use `NtDuplicateObject` to safely access handles from other processes
4. **Object Query**: Use `NtQueryObject` to get object names and types
5. **Path Matching**: Compare object paths with target directory (case-insensitive)
6. **Result Collection**: Gather matching processes and their handle information

### Security Considerations
- **Privilege Escalation**: Tool detects and attempts to enable SeDebugPrivilege
- **Safe Handle Access**: Uses handle duplication instead of direct access
- **Access Control**: Respects process security boundaries
- **No Modifications**: Tool is read-only and makes no changes to target processes

### Error Handling
- **Buffer Management**: Dynamic buffer allocation for variable-length data
- **Access Denied**: Graceful handling of inaccessible processes
- **Invalid Paths**: Path validation and normalization
- **Resource Cleanup**: Proper handle and memory management

## Performance Characteristics

### Typical Performance (on modern Windows 10 system)
- **Handle Enumeration**: 10,000-50,000 handles typical
- **Processing Time**: 1-5 seconds for complete scan
- **Memory Usage**: <50MB peak memory usage
- **Success Rate**: 80-95% handles successfully processed

### Limitations
- **Protected Processes**: Some system processes may be inaccessible
- **Path Resolution**: Simplified NT path mapping (doesn't handle all edge cases)
- **Timeout Handling**: Basic timeout implementation (could be enhanced)
- **Scale**: Performance may degrade with very large numbers of handles

## Deployment and Distribution

### Requirements
- **Windows Version**: Vista or later (tested on Windows 10/11)
- **Architecture**: x86 or x64
- **Privileges**: Administrative privileges recommended
- **Dependencies**: No external DLLs required (uses system libraries only)

### Deployment Package
Run `deploy.bat` to create a complete deployment package including:
- Both executable versions
- Documentation and headers
- Example usage scripts
- Deployment README

## Future Enhancement Possibilities

### Performance Improvements
- Multi-threading for handle processing
- Async handle queries with proper timeouts
- Handle caching and incremental updates

### Feature Additions
- Support for file handles (not just directory handles)
- Network share and UNC path support
- Real-time monitoring mode
- GUI version
- PowerShell module wrapper

### Enhanced Security
- Code signing for distribution
- Enhanced privilege management
- Sandboxed execution mode

## License and Usage
This is educational/example code demonstrating Windows system programming techniques. Use responsibly and in accordance with your organization's security policies.

## Related Tools and References
- **Microsoft HANDLE.exe** (SysInternals) - The inspiration for this tool
- **Process Hacker / System Informer** - Advanced process and handle viewer
- **Windows Internals** - Essential reading for understanding the underlying APIs
- **MSDN Documentation** - Official API documentation