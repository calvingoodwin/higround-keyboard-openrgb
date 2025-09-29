# Complete OpenRGB Build Script with Windows SDK
Set-Location "C:\Users\Calvin\Desktop\Higround OpenRGB\OpenRGB"

# Set up complete Visual Studio environment with Windows SDK
& "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

# Add Qt to PATH  
$env:PATH += ";C:\Qt\5.15.0\msvc2019_64\bin;C:\Qt\jom"

Write-Host "Building OpenRGB with HigroundController..."
nmake