@echo off
cd "C:\Users\Calvin\Desktop\Higround OpenRGB"

REM Set up environment
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

echo Compiling log version of HigroundController test...

cl /EHsc /I"." /I"OpenRGB" /I"OpenRGB\dependencies\hidapi-win\include" ^
   test_controller_log.cpp ^
   OpenRGB\Controllers\HigroundController\HigroundController.cpp ^
   OpenRGB\dependencies\hidapi-win\x64\hidapi.lib ^
   /Fe:test_controller_log.exe

if %ERRORLEVEL%==0 (
    echo Build successful! Running test...
    test_controller_log.exe
    echo Check test_log.txt for results.
) else (
    echo Build failed. Check the errors above.
)