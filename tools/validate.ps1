#Requires -Version 5.1
# Windows PowerShell equivalent of tools/validate.sh.
# Usage: .\tools\validate.ps1 [--all|--static|--firmware]

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version 2.0

$script:RepoToolsPath = $PSScriptRoot
$script:RepoRoot = Split-Path -Parent $PSScriptRoot
$script:Mode = if ($args.Count -ge 1) { [string]$args[0] } else { '--all' }

function Write-Usage {
    @'
Usage: .\tools\validate.ps1 [--all|--static|--firmware]

Environment:
  ACTIONLINT=fetch    (default) use ACTIONLINT_BIN, actionlint on PATH, or a
                      cached Windows binary; otherwise download the pinned release.
  ACTIONLINT=offline  never download; use a local or cached binary if one exists,
                      otherwise report "actionlint: SKIPPED" and continue.
  ACTIONLINT=<path>   use this actionlint executable.
  ACTIONLINT_BIN      preinstalled actionlint, honoured by fetch and offline.
  CC                  host C compiler for the static host tests (default: first
                      of cc, gcc, clang on PATH).
'@ | ForEach-Object { [Console]::Error.WriteLine($_) }
}

function Invoke-Checked {
    param(
        [Parameter(Mandatory = $true)][string]$Executable,
        [string[]]$Arguments = @()
    )
    & $Executable @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "Command failed with exit code $LASTEXITCODE`: $Executable $($Arguments -join ' ')"
    }
}

function Resolve-Python {
    foreach ($name in @('python', 'python3')) {
        $cmd = Get-Command $name -ErrorAction SilentlyContinue
        if ($cmd) { return $cmd.Source }
    }
    throw 'Python is not available on PATH; activate ESP-IDF or add Python 3 first.'
}

function Resolve-CCompiler {
    if ($env:CC) {
        $cmd = Get-Command $env:CC -ErrorAction SilentlyContinue
        if ($cmd) { return $cmd.Source }
        if (Test-Path -LiteralPath $env:CC) { return (Resolve-Path -LiteralPath $env:CC).Path }
        throw "CC is set to '$env:CC' but that compiler was not found."
    }
    foreach ($name in @('cc', 'gcc', 'clang')) {
        $cmd = Get-Command $name -ErrorAction SilentlyContinue
        if ($cmd) { return $cmd.Source }
    }
    throw 'No host C compiler found (tried cc, gcc, clang). Install one or set CC to its path.'
}

