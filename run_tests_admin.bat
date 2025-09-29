@echo off
echo Running HigroundController test as Administrator...
cd "C:\Users\Calvin\Desktop\Higround OpenRGB"

echo Copying required DLLs...
copy "OpenRGB\dependencies\hidapi-win\x64\hidapi.dll" . > nul
if not exist hidapi.dll (
    echo ERROR: Could not copy hidapi.dll
    pause
    exit /b 1
)

echo Testing simple hidapi functionality...
simple_test.exe
echo.

if exist simple_test_log.txt (
    echo === Simple Test Log ===
    type simple_test_log.txt
    echo.
) else (
    echo No simple test log found - program may have crashed
)

echo Testing full HigroundController...
test_controller_log.exe
echo.

if exist test_log.txt (
    echo === HigroundController Test Log ===
    type test_log.txt
) else (
    echo No controller test log found - program may have crashed
)

echo.
echo Press any key to exit...
pause > nul