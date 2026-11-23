@echo off
setlocal

set "REPO_ROOT=%~dp0.."
if not exist "%REPO_ROOT%\build" mkdir "%REPO_ROOT%\build"

g++ -std=c++17 -Wall -Wextra -Werror -I "%REPO_ROOT%\main" "%~dp0test_cry_state.cpp" -o "%REPO_ROOT%\build\test_cry_state.exe"
if errorlevel 1 exit /b %errorlevel%

"%REPO_ROOT%\build\test_cry_state.exe"
exit /b %errorlevel%