function Resolve-Actionlint {
    $actionlintMode = if ($env:ACTIONLINT) { $env:ACTIONLINT } else { 'fetch' }
    $cachedDir = Join-Path $env:TEMP 'actionlint-1.7.12'
    $cachedExe = Join-Path $cachedDir 'actionlint.exe'

    if ($actionlintMode -ne 'fetch' -and $actionlintMode -ne 'offline') {
        if (Test-Path -LiteralPath $actionlintMode -PathType Leaf) {
            return (Resolve-Path -LiteralPath $actionlintMode).Path
        }
        throw "ACTIONLINT must be fetch, offline, or an executable path (got '$actionlintMode')"
    }

    $candidate = $env:ACTIONLINT_BIN
    if (-not $candidate) {
        $cmd = Get-Command actionlint -ErrorAction SilentlyContinue
        if ($cmd) { $candidate = $cmd.Source }
    }
    if ($candidate -and (Test-Path -LiteralPath $candidate -PathType Leaf)) {
        return (Resolve-Path -LiteralPath $candidate).Path
    }
    if (Test-Path -LiteralPath $cachedExe -PathType Leaf) {
        return $cachedExe
    }
    if ($actionlintMode -eq 'offline') {
        return $null
    }

    $version = '1.7.12'
    $checksum = '6e7241b51e6817ea6a047693d8e6fed13b31819c9a0dd6c5a726e1592d22f6e9'
    $archiveName = "actionlint_${version}_windows_amd64.zip"
    $archivePath = Join-Path $cachedDir $archiveName
    $downloadUrl = "https://github.com/rhysd/actionlint/releases/download/v${version}/${archiveName}"

    New-Item -ItemType Directory -Force -Path $cachedDir | Out-Null
    try {
        Invoke-WebRequest -UseBasicParsing -Uri $downloadUrl -OutFile $archivePath
    } catch {
        $gh = Get-Command gh -ErrorAction SilentlyContinue
        if (-not $gh) { throw "actionlint download failed and GitHub CLI is unavailable: $_" }
        Remove-Item -LiteralPath $archivePath -Force -ErrorAction SilentlyContinue
        Invoke-Checked $gh.Source @('release', 'download', "v$version", '--repo', 'rhysd/actionlint',
            '--pattern', $archiveName, '--dir', $cachedDir)
    }

    $actual = (Get-FileHash -LiteralPath $archivePath -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($actual -ne $checksum) {
        throw "actionlint checksum mismatch (expected $checksum, got $actual)"
    }
    Expand-Archive -LiteralPath $archivePath -DestinationPath $cachedDir -Force
    if (-not (Test-Path -LiteralPath $cachedExe -PathType Leaf)) {
        throw "actionlint extraction did not produce $cachedExe"
    }
    return $cachedExe
}

function Invoke-HostTest {
    param(
        [Parameter(Mandatory = $true)][string]$Compiler,
        [Parameter(Mandatory = $true)][string]$TestDir,
        [Parameter(Mandatory = $true)][string]$Name,
        [Parameter(Mandatory = $true)][string[]]$CompileArgs
    )
    $exe = Join-Path $TestDir "$Name.exe"
    $allArgs = @('-std=c11', '-Wall', '-Wextra', '-Werror') + $CompileArgs + @('-o', $exe)
    Invoke-Checked $Compiler $allArgs
    Invoke-Checked $exe @()
}

function Invoke-PythonTest {
    param(
        [Parameter(Mandatory = $true)][string]$Python,
        [Parameter(Mandatory = $true)][string[]]$Arguments
    )
    $previous = $env:PYTHONDONTWRITEBYTECODE
    try {
        $env:PYTHONDONTWRITEBYTECODE = '1'
        Invoke-Checked $Python $Arguments
    } finally {
        $env:PYTHONDONTWRITEBYTECODE = $previous
    }
}

function Run-StaticChecks {
    $python = Resolve-Python
    $actionlintSkipped = $false
    $testDir = Join-Path ([System.IO.Path]::GetTempPath()) ("ai-passport-host-tests-" + [guid]::NewGuid().ToString('N'))
    New-Item -ItemType Directory -Path $testDir | Out-Null

    try {
        Invoke-PythonTest $python @('tools/check_repo.py')
        Invoke-PythonTest $python @('tools/check_glyphs.py')

        $actionlint = Resolve-Actionlint
        if ($actionlint) {
            $workflows = @(Get-ChildItem -Path '.github/workflows' -Filter '*.yml' -File |
                Sort-Object Name | ForEach-Object { $_.FullName })
            Invoke-Checked $actionlint (@('-color') + $workflows)
            Write-Output 'actionlint: PASS'
        } else {
            $actionlintSkipped = $true
            Write-Output 'actionlint: SKIPPED (offline mode: ACTIONLINT=offline and no local binary)'
        }

        $compiler = Resolve-CCompiler
        $demoPresent = Test-Path -LiteralPath 'main/demo.h' -PathType Leaf
        if ($demoPresent) {
            Invoke-HostTest $compiler $testDir 'test_ui_pixel_math' @(
                '-Imain', 'tests/test_ui_pixel_math.c', 'main/ui_pixel_math.c')
            Invoke-HostTest $compiler $testDir 'test_demo_navigation' @(
                '-Imain', 'tests/test_demo_navigation.c', 'main/demo_navigation.c')
            Invoke-HostTest $compiler $testDir 'test_ble_scan_model' @(
                '-Imain', 'tests/test_ble_scan_model.c', 'main/ble_scan_model.c')
        }
        if (Test-Path -LiteralPath 'main/key_guard.h' -PathType Leaf) {
            Invoke-HostTest $compiler $testDir 'test_key_guard' @(
                '-Imain', 'tests/test_key_guard.c')
        }
        Invoke-HostTest $compiler $testDir 'test_bsp_display_rounding' @(
            '-Icomponents/bsp/src', 'tests/test_bsp_display_rounding.c',
            'components/bsp/src/bsp_display_rounding.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_display_capture' @(
            '-Icomponents/bsp/include', 'tests/test_bsp_display_capture.c',
            'components/bsp/src/bsp_display_capture.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_es8311_sleep_check' @(
            '-Icomponents/bsp/src', 'tests/test_bsp_es8311_sleep_check.c',
            'components/bsp/src/bsp_es8311_sleep_check.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_battery' @(
            '-Itests/battery_stubs', '-Itests/bsp_stubs', '-Icomponents/bsp/include',
            'tests/test_bsp_battery.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_motion' @(
            '-Itests/battery_stubs', '-Itests/bsp_stubs', '-Icomponents/bsp/include',
            'tests/test_bsp_motion.c', 'components/bsp/src/bsp_motion.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_button' @(
            '-Itests/bsp_stubs', '-Icomponents/bsp/include', 'tests/test_bsp_button.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_lvgl_init' @(
            '-Itests/bsp_stubs', '-Icomponents/bsp/include', 'tests/test_bsp_lvgl_init.c',
            'components/bsp/src/bsp_display_rounding.c',
            'components/bsp/src/bsp_display_capture.c')
        Invoke-HostTest $compiler $testDir 'test_bsp_audio_recovery' @(
            '-Itests/audio_stubs', '-Icomponents/bsp/include', '-Icomponents/bsp/src',
            'tests/test_bsp_audio_recovery.c', 'components/bsp/src/bsp_es8311_sleep_check.c')

        if ($demoPresent) {
            foreach ($demo in @('audio', 'low_power', 'ble', 'ble_scan', 'wifi')) {
                Invoke-HostTest $compiler $testDir "test_demo_${demo}_runtime" @(
                    '-ffunction-sections', '-fdata-sections', '-Itests/demo_stubs', '-Imain',
                    "tests/test_demo_${demo}_runtime.c", '-Wl,--gc-sections')
            }
        }

        Invoke-PythonTest $python @('tests/test_battery_profile.py')
        if ($demoPresent) {
            Invoke-PythonTest $python @('tests/test_deep_sleep_contract.py')
            Invoke-PythonTest $python @('tests/test_key_wake_contract.py')
        }
        Invoke-PythonTest $python @('tests/test_check_repo.py')
        Invoke-PythonTest $python @('tests/test_check_glyphs.py')
        Invoke-PythonTest $python @('tests/test_verify_firmware.py')
        Invoke-PythonTest $python @('tests/test_archive_firmware.py')
        Invoke-PythonTest $python @('tests/test_install_passport_skills.py')

        Write-Output 'Host tests: PASS'
        if (-not $demoPresent) {
            Write-Output 'Baseline demo tests: SKIPPED (main/demo.h is absent; report them as not run)'
        }
        if ($actionlintSkipped) {
            Write-Output 'Static checks: PASS with actionlint SKIPPED (report it as not run)'
        }
    } finally {
        Remove-Item -LiteralPath $testDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}

function Resolve-IdfCommand {
    param([Parameter(Mandatory = $true)][string]$Python)
    if (Get-Command 'idf.py' -ErrorAction SilentlyContinue) {
        return @{ Executable = 'idf.py'; Prefix = @() }
    }
    if ($env:IDF_PATH) {
        $idfScript = Join-Path $env:IDF_PATH 'tools\idf.py'
        if (Test-Path -LiteralPath $idfScript -PathType Leaf) {
            return @{ Executable = $Python; Prefix = @($idfScript) }
        }
    }
    throw 'idf.py is not available; activate ESP-IDF 5.5.3 first.'
}

function Run-FirmwareChecks {
    $python = Resolve-Python
    $idf = Resolve-IdfCommand $python
    $buildDir = Join-Path ([System.IO.Path]::GetTempPath()) ("ai-passport-firmware-" + [guid]::NewGuid().ToString('N'))
    New-Item -ItemType Directory -Path $buildDir | Out-Null
    $previousDefaults = $env:SDKCONFIG_DEFAULTS

    try {
        $env:SDKCONFIG_DEFAULTS = Join-Path $script:RepoRoot 'sdkconfig.defaults'
        $sdkconfig = Join-Path $buildDir 'sdkconfig'
        Invoke-Checked $idf.Executable ($idf.Prefix + @('-B', $buildDir, '-D', "SDKCONFIG=$sdkconfig", 'build'))

        $fullBin = Join-Path $buildDir 'FoloToy-AI-Passport-full.bin'
        Invoke-Checked $idf.Executable ($idf.Prefix + @('-B', $buildDir, 'merge-bin', '-o', $fullBin))

        Invoke-PythonTest $python @('tools/verify_firmware.py', $buildDir)
        Invoke-PythonTest $python @('tools/archive_firmware.py', 'create', $buildDir,
            '--archive-root', (Join-Path $script:RepoRoot 'build\firmware'))

        $outputDir = Join-Path $script:RepoRoot 'build'
        New-Item -ItemType Directory -Force -Path $outputDir | Out-Null
        Copy-Item -LiteralPath $fullBin -Destination (Join-Path $outputDir 'FoloToy-AI-Passport-full.bin') -Force
        Write-Output 'Firmware build: PASS'
    } finally {
        $env:SDKCONFIG_DEFAULTS = $previousDefaults
        Remove-Item -LiteralPath $buildDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}

function Invoke-Main {
    Push-Location -LiteralPath $script:RepoRoot
    try {
        switch ($script:Mode) {
            '--all' {
                Run-StaticChecks
                Run-FirmwareChecks
            }
            '--static' {
                Run-StaticChecks
            }
            '--firmware' {
                Run-FirmwareChecks
            }
            { $_ -in @('-h', '--help') } {
                Write-Usage
                return 0
            }
            default {
                Write-Usage
                return 2
            }
        }
        return 0
    } finally {
        Pop-Location
    }
}

try {
    $exitCode = Invoke-Main
    exit $exitCode
} catch {
    Write-Error $_
    exit 1
}
