# USB Protocol Capture Test Script
# Run this while USB capture tool is running

param(
    [string]$OpenRGBPath = ".\openrgb.exe",
    [string]$DeviceName = "Keychron Gaming Keyboard"  # Current detection name
)

Write-Host "=== USB Protocol Capture Test ===" -ForegroundColor Cyan
Write-Host "Device: $DeviceName" -ForegroundColor White
Write-Host "Make sure USB capture tool is running before proceeding!" -ForegroundColor Yellow
Read-Host "Press Enter when ready to start"

# Test 1: Basic Colors
Write-Host "`n--- Test 1: Basic Colors ---" -ForegroundColor Green
$colors = @(
    @{name="Red";   value="FF0000"},
    @{name="Green"; value="00FF00"},
    @{name="Blue";  value="0000FF"},
    @{name="White"; value="FFFFFF"},
    @{name="Off";   value="000000"}
)

foreach ($color in $colors) {
    Write-Host "Setting $($color.name) ($($color.value))..." -ForegroundColor Gray
    & $OpenRGBPath --device $DeviceName --mode "Direct" --color $color.value
    Start-Sleep 3  # Give time to capture
}

Read-Host "`nColor test complete. Press Enter to continue to modes"

# Test 2: Mode Changes  
Write-Host "`n--- Test 2: Mode Changes ---" -ForegroundColor Green
$modes = @("Spectrum Cycle", "Static", "Mode Cycle 0", "Mode Cycle 1", "Mode Cycle 2")

foreach ($mode in $modes) {
    Write-Host "Testing mode: $mode..." -ForegroundColor Gray
    try {
        & $OpenRGBPath --device $DeviceName --mode $mode --color "FF0000"
        Start-Sleep 4
    } catch {
        Write-Host "  Mode '$mode' failed or not available" -ForegroundColor Yellow
    }
}

Read-Host "`nMode test complete. Press Enter to test Direct mode"

# Test 3: Direct Mode Test
Write-Host "`n--- Test 3: Direct Mode Capabilities ---" -ForegroundColor Green
Write-Host "Testing Direct mode functionality..." -ForegroundColor Gray

& $OpenRGBPath --device $DeviceName --mode "Direct" --color "FF0000"
Start-Sleep 2
& $OpenRGBPath --device $DeviceName --mode "Direct" --color "00FF00"  
Start-Sleep 2
& $OpenRGBPath --device $DeviceName --mode "Direct" --color "0000FF"
Start-Sleep 2

Write-Host "`n--- Test Complete ---" -ForegroundColor Cyan
Write-Host "Now stop your USB capture and analyze the data!" -ForegroundColor White
Write-Host "`nLook for these patterns in the capture:" -ForegroundColor Yellow
Write-Host "1. Report size (8, 32, or 64 bytes typically)" -ForegroundColor Gray
Write-Host "2. Color command structure" -ForegroundColor Gray  
Write-Host "3. Mode change commands" -ForegroundColor Gray
Write-Host "4. RGB vs BGR byte order" -ForegroundColor Gray

Write-Host "`nNext step: Update HigroundController.cpp with discovered patterns" -ForegroundColor Green