@echo off
echo GUI Undirected Graph - Icon Setup Guide
echo ========================================

echo.
echo Current status:
if exist "%~dp0app_icon.ico" (
    echo [OK] app_icon.ico found
) else (
    echo [MISSING] app_icon.ico not found
    echo.
    echo To create an icon file:
    echo 1. Create a 32x32 or 48x48 pixel image
    echo 2. Convert to .ico format using:
    echo    - Online converter: https://convertio.co/png-ico/
    echo    - GIMP: File ^> Export As ^> .ico
    echo    - Paint.NET: with ICO plugin
    echo.
    echo 3. Save as: %~dp0app_icon.ico
    echo.
    echo Note: Without an icon file, the build may fail.
    echo Creating a default Windows icon reference...
    
    REM Create a minimal icon reference for compilation
    echo Creating temporary icon placeholder...
    copy NUL "%~dp0app_icon.ico.temp" > NUL 2>&1
    if exist "%~dp0app_icon.ico.temp" (
        echo [INFO] Temporary placeholder created
        echo Please replace with actual .ico file before building
        del "%~dp0app_icon.ico.temp"
    )
)

echo.
echo Icon will be used for:
echo - Application executable icon
echo - Taskbar icon
echo - Window title bar icon
echo - Alt+Tab preview icon
echo.
pause
