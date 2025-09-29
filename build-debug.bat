@echo off
cd "C:\Users\Calvin\Desktop\Higround OpenRGB"

call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

cl /EHsc /I"OpenRGB\dependencies\hidapi-win\include" debug_test.cpp OpenRGB\dependencies\hidapi-win\x64\hidapi.lib /Fe:debug_test.exe

if %ERRORLEVEL%==0 (
    echo Build successful! Running debug test...
    debug_test.exe
    echo Check debug_test_log.txt for results.
) else (
    echo Build failed.
)