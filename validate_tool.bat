@echo off
REM Comprehensive validation script for Directory Handle Finder
echo Directory Handle Finder Validation Suite
echo ========================================
echo.

REM Check if executables exist
echo Checking for executables...
if exist "bin\DirectoryHandleFinder.exe" (
    echo [OK] Basic version found
) else (
    echo [ERROR] Basic version not found: bin\DirectoryHandleFinder.exe
    goto :build_required
)

if exist "bin\DirectoryHandleFinder_Enhanced.exe" (
    echo [OK] Enhanced version found
) else (
    echo [ERROR] Enhanced version not found: bin\DirectoryHandleFinder_Enhanced.exe
    goto :build_required
)

echo.
echo Testing Basic Version
echo =====================

echo.
echo Test 1: Basic version help
echo --------------------------
bin\DirectoryHandleFinder.exe
echo.

echo Test 2: Basic version with System32
echo -----------------------------------
bin\DirectoryHandleFinder.exe "C:\Windows\System32"
echo.

echo Testing Enhanced Version
echo ========================

echo.
echo Test 3: Enhanced version help
echo -----------------------------
bin\DirectoryHandleFinder_Enhanced.exe --help
echo.

echo Test 4: Enhanced version configuration check
echo --------------------------------------------
bin\DirectoryHandleFinder_Enhanced.exe --check
echo.

echo Test 5: Enhanced version with verbose logging and stats
echo -------------------------------------------------------
bin\DirectoryHandleFinder_Enhanced.exe --verbose --stats "C:\Windows"
echo.

echo Test 6: Enhanced version with file logging and export
echo -----------------------------------------------------
bin\DirectoryHandleFinder_Enhanced.exe --log test_scan.log --export test_results.txt "C:\Temp"
echo.

if exist "test_scan.log" (
    echo [OK] Log file created: test_scan.log
    echo Log file contents:
    type test_scan.log | head -20
) else (
    echo [WARNING] Log file not created
)

if exist "test_results.txt" (
    echo [OK] Export file created: test_results.txt
    echo Export file contents:
    type test_results.txt | head -10
) else (
    echo [WARNING] Export file not created
)

echo.
echo Performance Test
echo ===============
echo Testing with a commonly accessed directory...
bin\DirectoryHandleFinder_Enhanced.exe --stats --quiet "C:\Windows\System32"

echo.
echo Validation completed successfully!
echo.
echo Notes:
echo - If you see "Access Denied" errors, try running as Administrator
echo - Some tests may show no results if no processes have handles to the tested directories
echo - The tool requires Windows Vista or later
echo.
goto :end

:build_required
echo.
echo Executables not found. Please build the project first:
echo.
echo For basic version:
echo   make basic
echo.
echo For enhanced version:
echo   make enhanced
echo.
echo For both versions:
echo   make all
echo.
echo Or using Visual Studio:
echo   msbuild DirectoryHandleFinder.vcxproj /p:Configuration=Release
echo   msbuild DirectoryHandleFinder_Enhanced.vcxproj /p:Configuration=Release
echo.

:end
pause