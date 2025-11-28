# Directory Handle Finder

A Windows C++ tool to find which processes have handles (locks) to a specific directory path. Similar to Microsoft's HANDLE.exe but focused specifically on directory handles.

## Features

- Enumerates all system handles using Windows NT APIs
- Finds processes that have handles to a specified directory
- Shows process ID, name, handle value, and object path
- Uses native Windows APIs (NtQuerySystemInformation, NtQueryObject, NtDuplicateObject)
- Requires minimal dependencies (just Windows system libraries)

## Building

### Visual Studio
1. Open `DirectoryHandleFinder.vcxproj` in Visual Studio
2. Build the solution (Ctrl+Shift+B)
3. The executable will be in `x64/Release/` or `Win32/Release/` depending on platform

### MinGW/GCC
```bash
make
```

### Manual Compilation
```bash
g++ -std=c++11 -O2 src/main.cpp src/HandleFinder.cpp -o DirectoryHandleFinder.exe -lpsapi
```

## Usage

```bash
DirectoryHandleFinder.exe <directory_path>
```

### Examples

```bash
# Find handles to Windows System32 directory
DirectoryHandleFinder.exe C:\Windows\System32

# Find handles to Program Files (use quotes for paths with spaces)
DirectoryHandleFinder.exe "C:\Program Files"

# Find handles to a specific project directory
DirectoryHandleFinder.exe D:\MyProject\src
```

## Requirements

- Windows Vista or later
- Administrative privileges (recommended for complete results)
- Visual Studio 2019 or later (for building with VS)
- MinGW-w64 (for building with GCC)

## How It Works

1. **Handle Enumeration**: Uses `NtQuerySystemInformation` with `SystemHandleInformation` to get all system handles
2. **Handle Duplication**: Uses `NtDuplicateObject` to safely access handles from other processes
3. **Object Name Query**: Uses `NtQueryObject` to get the object name/path for each handle
4. **Path Matching**: Compares object paths with the target directory (case-insensitive)
5. **Process Information**: Uses PSAPI to get process names

## API References

### Core Windows APIs Used

- `NtQuerySystemInformation` - Enumerate all system handles
- `NtQueryObject` - Get object information (name, type)
- `NtDuplicateObject` - Safely duplicate handles across processes
- `OpenProcess` - Open process for handle duplication
- `GetModuleBaseName` - Get process executable name

### Key Structures

- `SYSTEM_HANDLE_INFORMATION` - Contains array of all system handles
- `SYSTEM_HANDLE_ENTRY` - Individual handle information
- `OBJECT_NAME_INFORMATION` - Object name/path information

## Security Considerations

- The tool requires SeDebugPrivilege for accessing handles in other processes
- Some protected processes may not be accessible
- Handle duplication is performed safely to avoid deadlocks
- No modifications are made to target processes

## Limitations

- Requires administrative privileges for best results
- Some system processes may not be accessible
- Path normalization is simplified (doesn't handle all edge cases)
- No timeout mechanism for hanging handle queries (unlike advanced tools)

## Troubleshooting

### "Failed to query system handle information"
- Run as Administrator
- Check if antivirus is blocking the tool

### "No processes found"
- Verify the directory path is correct
- Try with a directory you know is currently in use
- Check if the directory exists

### Access Denied Errors
- Run as Administrator
- Some protected system processes cannot be accessed

## Related Tools

- Microsoft HANDLE.exe (SysInternals)
- Process Hacker / System Informer
- Process Monitor (ProcMon)

## License

This is educational/example code. Use responsibly and in accordance with your organization's security policies.