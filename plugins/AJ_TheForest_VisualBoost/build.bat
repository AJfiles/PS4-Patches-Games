@echo off
setlocal
set ROOT=%~dp0..\..
set OO_PS4_TOOLCHAIN=%ROOT%\tools\ps4_sdk\OpenOrbis\OpenOrbis\PS4Toolchain
set GH_SDK=%ROOT%\tools\ps4_sdk\GoldHEN_Plugins_SDK
set PATH=C:\Program Files\LLVM\bin;%OO_PS4_TOOLCHAIN%\bin\windows;%PATH%

if not exist "%~dp0build" mkdir "%~dp0build"

clang --target=x86_64-pc-freebsd12-elf -DORBIS=1 -D__ORBIS__=1 -DPS4=1 -DOO=1 -D__PS4__=1 -D__BSD_VISIBLE=1 -D_BSD_SOURCE=1 -march=btver2 -mtune=btver2 -fPIC -O2 -std=c11 -isysroot "%OO_PS4_TOOLCHAIN%" -isystem "%OO_PS4_TOOLCHAIN%\include" -I"%GH_SDK%\include" -c "%~dp0main.c" -o "%~dp0build\main.o"
if errorlevel 1 exit /b 1

ld.lld -m elf_x86_64 -pie --script "%OO_PS4_TOOLCHAIN%\link.x" -e _init --eh-frame-hdr -L"%OO_PS4_TOOLCHAIN%\lib" -L"%GH_SDK%" "%~dp0build\main.o" -lGoldHEN_Hook -lSceLibcInternal -lkernel -lSceSysmodule -lSceSysUtil -lSceSystemService -o "%~dp0build\AJ_TheForest_VisualBoost.elf"
if errorlevel 1 exit /b 1

create-fself -in="%~dp0build\AJ_TheForest_VisualBoost.elf" -out="%~dp0build\AJ_TheForest_VisualBoost.oelf" --lib="%~dp0AJ_TheForest_VisualBoost.prx" --paid 0x3800000000000011
if errorlevel 1 exit /b 1

echo Built %~dp0AJ_TheForest_VisualBoost.prx successfully!
