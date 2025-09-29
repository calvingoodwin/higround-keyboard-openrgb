# OpenRGB Build Script
Set-Location "C:\Users\Calvin\Desktop\Higround OpenRGB\OpenRGB"

# Add Qt to PATH
$env:PATH += ";C:\Qt\5.15.0\msvc2019_64\bin;C:\Qt\jom"

# Set up Visual Studio environment
& "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

# Generate Makefile
Write-Host "Running qmake..."
qmake OpenRGB.pro CONFIG-=debug_and_release CONFIG+=release -spec win32-msvc

# Check if Makefile was created
if (Test-Path "Makefile") {
    Write-Host "Makefile generated successfully. Building with nmake..."
    nmake
} else {
    Write-Host "No Makefile generated. Checking for other makefiles..."
    Get-ChildItem -Name "*akefile*"
}