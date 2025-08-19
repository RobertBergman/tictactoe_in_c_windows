# PowerShell build script for Windows 11
Write-Host "Building Tic Tac Toe for Windows 11..." -ForegroundColor Cyan

# Check if gcc is available
$gccPath = Get-Command gcc -ErrorAction SilentlyContinue

if ($gccPath) {
    Write-Host "Found GCC compiler" -ForegroundColor Green
    
    # Compile the game
    gcc -Wall -Wextra -O2 -o tictactoe.exe tictactoe.c
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "Build successful!" -ForegroundColor Green
        Write-Host "Run .\tictactoe.exe to play the game" -ForegroundColor Yellow
    } else {
        Write-Host "Build failed!" -ForegroundColor Red
    }
} else {
    Write-Host "GCC not found. Please install MinGW or use Visual Studio." -ForegroundColor Red
    Write-Host "You can download MinGW from: https://www.mingw-w64.org/downloads/" -ForegroundColor Yellow
}

Write-Host "Press any key to continue..."
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")