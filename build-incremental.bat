@echo off
cd "C:\Users\Calvin\Desktop\Higround OpenRGB\OpenRGB"

REM Set up environment
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
set "PATH=%PATH%;C:\Qt\5.15.0\msvc2019_64\bin;C:\Qt\jom"
set "PATH=%PATH%;C:\Program Files (x86)\Windows Kits\10\bin\10.0.26100.0\x64"

echo Incremental build - only recompiling changed HigroundController files...
nmake Controllers\HigroundController\HigroundController.obj
nmake Controllers\HigroundController\RGBController_Higround.obj
nmake Controllers\HigroundController\HigroundControllerDetect.obj

echo Linking final executable...
nmake