[CmdletBinding()]
param(
    [ValidateSet('R21', 'R23', 'R25', '2023', '2024', '2025')]
    [string]$Target = 'R25',
    [string]$SdkRoot,
    [string]$MSBuild = 'MSBuild.exe',
    [ValidateSet('v141', 'v142', 'v143')]
    [string]$Toolset,
    [string]$WindowsSdkVersion,
    [ValidateRange(1, 16)]
    [int]$Jobs = 1
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
if (!$Toolset) {
    $Toolset = if ($Target -eq 'R21') { 'v141' } else { 'v142' }
}
if (!$SdkRoot) { $SdkRoot = Join-Path $projectRoot "build/$Target/sdk" }
$SdkRoot = (Resolve-Path -LiteralPath $SdkRoot).Path
$projectTool = Join-Path $sdkRoot 'tools/projecttool/kernel_app_64bit.exe'
$abiByTarget = @{
    R21 = 21014
    R23 = 23004
    R25 = 25004
    '2023' = 2022901
    '2024' = 2023904
    '2025' = 2025000
}
$abi = $abiByTarget[$Target]
$abiHeader = Join-Path $sdkRoot 'frameworks/core.framework/source/maxon/apibase.h'
if ($Target -eq '2025') {
    $abiHeader = Join-Path $sdkRoot 'frameworks/core.framework/source/maxon/apibase_version.h'
}
if (!(Test-Path -LiteralPath $projectTool -PathType Leaf) -or
    !(Test-Path -LiteralPath $abiHeader -PathType Leaf) -or
    !(Select-String -LiteralPath $abiHeader -Pattern "^#define MAXON_API_ABI_VERSION $abi\s*$" -Quiet)) {
    throw "Extract the official Maxon $Target extended C++ SDK into $SdkRoot first."
}

if ($Toolset -eq 'v143' -and $Target -in @('R21', 'R23')) {
    $factoryHeader = Join-Path $SdkRoot 'frameworks/core.framework/source/maxon/objectbase.h'
    $headerText = [IO.File]::ReadAllText($factoryHeader)
    $factoryProbe = 'template <typename I> struct VirtualCreate<I, decltype(I::Create())>'
    $typedFactoryProbe = 'template <typename I> struct VirtualCreate<I, std::enable_if_t<std::is_same<decltype(&I::Create), I* (*)()>::value, I*>>'
    if ($headerText.Contains($factoryProbe)) {
        [IO.File]::WriteAllText($factoryHeader, $headerText.Replace($factoryProbe, $typedFactoryProbe))
    }
}

$pluginsRoot = Join-Path $sdkRoot 'plugins'
$pluginRoot = Join-Path $pluginsRoot 'motion-squared-ocean'
$solutionRoot = Join-Path $pluginsRoot 'project'
New-Item -ItemType Directory -Path $solutionRoot, (Join-Path $pluginRoot 'project') -Force | Out-Null
foreach ($tree in @('source', 'res')) {
    $stagedTree = Join-Path $pluginRoot $tree
    if (Test-Path -LiteralPath $stagedTree) {
        $staged = Get-Item -LiteralPath $stagedTree
        if ($staged.FullName -ne [IO.Path]::GetFullPath($stagedTree) -or
            ($staged.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
            throw "Unexpected staging path: $stagedTree"
        }
        Remove-Item -LiteralPath $stagedTree -Recurse -Force
    }
    Copy-Item -LiteralPath (Join-Path $projectRoot $tree) -Destination $pluginRoot -Recurse
}
Copy-Item -LiteralPath (Join-Path $projectRoot 'project/projectdefinition.txt') -Destination (Join-Path $pluginRoot 'project') -Force
Copy-Item -LiteralPath (Join-Path $projectRoot 'project/framework_registration-projecttool.cpp') -Destination (Join-Path $pluginRoot 'source/framework_registration.cpp') -Force
if ($abi -lt 2025000) {
    $declarationPath = Join-Path $pluginRoot 'source/OceanSimulation/OceanSimulation_decl.h'
    $declaration = [IO.File]::ReadAllText($declarationPath)
    $moduleAttribute = ', MAXON_IMPLEMENTATION_MODULE("net.motionsquared.ocean")'
    if ([regex]::Matches($declaration, [regex]::Escape($moduleAttribute)).Count -ne 2) {
        throw 'The staged interface declarations do not have the expected module attributes.'
    }
    [IO.File]::WriteAllText($declarationPath, $declaration.Replace($moduleAttribute, ''))
}
Set-Content -LiteralPath (Join-Path $solutionRoot 'projectdefinition.txt') -Encoding ascii -Value @(
    'Platform=Win64',
    'Type=Solution',
    'Solution=plugins/motion-squared-ocean'
)

$toolArguments = 'g_updateproject="{0}" g_disableConsoleOutput=true' -f $sdkRoot
$generator = Start-Process -FilePath $projectTool -ArgumentList $toolArguments -WorkingDirectory $sdkRoot -WindowStyle Hidden -Wait -PassThru
if ($generator.ExitCode -ne 0) { throw "The $Target Project Tool failed." }

$solution = Join-Path $solutionRoot 'plugins.sln'
$buildArguments = @(
    $solution, '/t:Build', '/p:Configuration=Release', '/p:Platform=x64',
    "/p:PlatformToolset=$Toolset", "/p:CL_MPCount=$Jobs", '/m:1', '/nodeReuse:false', '/verbosity:minimal'
)
if ($WindowsSdkVersion) { $buildArguments += "/p:WindowsTargetPlatformVersion=$WindowsSdkVersion" }
$previousCompilerOptions = $env:_CL_
$previousLinkerOptions = $env:_LINK_
try {
    $env:_CL_ = ('{0} /d1trimfile:"{1}"' -f $previousCompilerOptions, $SdkRoot).Trim()
    $env:_LINK_ = ('{0} /PDBALTPATH:motion-squared-ocean.pdb' -f $previousLinkerOptions).Trim()
    & $MSBuild @buildArguments
    if ($LASTEXITCODE -ne 0) { throw "The Cinema 4D $Target build failed." }
} finally {
    $env:_CL_ = $previousCompilerOptions
    $env:_LINK_ = $previousLinkerOptions
}
