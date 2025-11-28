@echo off
REM Test script for Directory Handle Finder
echo Directory Handle Finder Test Suite
echo ===================================

REM Check if the executable exists
if not exist "bin\DirectoryHandleFinder.exe" (
    echo Error: DirectoryHandleFinder.exe not found. Please build the project first.
    echo Run: make or build with Visual Studio
    pause
    exit /b 1
)

echo.
echo Test 1: Show help/usage (invalid arguments)
echo -----------------------------------------
bin\DirectoryHandleFinder.exe
echo.

echo Test 2: Test with Windows System32 directory
echo -------------------------------------------
bin\DirectoryHandleFinder.exe "C:\Windows\System32"
echo.

echo Test 3: Test with Windows directory
echo ----------------------------------
bin\DirectoryHandleFinder.exe "C:\Windows"
echo.

echo Test 4: Test with current directory
echo ----------------------------------
bin\DirectoryHandleFinder.exe "%CD%"
echo.

echo Test 5: Test with Temp directory
echo --------------------------------
bin\DirectoryHandleFinder.exe "%TEMP%"
echo.

echo Test 6: Test with invalid directory
echo ----------------------------------
bin\DirectoryHandleFinder.exe "C:\NonExistentDirectory"
echo.

echo.
echo Test completed. Review the results above.
pause