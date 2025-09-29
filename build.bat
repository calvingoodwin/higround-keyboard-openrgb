@echo off
cd "C:\Users\Calvin\Desktop\Higround OpenRGB\OpenRGB"

REM Set up Visual Studio environment with Windows SDK
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

REM Add Qt to PATH
set "PATH=%PATH%;C:\Qt\5.15.0\msvc2019_64\bin;C:\Qt\jom"

REM Add Windows SDK to PATH
set "PATH=%PATH%;C:\Program Files (x86)\Windows Kits\10\bin\10.0.26100.0\x64"

echo Building OpenRGB with HigroundController...
nmake