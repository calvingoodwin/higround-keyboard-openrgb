# Quick Build Script for Higround Controller
# Run this from your OpenRGB source directory

Write-Host "Setting up Higround Controller build..." -ForegroundColor Green

# Step 1: Copy controller files
$source = "C:\Users\Calvin\Desktop\Higround OpenRGB\HigroundController"
$dest = ".\Controllers\HigroundController"

if (Test-Path $source) {
    Write-Host "Copying controller files..."
    if (!(Test-Path ".\Controllers")) {
        New-Item -ItemType Directory -Path ".\Controllers" -Force
    }
    Copy-Item -Path $source -Destination $dest -Recurse -Force
    Write-Host "✓ Controller files copied" -ForegroundColor Green
} else {
    Write-Host "✗ Source directory not found: $source" -ForegroundColor Red
    exit 1
}

# Step 2: Backup OpenRGB.pro
if (Test-Path ".\OpenRGB.pro") {
    Copy-Item ".\OpenRGB.pro" ".\OpenRGB.pro.backup"
    Write-Host "✓ OpenRGB.pro backed up" -ForegroundColor Green
} else {
    Write-Host "✗ OpenRGB.pro not found - are you in the right directory?" -ForegroundColor Red
    exit 1
}

# Step 3: Update OpenRGB.pro
Write-Host "Updating OpenRGB.pro..."
$proContent = Get-Content ".\OpenRGB.pro" -Raw

# Add Higround controller to SOURCES
if ($proContent -notmatch "HigroundController") {
    $sourcesPattern = "(SOURCES\s*\+=\s*\\(?:\s|\r|\n)*.*?(?=\r?\n\s*(?:HEADERS|FORMS|RESOURCES|unix:|win32:|macx:|LIBS|CONFIG|TARGET|QT|$)))"
    if ($proContent -match $sourcesPattern) {
        $newSources = $matches[1] + " \`n    Controllers/HigroundController/HigroundController.cpp \`n    Controllers/HigroundController/RGBController_Higround.cpp \`n    Controllers/HigroundController/HigroundControllerDetect.cpp"
        $proContent = $proContent -replace [regex]::Escape($matches[1]), $newSources
    }
    
    # Add to HEADERS  
    $headersPattern = "(HEADERS\s*\+=\s*\\(?:\s|\r|\n)*.*?(?=\r?\n\s*(?:SOURCES|FORMS|RESOURCES|unix:|win32:|macx:|LIBS|CONFIG|TARGET|QT|$)))"
    if ($proContent -match $headersPattern) {
        $newHeaders = $matches[1] + " \`n    Controllers/HigroundController/HigroundController.h \`n    Controllers/HigroundController/RGBController_Higround.h"
        $proContent = $proContent -replace [regex]::Escape($matches[1]), $newHeaders
    }
    
    Set-Content ".\OpenRGB.pro" $proContent
    Write-Host "✓ OpenRGB.pro updated with Higround controller" -ForegroundColor Green
}

# Step 4: Test qmake
Write-Host "Testing qmake..."
$qmakeResult = & qmake --version 2>&1
if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ qmake found: $($qmakeResult[0])" -ForegroundColor Green
} else {
    Write-Host "✗ qmake not found - please install Qt" -ForegroundColor Red
    Write-Host "Download from: https://www.qt.io/download-open-source" -ForegroundColor Yellow
    exit 1
}

# Step 5: Generate Makefile
Write-Host "Generating Makefile..."
$result = & qmake OpenRGB.pro 2>&1
if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ Makefile generated successfully" -ForegroundColor Green
} else {
    Write-Host "✗ qmake failed:" -ForegroundColor Red
    Write-Host $result
    exit 1
}

# Step 6: Ready to build
Write-Host "`n=== BUILD READY ===" -ForegroundColor Cyan
Write-Host "To build OpenRGB with your Higround controller:" -ForegroundColor White
Write-Host "nmake                    # If using Visual Studio" -ForegroundColor Gray  
Write-Host "mingw32-make            # If using MinGW" -ForegroundColor Gray
Write-Host "`nTo test after building:" -ForegroundColor White
Write-Host ".\openrgb.exe --list-devices" -ForegroundColor Gray

Write-Host "`nSetup complete! 🚀" -ForegroundColor Green