@echo off
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64_x86
) else (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"
)
if errorlevel 1 exit /b 1
cd /d "%~dp0"
if exist suzuki_diag_server.pdb del /q suzuki_diag_server.pdb
rc /nologo /fo suzuki_diag_server.res suzuki_diag_server.rc
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /O2 /GL /GF /Gy /EHsc /W4 /utf-8 /bigobj /DNDEBUG /MT suzuki_diag_server.cpp suzuki_diag_server.res /Fe:suzuki_diag_server.exe /link /MACHINE:X86 /LTCG /OPT:REF /OPT:ICF /DEBUG:NONE /DYNAMICBASE /NXCOMPAT /MANIFEST:EMBED /MANIFESTUAC:"level='asInvoker' uiAccess='false'"
if errorlevel 1 exit /b 1
copy /Y suzuki_diag_server.exe suzuki_diag_server.fixed.exe >nul
