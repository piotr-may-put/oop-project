#!/usr/bin/env pwsh
$ErrorActionPreference = "Stop"

$RootDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$EngineDir = Join-Path $RootDir "engine"

# Wykryj JDK_HOME
$JdkHome = $null
if ($env:JAVA_HOME -and (Test-Path (Join-Path $env:JAVA_HOME "include\jni.h"))) {
    $JdkHome = $env:JAVA_HOME
} elseif (Get-Command javac -ErrorAction SilentlyContinue) {
    $javacPath = (Get-Command javac).Source
    $candidate = Split-Path -Parent (Split-Path -Parent $javacPath)
    if (Test-Path (Join-Path $candidate "include\jni.h")) {
        $JdkHome = $candidate
    }
}

if (-not $JdkHome) {
    Write-Error "Nie znaleziono jni.h. Ustaw JAVA_HOME na katalog JDK."
}

$incMain = Join-Path $JdkHome "include"
$incWin  = Join-Path $JdkHome "include\win32"
$srcCpp  = Join-Path $EngineDir "src/main.cpp"

if (Get-Command cl -ErrorAction SilentlyContinue) {
    $outDll = Join-Path $EngineDir "src/bridge.dll"
    cl /nologo /O2 /LD `
        "/I$incMain" `
        "/I$incWin" `
        "/I$EngineDir" `
        $srcCpp `
        "/Fe$outDll"
    Write-Host "Zbudowano (MSVC): $outDll"
} elseif (Get-Command g++ -ErrorAction SilentlyContinue) {
    $outDll = Join-Path $EngineDir "src/bridge.dll"
    g++ -shared -O2 `
        "-I$incMain" `
        "-I$incWin" `
        "-I$EngineDir" `
        $srcCpp `
        -o $outDll
    Write-Host "Zbudowano (MinGW): $outDll"
} else {
    Write-Error "Nie znaleziono kompilatora cl.exe (MSVC) ani g++ (MinGW)."
}
