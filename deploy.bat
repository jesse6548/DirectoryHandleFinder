@echo off
REM Deployment script for Directory Handle Finder
echo Directory Handle Finder Deployment
echo ==================================

set DEPLOY_DIR=DirectoryHandleFinder_Release
set VERSION=2.0

echo Creating deployment package...
if exist "%DEPLOY_DIR%" rmdir /s /q "%DEPLOY_DIR%"
mkdir "%DEPLOY_DIR%"
mkdir "%DEPLOY_DIR%\tools"
mkdir "%DEPLOY_DIR%\docs"
mkdir "%DEPLOY_DIR%\examples"

REM Copy executables
echo Copying executables...
if exist "bin\DirectoryHandleFinder.exe" (
    copy "bin\DirectoryHandleFinder.exe" "%DEPLOY_DIR%\tools\"
    echo [OK] Basic version copied
) else (
    echo [WARNING] Basic version not found - run 'make basic' first
)

if exist "bin\DirectoryHandleFinder_Enhanced.exe" (
    copy "bin\DirectoryHandleFinder_Enhanced.exe" "%DEPLOY_DIR%\tools\"
    echo [OK] Enhanced version copied
) else (
    echo [WARNING] Enhanced version not found - run 'make enhanced' first
)

REM Copy documentation
echo Copying documentation...
copy "README.md" "%DEPLOY_DIR%\docs\"
copy "src\*.h" "%DEPLOY_DIR%\docs\"

REM Create example scripts
echo Creating example scripts...

echo @echo off > "%DEPLOY_DIR%\examples\find_system32_handles.bat"
echo REM Example: Find handles to Windows System32 directory >> "%DEPLOY_DIR%\examples\find_system32_handles.bat"
echo ..\tools\DirectoryHandleFinder_Enhanced.exe --stats "C:\Windows\System32" >> "%DEPLOY_DIR%\examples\find_system32_handles.bat"
echo pause >> "%DEPLOY_DIR%\examples\find_system32_handles.bat"

echo @echo off > "%DEPLOY_DIR%\examples\find_with_logging.bat"
echo REM Example: Find handles with detailed logging >> "%DEPLOY_DIR%\examples\find_with_logging.bat"
echo ..\tools\DirectoryHandleFinder_Enhanced.exe --verbose --log scan.log --export results.txt "C:\Program Files" >> "%DEPLOY_DIR%\examples\find_with_logging.bat"
echo echo Results exported to results.txt and logged to scan.log >> "%DEPLOY_DIR%\examples\find_with_logging.bat"
echo pause >> "%DEPLOY_DIR%\examples\find_with_logging.bat"

echo @echo off > "%DEPLOY_DIR%\examples\check_privileges.bat"
echo REM Example: Check system configuration and privileges >> "%DEPLOY_DIR%\examples\check_privileges.bat"
echo ..\tools\DirectoryHandleFinder_Enhanced.exe --check >> "%DEPLOY_DIR%\examples\check_privileges.bat"
echo pause >> "%DEPLOY_DIR%\examples\check_privileges.bat"

REM Create deployment readme
echo Creating deployment README...
echo Directory Handle Finder v%VERSION% > "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo ================================= >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo This package contains tools to find which processes have handles to directories. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo Contents: >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   tools\DirectoryHandleFinder.exe         - Basic version >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   tools\DirectoryHandleFinder_Enhanced.exe - Enhanced version with logging >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   examples\                               - Example usage scripts >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   docs\                                   - Documentation and headers >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo Quick Start: >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   1. Run as Administrator for best results >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   2. tools\DirectoryHandleFinder_Enhanced.exe --help >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   3. tools\DirectoryHandleFinder_Enhanced.exe "C:\Your\Directory\Path" >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo Examples: >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   Run the .bat files in the examples\ directory >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo. >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo Requirements: >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   - Windows Vista or later >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"
echo   - Administrative privileges recommended >> "%DEPLOY_DIR%\README_DEPLOYMENT.txt"

echo.
echo Deployment package created in: %DEPLOY_DIR%
echo.
echo Package contents:
dir /b "%DEPLOY_DIR%"
echo.
echo Subdirectories:
for /d %%i in ("%DEPLOY_DIR%\*") do (
    echo   %%~ni\
    dir /b "%%i" | findstr /v "^$" > nul && for /f %%j in ('dir /b "%%i"') do echo     %%j
)

echo.
echo Deployment completed successfully!
echo To distribute: zip the %DEPLOY_DIR% folder
pause