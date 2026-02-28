[CmdletBinding()]
param(
    [ValidateSet('x64')]
    [string] $Target = 'x64',
    [ValidateSet('Debug', 'RelWithDebInfo', 'Release', 'MinSizeRel')]
    [string] $Configuration = 'RelWithDebInfo',
    [ValidateSet('auto', 'vs18', 'ninja')]
    [string] $Generator = 'auto'
)

$ErrorActionPreference = 'Stop'

if ( $DebugPreference -eq 'Continue' ) {
    $VerbosePreference = 'Continue'
    $InformationPreference = 'Continue'
}

if ( $env:CI -eq $null ) {
    throw "Build-Windows.ps1 requires CI environment"
}

if ( ! ( [System.Environment]::Is64BitOperatingSystem ) ) {
    throw "A 64-bit system is required to build the project."
}

if ( $PSVersionTable.PSVersion -lt '7.2.0' ) {
    Write-Warning 'The obs-studio PowerShell build script requires PowerShell Core 7. Install or upgrade your PowerShell version: https://aka.ms/pscore6'
    exit 2
}

function Build {
    trap {
        Pop-Location -Stack BuildTemp -ErrorAction 'SilentlyContinue'
        Write-Error $_
        Log-Group
        exit 2
    }

    $ScriptHome = $PSScriptRoot
    $ProjectRoot = Resolve-Path -Path "$PSScriptRoot/../.."

    $UtilityFunctions = Get-ChildItem -Path $PSScriptRoot/utils.pwsh/*.ps1 -Recurse

    foreach($Utility in $UtilityFunctions) {
        Write-Debug "Loading $($Utility.FullName)"
        . $Utility.FullName
    }

    Push-Location -Stack BuildTemp
    Ensure-Location $ProjectRoot

    $ConfigurePreset = "windows-ci-${Target}"
    $BuildPreset = "windows-${Target}"

    if ( $Generator -eq 'ninja' ) {
        $ConfigurePreset = "windows-ci-${Target}-ninja"
        $BuildPreset = "windows-${Target}-ninja"
    }

    $HasVS18 = $false

    $VsWhereCandidates = @(
        "${Env:ProgramFiles(x86)}\\Microsoft Visual Studio\\Installer\\vswhere.exe",
        "${Env:ProgramFiles}\\Microsoft Visual Studio\\Installer\\vswhere.exe"
    )

    $VsWhere = $VsWhereCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
    if ( $VsWhere ) {
        $VsInstalls = & $VsWhere -products * -format json | ConvertFrom-Json
        foreach ( $Install in $VsInstalls ) {
            if ( $Install.installationVersion -like '18.*' ) {
                $HasVS18 = $true
                break
            }
        }
    } else {
        $Vs18Roots = @(
            "${Env:ProgramFiles}\\Microsoft Visual Studio\\18\\Community",
            "${Env:ProgramFiles}\\Microsoft Visual Studio\\18\\Professional",
            "${Env:ProgramFiles}\\Microsoft Visual Studio\\18\\Enterprise",
            "${Env:ProgramFiles}\\Microsoft Visual Studio\\18\\BuildTools"
        )

        foreach ( $Vs18Root in $Vs18Roots ) {
            if ( Test-Path "${Vs18Root}\\Common7\\IDE\\devenv.exe" -or Test-Path "${Vs18Root}\\VC\\Auxiliary\\Build\\vcvars64.bat" ) {
                $HasVS18 = $true

                $VsCmake = "${Vs18Root}\\Common7\\IDE\\CommonExtensions\\Microsoft\\CMake\\CMake\\bin"
                if ( Test-Path "${VsCmake}\\cmake.exe" ) {
                    $env:PATH = "${VsCmake};${env:PATH}"
                }
                break
            }
        }
    }

    if ( -not $HasVS18 ) {
        throw "Visual Studio 18 is required to build this project on Windows."
    }

    $CmakeArgs = @('--preset', $ConfigurePreset)
    $CmakeBuildArgs = @('--build')
    $CmakeInstallArgs = @()

    if ( $DebugPreference -eq 'Continue' ) {
        $CmakeArgs += ('--debug-output')
        $CmakeBuildArgs += ('--verbose')
        $CmakeInstallArgs += ('--verbose')
    }

    $CmakeBuildArgs += @(
        '--preset', $BuildPreset
        '--config', $Configuration
        '--parallel'
    )

    if ( $BuildPreset -notlike '*-ninja' ) {
        $CmakeBuildArgs += @('--', '/consoleLoggerParameters:Summary', '/noLogo')
    }

    $CmakeInstallArgs += @(
        '--install', "build_${Target}"
        '--prefix', "${ProjectRoot}/release/${Configuration}"
        '--config', $Configuration
    )

    Log-Group "Configuring ${ProductName}..."
    Invoke-External cmake @CmakeArgs

    Log-Group "Building ${ProductName}..."
    Invoke-External cmake @CmakeBuildArgs

    Log-Group "Installing ${ProductName}..."
    Invoke-External cmake @CmakeInstallArgs

    Pop-Location -Stack BuildTemp
    Log-Group
}

Build
