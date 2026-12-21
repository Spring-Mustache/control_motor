[CmdletBinding()]
param(
    [string]$Port = "COM3",
    [int]$Baud = 460800,
    [string]$ExpectedCommit = "",
    [string]$ZipPath = "",
    [string]$RunId = "",
    [switch]$VerifyOnly,
    [switch]$NoConsole,
    [switch]$AllowCommitMismatch
)

$ErrorActionPreference = "Stop"

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$BuildDir = Join-Path $RepoRoot "firmware\esp32\HMI_V17_Xiaozhi\build"
$PkgDir = Join-Path $BuildDir "ci_pkg"

if (-not (Test-Path (Join-Path $RepoRoot "control_motor.ioc"))) {
    throw "Script must reside inside control_motor/tools/flash/"
}

New-Item -ItemType Directory -Force $BuildDir | Out-Null

if ([string]::IsNullOrWhiteSpace($ExpectedCommit)) {
    $headOut = & git -C $RepoRoot rev-parse --verify HEAD 2>$null
    if ($LASTEXITCODE -eq 0 -and $headOut) {
        $ExpectedCommit = $headOut.Trim().ToLowerInvariant()
    }
}

if ([string]::IsNullOrWhiteSpace($ZipPath)) {
    $defaultZip = Join-Path $BuildDir "v17.zip"
    if (Test-Path $defaultZip) {
        $ZipPath = $defaultZip
    }
}

if (Test-Path $PkgDir) {
    Remove-Item -Recurse -Force $PkgDir
}
New-Item -ItemType Directory -Force $PkgDir | Out-Null

if (-not [string]::IsNullOrWhiteSpace($ZipPath)) {
    if (-not (Test-Path $ZipPath)) {
        throw "ZIP file not found: $ZipPath"
    }
    $zipHash = (Get-FileHash -Path $ZipPath -Algorithm SHA256).Hash.ToLowerInvariant()
    Write-Host "[1/4] Extracting local ZIP inside control_motor ($ZipPath)"
    Write-Host "      ZIP SHA-256: $zipHash"
    Expand-Archive -Force -Path $ZipPath -DestinationPath $PkgDir
} else {
    $ghCmd = Get-Command gh -ErrorAction SilentlyContinue
    if (-not $ghCmd) {
        throw "No v17.zip found at firmware\esp32\HMI_V17_Xiaozhi\build\v17.zip and GitHub CLI (gh) is not installed. Save CI artifact ZIP to firmware\esp32\HMI_V17_Xiaozhi\build\v17.zip and re-run."
    }
    if ([string]::IsNullOrWhiteSpace($ExpectedCommit)) {
        throw "Cannot determine ExpectedCommit for gh run download."
    }
    $artifactName = "M11-V17-candidate-review-$ExpectedCommit"
    Write-Host "[1/4] Downloading CI artifact '$artifactName' into control_motor..."
    if (-not [string]::IsNullOrWhiteSpace($RunId)) {
        & gh run download $RunId --repo Spring-Mustache/control_motor -n $artifactName -D $PkgDir
    } else {
        & gh run download --repo Spring-Mustache/control_motor -n $artifactName -D $PkgDir
    }
    if ($LASTEXITCODE -ne 0) {
        throw "gh run download failed. Verify CI finished for $ExpectedCommit or save ZIP to firmware\esp32\HMI_V17_Xiaozhi\build\v17.zip"
    }
}

$shaFile = Join-Path $PkgDir "SOURCE_SHA.txt"
$sumsFile = Join-Path $PkgDir "SHA256SUMS.txt"
$manifestFile = Join-Path $PkgDir "flasher_args.json"

foreach ($req in @($shaFile, $sumsFile, $manifestFile)) {
    if (-not (Test-Path $req)) {
        throw "Invalid package: missing $req"
    }
}

$pkgSha = (Get-Content -Path $shaFile -Raw).Trim().ToLowerInvariant()
if ($pkgSha -notmatch '^[0-9a-f]{40}$') {
    throw "Invalid SOURCE_SHA.txt content: $pkgSha"
}

