[CmdletBinding()]
param(
    [string]$SdkRoot,
    [string]$CMake = 'cmake',
    [string]$Python = 'python',
    [string]$Configuration = 'Release',
    [string]$Toolset = 'ClangCL',
    [string]$BuildDirectory,
    [int]$Jobs = 1,
    [string]$CinemaExecutable
)
$ErrorActionPreference = 'Stop'
$oceanRoot = Split-Path -Parent $PSScriptRoot
if (!$SdkRoot) {
    $SdkRoot = Join-Path $oceanRoot 'build/2026/sdk'
}
if (!(Test-Path -LiteralPath (Join-Path $SdkRoot 'CMakeLists.txt') -PathType Leaf)) {
    throw "Extract the Cinema 4D 2026 extended SDK into '$SdkRoot' or pass -SdkRoot."
}
$SdkRoot = (Resolve-Path -LiteralPath $SdkRoot).Path

if (!$PSBoundParameters.ContainsKey('CinemaExecutable')) {
    $programFiles = if ($env:ProgramW6432) { $env:ProgramW6432 } else { $env:ProgramFiles }
    if ($programFiles) {
        $installedCinema = Join-Path $programFiles 'Maxon Cinema 4D 2026/Cinema 4D.exe'
        if (Test-Path -LiteralPath $installedCinema -PathType Leaf) {
            $CinemaExecutable = $installedCinema
        }
    }
}

$Python = (& $Python -c 'import sys; print(sys.executable)').Trim()
if ($LASTEXITCODE -ne 0) { throw 'Python 3 is required for the Maxon source processor.' }
$oceanBuild = if ($BuildDirectory) { $BuildDirectory } else { Join-Path $oceanRoot "build/$Toolset" }
New-Item -ItemType Directory -Path $oceanBuild -Force | Out-Null
$oceanCustomPaths = Join-Path $oceanBuild 'custom_paths.txt'
Set-Content -LiteralPath $oceanCustomPaths -Value ('MODULE ' + ($oceanRoot -replace '\\','/'))
& $CMake -S $SdkRoot -B $oceanBuild -G 'Visual Studio 17 2022' -A 'x64,version=10.0.20348.0' -T $Toolset "-DMAXON_SDK_CUSTOM_PATHS_FILE=$oceanCustomPaths" "-DPython3_EXECUTABLE=$Python" "-DMAXON_C4D_EXECUTABLE:FILEPATH=$CinemaExecutable"
if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }
& $CMake --build $oceanBuild --config $Configuration --target motion-squared-ocean --parallel $Jobs -- /p:CL_MPCount=$Jobs /nodeReuse:false
if ($LASTEXITCODE -ne 0) { throw 'Plugin compilation failed.' }
