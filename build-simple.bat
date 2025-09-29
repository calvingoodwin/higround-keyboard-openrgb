@echo off
cd "C:\Users\Calvin\Desktop\Higround OpenRGB"

call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

cl /EHsc /I"OpenRGB\dependencies\hidapi-win\include" simple_test.cpp OpenRGB\dependencies\hidapi-win\x64\hidapi.lib /Fe:simple_test.exe

if %ERRORLEVEL%==0 (
    echo Build successful! Running simple test...
    simple_test.exe
    echo Check simple_test_log.txt for results.
) else (
    echo Build failed.
)