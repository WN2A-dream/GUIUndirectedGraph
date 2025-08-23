# PowerShell script to create a basic icon file
# Run this if you don't have an icon file yet

Add-Type -AssemblyName System.Drawing

# Create a simple 32x32 bitmap with a basic graphic
$bitmap = New-Object System.Drawing.Bitmap(32, 32)
$graphics = [System.Drawing.Graphics]::FromImage($bitmap)

# Fill background
$graphics.Clear([System.Drawing.Color]::FromArgb(64, 128, 255))

# Draw a simple graph-like icon
$pen = New-Object System.Drawing.Pen([System.Drawing.Color]::White, 2)

# Draw nodes (circles)
$graphics.DrawEllipse($pen, 6, 6, 6, 6)
$graphics.DrawEllipse($pen, 20, 6, 6, 6)
$graphics.DrawEllipse($pen, 6, 20, 6, 6)
$graphics.DrawEllipse($pen, 20, 20, 6, 6)

# Draw edges (lines)
$graphics.DrawLine($pen, 9, 9, 23, 9)    # top edge
$graphics.DrawLine($pen, 9, 9, 9, 23)    # left edge
$graphics.DrawLine($pen, 23, 9, 23, 23)  # right edge
$graphics.DrawLine($pen, 9, 23, 23, 23)  # bottom edge

$graphics.Dispose()
$pen.Dispose()

# Save as ICO file
$iconPath = Join-Path $PSScriptRoot "app_icon.ico"

try {
    # Convert bitmap to icon
    $icon = [System.Drawing.Icon]::FromHandle($bitmap.GetHicon())
    $fileStream = [System.IO.File]::Create($iconPath)
    $icon.Save($fileStream)
    $fileStream.Close()
    
    Write-Host "Icon file created: $iconPath" -ForegroundColor Green
    Write-Host "A basic graph icon has been generated for your application." -ForegroundColor Yellow
    Write-Host "You can replace this with a custom icon later." -ForegroundColor Yellow
} catch {
    Write-Host "Failed to create icon file: $_" -ForegroundColor Red
    Write-Host "Please create app_icon.ico manually." -ForegroundColor Yellow
} finally {
    if ($bitmap) { $bitmap.Dispose() }
}

Write-Host ""
Write-Host "Press any key to continue..."
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")
