@echo off
@rem ============================================================================
@rem Suzuki PassThru Pro - J2534 Diagnostic Suite
@rem Author  : Ayem Kaan Yildirim
@rem Website : https://kaanyildirim.com/
@rem Repo    : https://github.com/AyemKaan/suzuki-passthru-pro
@rem Copyright (C) 2026 Ayem Kaan Yildirim - Licensed under GNU GPL-3.0
@rem SPDX-License-Identifier: GPL-3.0-or-later
@rem GPL-3.0 Sec. 7(b): Mandatory attribution - retain Ayem Kaan Yildirim, https://kaanyildirim.com/ & https://github.com/AyemKaan/suzuki-passthru-pro in all copies, UIs & forks.
@rem ============================================================================
setlocal
cd /d "%~dp0"

if defined VCINSTALLDIR goto :build
set "VCVARS="
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
    pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
    for /f "delims=" %%I in ('vswhere.exe -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do (
        if exist "%%I\VC\Auxiliary\Build\vcvarsall.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvarsall.bat"
    )
    popd
)
if not defined VCVARS if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" (
    set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"
)
if not defined VCVARS (
    echo [ERROR] Visual Studio C++ x86 build tools not found.
    exit /b 1
)
call "%VCVARS%" x86
if errorlevel 1 exit /b 1

:build

if exist suzuki_diag_server.pdb del /q suzuki_diag_server.pdb
rc /nologo /fo suzuki_diag_server.res suzuki_diag_server.rc
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /MD /O2 /EHsc /W3 /utf-8 /bigobj /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR suzuki_diag_server.cpp suzuki_diag_server.res /Fe:suzuki_diag_server.exe /link /MACHINE:X86 /OPT:REF /OPT:ICF /DEBUG:NONE /DYNAMICBASE /NXCOMPAT /MANIFEST:EMBED /MANIFESTUAC:"level='asInvoker' uiAccess='false'" ws2_32.lib advapi32.lib shell32.lib
if errorlevel 1 exit /b 1
copy /Y suzuki_diag_server.exe suzuki_diag_server.fixed.exe >nul