if (-not [string]::IsNullOrWhiteSpace($ExpectedCommit) -and ($pkgSha -ne $ExpectedCommit.ToLowerInvariant())) {
    if (-not $AllowCommitMismatch) {
        throw "Commit mismatch: package SOURCE_SHA=$pkgSha vs expected HEAD=$ExpectedCommit (git pull --ff-only first, or pass -AllowCommitMismatch)"
    }
    Write-Warning "Package SHA ($pkgSha) differs from local HEAD ($ExpectedCommit); continuing due to -AllowCommitMismatch."
}

Write-Host "[2/4] Verifying SHA256SUMS.txt for SOURCE_SHA=$pkgSha ..."
$sumLines = Get-Content -Path $sumsFile | Where-Object { -not [string]::IsNullOrWhiteSpace($_) }
if ($sumLines.Count -lt 4) {
    throw "Expected at least 4 image checksums in SHA256SUMS.txt"
}

foreach ($line in $sumLines) {
    if ($line -notmatch '^([0-9a-fA-F]{64})\s+(.+)$') {
        throw "Malformed line in SHA256SUMS.txt: $line"
    }
    $want = $Matches[1].ToLowerInvariant()
    $rel = $Matches[2].Trim().Replace('/', '\')
    $target = Join-Path $PkgDir $rel
    if (-not (Test-Path $target)) {
        throw "Missing flash image referenced in SHA256SUMS.txt: $target"
    }
    $actual = (Get-FileHash -Path $target -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($actual -ne $want) {
        throw "SHA-256 mismatch for ${rel}: expected $want, got $actual"
    }
    Write-Host "      OK $rel ($actual)"
}

$manifest = Get-Content -Path $manifestFile -Raw | ConvertFrom-Json
if ($manifest.extra_esptool_args.chip -ne "esp32s3") {
    throw "Unexpected chip in flasher_args.json: $($manifest.extra_esptool_args.chip)"
}

$flashMode = $manifest.flash_settings.flash_mode
$flashFreq = $manifest.flash_settings.flash_freq
$flashSize = $manifest.flash_settings.flash_size

$esptoolArgs = @(
    "-m", "esptool",
    "--chip", "esp32s3",
    "-p", $Port,
    "-b", "$Baud",
    "write-flash",
    "--flash-mode", $flashMode,
    "--flash-freq", $flashFreq,
    "--flash-size", $flashSize
)

$pairs = @()
foreach ($prop in $manifest.flash_files.PSObject.Properties) {
    $offsetInt = [Convert]::ToInt64($prop.Name, 16)
    $relPath = ([string]$prop.Value).Replace('/', '\')
    $fullImg = Join-Path $PkgDir $relPath
    if (-not (Test-Path $fullImg)) {
        throw "Manifest image missing on disk: $fullImg"
    }
    $pairs += [PSCustomObject]@{
        OffsetInt = $offsetInt
        OffsetHex = $prop.Name
        ImagePath = $fullImg
    }
}

foreach ($item in ($pairs | Sort-Object OffsetInt)) {
    $esptoolArgs += $item.OffsetHex
    $esptoolArgs += $item.ImagePath
}

if ($VerifyOnly) {
    Write-Host "[3/4] VerifyOnly complete. Ready to flash $($pairs.Count) images for commit $pkgSha."
    exit 0
}

Write-Host "[3/4] Flashing ESP32-S3 on $Port (NVS preserved; ensure STM32 UART TX/RX disconnected)..."
& python @esptoolArgs
if ($LASTEXITCODE -ne 0) {
    throw "esptool write-flash failed with exit code $LASTEXITCODE"
}

if (-not $NoConsole) {
    $consoleScript = Join-Path $RepoRoot "tools\capture\esp32_hmi_console.py"
    Write-Host "[4/4] Opening auto-reconnecting console (logs saved under control_motor\logs\m11\)..."
    & python $consoleScript --port $Port --auto-diag
} else {
    Write-Host "[4/4] Flash complete (console skipped due to -NoConsole)."
}
