param(
    [string]$Mode = "multi",
    [string]$File
)

chcp 65001 | Out-Null

$sourceDir = Split-Path -Parent $File
$outputDir = Join-Path $sourceDir "output"

if (!(Test-Path $outputDir)) {
    New-Item -ItemType Directory $outputDir | Out-Null
}

Write-Host "========== C Compilation ==========" -ForegroundColor Cyan
Write-Host "Source: $sourceDir" -ForegroundColor Gray
Write-Host "Output: $outputDir" -ForegroundColor Gray
Write-Host "" 

if ($Mode -eq "multi") {
    Write-Host "[Multi-file]" -ForegroundColor Yellow
    $outputFile = Join-Path $outputDir "main.exe"
    $sourceFiles = Get-ChildItem -Path "$sourceDir\*.c"
    
    Write-Host "Files: $($sourceFiles.Count)"
    Write-Host "Compiling..."
    
    gcc -std=c17 -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8 `
        -I "$sourceDir" -I "$sourceDir\..\include" `
        "$sourceDir\*.c" `
        -o "$outputFile"
    
    if ($?) {
        Write-Host "OK!" -ForegroundColor Green
        Write-Host ""
        Write-Host "[Running]" -ForegroundColor Yellow
        Set-Location $outputDir
        .\main.exe
    } else {
        Write-Host "ERROR!" -ForegroundColor Red
        exit 1
    }
}
elseif ($Mode -eq "single") {
    $fileName = Split-Path -Leaf $File
    $fileNameNoExt = [System.IO.Path]::GetFileNameWithoutExtension($File)
    $outputFile = Join-Path $outputDir "$fileNameNoExt.exe"
    
    Write-Host "[Single-file]" -ForegroundColor Yellow
    Write-Host "File: $fileName"
    Write-Host "Compiling..."
    
    gcc -std=c17 -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8 `
        -I "$sourceDir" `
        "$File" `
        -o "$outputFile"
    
    if ($?) {
        Write-Host "OK!" -ForegroundColor Green
        Write-Host ""
        Write-Host "[Running]" -ForegroundColor Yellow
        Set-Location $outputDir
        .\$fileNameNoExt.exe
    } else {
        Write-Host "ERROR!" -ForegroundColor Red
        exit 1
    }
}

Write-Host ""
Write-Host "=================================" -ForegroundColor Cyan
Read-Host "Press Enter to close"
