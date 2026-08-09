$ErrorActionPreference = "Stop"

$compilerCommand = Get-Command g++ -ErrorAction SilentlyContinue
if ($compilerCommand) {
    $compilerPath = $compilerCommand.Source
} else {
    $fallback = "C:\msys64\ucrt64\bin\g++.exe"
    if (Test-Path $fallback) {
        $compilerPath = $fallback
    } else {
        throw "g++ was not found. Install the MSYS2 UCRT64 GCC toolchain, then add its bin directory to PATH."
    }
}

$requiredAssets = @(
    "images\RESTART.jpg",
    "images\PAUSE.jpg",
    "images\RESUME.jpg",
    "images\SAVE.jpg",
    "images\LOAD.jpg",
    "images\EXIT.JPG",
    "images\chick.jpg"
)
foreach ($asset in $requiredAssets) {
    if (-not (Test-Path (Join-Path $PSScriptRoot $asset))) {
        throw "Required game asset is missing: $asset"
    }
}

$sources = Get-ChildItem $PSScriptRoot -Recurse -File -Include *.cpp,*.c |
    Where-Object { $_.FullName -notlike "*\Backup\*" } |
    ForEach-Object { $_.FullName }

& $compilerPath -std=gnu++17 -O2 -w -static-libgcc -static-libstdc++ `
    -o "$PSScriptRoot\farm-frenzy.exe" @sources `
    -lgdi32 -luser32 -lwinmm -lcomdlg32

if ($LASTEXITCODE -ne 0) {
    throw "The build failed with exit code $LASTEXITCODE."
}

Write-Host "Built farm-frenzy.exe successfully."
