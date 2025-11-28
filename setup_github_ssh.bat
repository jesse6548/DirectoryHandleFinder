@echo off
REM GitHub Repository Setup Script (SSH)
REM Run this after creating the repository on GitHub and setting up SSH keys

echo GitHub Repository Setup for DirectoryHandleFinder (SSH)
echo ===================================================

echo Current git status:
git status

echo.
echo Current git configuration:
git config --list | findstr user

echo.
echo Setting up GitHub repository with SSH...
echo.
echo STEP 1: Adding GitHub remote origin (SSH)
git remote add origin git@github.com:jesse6548/DirectoryHandleFinder.git

echo.
echo STEP 2: Verifying remote was added
git remote -v

echo.
echo STEP 3: Pushing to GitHub via SSH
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
echo Repository clone commands for others:
echo HTTPS: git clone https://github.com/jesse6548/DirectoryHandleFinder.git
echo SSH:   git clone git@github.com:jesse6548/DirectoryHandleFinder.git
echo.
pause