@echo off

echo ====================================
echo FCKSTR TESTING UTILITY - BASIC TESTS
echo ====================================

pushd "%~dp0"

set /p img="Enter image name: "

fckstr "%CD%\%img%" -gray

if %errorlevel% == 0 (
    echo [gray effect applied successfully]
) else (
    echo [gray effect failed!]
)

fckstr "%CD%\%img%" -invert

if %errorlevel% == 0 (
    echo [invert effect applied successfully]
) else (
    echo [invert effect failed!]
)

fckstr "%CD%\%img%" -negative

if %errorlevel% == 0 (
    echo [negative effect applied successfully]
) else (
    echo [negative effect failed!]
)

fckstr "%CD%\%img%" -threshold

if %errorlevel% == 0 (
    echo [threshold effect applied successfully]
) else (
    echo [threshold effect failed!]
)

fckstr "%CD%\%img%" -saturation 1.5

if %errorlevel% == 0 (
    echo [saturation effect applied successfully]
) else (
    echo [saturation effect failed!]
)

fckstr "%CD%\%img%" -ascii

if %errorlevel% == 0 (
    echo [ascii effect applied successfully]
) else (
    echo [ascii effect failed!]
)

pause
