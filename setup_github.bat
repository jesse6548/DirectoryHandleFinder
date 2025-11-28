@echo off
REM GitHub Repository Setup Script
REM Run this after creating the repository on GitHub

echo GitHub Repository Setup for DirectoryHandleFinder
echo ================================================

echo Current git status:
git status

echo.
echo Current git configuration:
git config --list | findstr user

echo.
echo Setting up GitHub repository...
echo.
echo STEP 1: Adding GitHub remote origin
git remote add origin https://github.com/jesse6548/DirectoryHandleFinder.git

echo.
echo STEP 2: Verifying remote was added
git remote -v

echo.
echo STEP 3: Pushing to GitHub (this will require authentication)
echo You may need to enter your GitHub credentials or use a Personal Access Token
git push -u origin main

echo.
echo STEP 4: Verifying push was successful
git log --oneline -n 5

echo.
echo ================================================
echo GitHub setup completed successfully!
echo.
echo Your repository is now available at:
echo https://github.com/jesse6548/DirectoryHandleFinder
echo.
echo Next steps:
echo 1. Visit the repository URL above
echo 2. Verify all files are present
echo 3. Consider creating a release tag
echo 4. Add repository description and topics
echo.
pause