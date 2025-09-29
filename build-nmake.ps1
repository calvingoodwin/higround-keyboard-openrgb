# Build RGBKeyboardFixer with proper environment setup
cd "C:\Users\Calvin\Desktop\Higround OpenRGB\RGBKeyboardFixer"

# Set up Visual Studio Build Tools environment
cmd.exe /c '"C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64 && mkdir build && cd build && cmake .. && cmake --build . --config Release'