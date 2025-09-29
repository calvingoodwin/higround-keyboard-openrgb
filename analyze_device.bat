@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
cl /EHsc /I"OpenRGB\dependencies\hidapi-win\include" device_info.cpp OpenRGB\dependencies\hidapi-win\x64\hidapi.lib /Fe:device_info.exe
if %ERRORLEVEL%==0 (
    echo Running device analysis...
    device_info.exe
    type device_info_log.txt
) else (
    echo Build failed.
)