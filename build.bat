@echo off
setlocal

set "BUILD_TYPE=Release"

if /i "%~1"=="Debug" set "BUILD_TYPE=Debug"
if /i "%~1"=="Release" set "BUILD_TYPE=Release"

echo.
echo ========================================
echo Build configuration: %BUILD_TYPE%
echo ========================================
echo.

REM ========================================
REM Clean old build
REM ========================================

if exist build (
    echo Removing existing build directory...
    rmdir /s /q build
)

mkdir build
cd build

REM ========================================
REM CMake configure
REM ========================================

echo.
echo Configuring CMake...

cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_PREFIX_PATH="C:\Qt\5.15.2\msvc2019_64"

if errorlevel 1 (
    echo.
    echo CMake configuration failed.
    exit /b 1
)

REM ========================================
REM Build
REM ========================================

echo.
echo Building %BUILD_TYPE%...

cmake --build . --config %BUILD_TYPE%

if errorlevel 1 (
    echo.
    echo Build failed.
    exit /b 1
)

REM ========================================
REM Qt deployment
REM ========================================

echo.
echo Deploying Qt dependencies...

set "QT_DIR=C:\Qt\5.15.2\msvc2019_64"
set "WINDEPLOYQT=%QT_DIR%\bin\windeployqt.exe"

if not exist "%WINDEPLOYQT%" (
    echo.
    echo ERROR: windeployqt.exe not found:
    echo %WINDEPLOYQT%
    exit /b 1
)

set "EXE_NAME=Minersweeper.exe"
set "EXE_PATH=%CD%\%BUILD_TYPE%\%EXE_NAME%"

if not exist "%EXE_PATH%" (
    echo.
    echo ERROR: Executable not found:
    echo %EXE_PATH%
    exit /b 1
)

if /i "%BUILD_TYPE%"=="Debug" (
    "%WINDEPLOYQT%" --debug "%EXE_PATH%"
) else (
    "%WINDEPLOYQT%" --release "%EXE_PATH%"
)

if errorlevel 1 (
    echo.
    echo Qt deployment failed.
    exit /b 1
)

REM ========================================
REM Done
REM ========================================

echo.
echo ========================================
echo Build succeeded!
echo Configuration: %BUILD_TYPE%
echo Output:
echo %EXE_PATH%
echo ========================================
echo.

endlocal