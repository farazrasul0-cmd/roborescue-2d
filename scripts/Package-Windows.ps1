param(
    [string]$PackageName = 'RoboRescue-v1.0.0-Windows-x64',
    [string]$LaunchGuide = 'docs/LAUNCH.txt'
)
$ErrorActionPreference = 'Stop'

$package = Join-Path 'package' $PackageName
$executable = 'build/bin/Release/roborescue.exe'
if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) {
    throw "Release executable missing: $executable"
}

if (Test-Path $package) { throw "Use an empty output location for $package" }
New-Item -ItemType Directory -Path $package | Out-Null
Copy-Item -LiteralPath $executable -Destination $package
Copy-Item -LiteralPath $LaunchGuide -Destination (Join-Path $package 'LAUNCH.txt')
$bin = 'build/bin/Release'
Copy-Item -LiteralPath "$bin/assets" -Destination $package -Recurse
# Only production maps and textures used by the active renderer ship in v1.0.0.
foreach ($legacy in @('maps/laboratory.txt','maps/mission_lab.txt','sprites/rescue/survivor_v2.png')) {
    $path = Join-Path $package "assets/$legacy"
    if (Test-Path -LiteralPath $path) { Remove-Item -LiteralPath $path }
}
Copy-Item -LiteralPath "$bin/openal32.dll","$bin/SFML-LICENSE.md",'docs/OpenAL-LGPL-2.1.txt',
    'docs/ASSET_CREDITS.md','docs/KNOWN_LIMITATIONS.md', 'VERSION.txt' -Destination $package
if (Test-Path "$package/assets/shaders") { throw "Unexpected custom shader resources" }
Copy-Item -LiteralPath 'scripts/Practice.cmd' -Destination $package
Copy-Item -LiteralPath 'docs/CONTROLS.txt' -Destination (Join-Path $package 'CONTROLS.txt')
foreach ($file in @('maps/level1_laboratory.txt','maps/level2_factory.txt','maps/level3_control.txt',
    'fonts/OFL-Liberation.txt','fonts/LiberationSans-Regular.ttf',
    'sprites/player/FRAMES.txt','sprites/rescue/RESTRAINT_FRAMES.txt','sprites/enemies/SECURITY.txt')) {
    if (!(Test-Path -LiteralPath (Join-Path $package "assets/$file") -PathType Leaf)) { throw "Missing $file" }
}
foreach ($cue in @('jump','land','energy','rescue','damage','warning','dash','emp','complete',
    'repair','laboratory','factory','control','terminal','shutdown','dock','victory','sweep','lock',
    'discharge','alert','barrier','core')) {
    if ((Get-Item "$package/assets/audio/$cue.wav").Length -le 44) { throw "Empty $cue" }
}
$sha = (& git rev-parse HEAD).Trim()
if ($LASTEXITCODE -ne 0 -or $sha -notmatch '^[0-9a-f]{40}$') {
    throw 'Cannot identify checked-out source commit'
}
Set-Content -LiteralPath (Join-Path $package 'BUILD-COMMIT.txt') -Value $sha -Encoding ascii

# Microsoft's app-local VC runtime comes from the redistributable directory,
# never the compiler tools directory or arbitrary System32 copies.
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path -LiteralPath $vswhere)) { throw 'vswhere.exe not found' }
$vsRoot = (& $vswhere -latest -products '*' -property installationPath).Trim()
if (-not $vsRoot) { throw 'Visual Studio installation not found' }
$redistRoot = Join-Path $vsRoot 'VC/Redist/MSVC'
$crt = Get-ChildItem -LiteralPath $redistRoot -Directory |
    Sort-Object Name -Descending |
    ForEach-Object { Join-Path $_.FullName 'x64/Microsoft.VC143.CRT' } |
    Where-Object { Test-Path -LiteralPath $_ -PathType Container } |
    Select-Object -First 1
if (-not $crt) { throw 'x64 Microsoft.VC143.CRT redistributable directory not found' }
$runtimeFiles = @(Get-ChildItem -LiteralPath $crt -Filter '*.dll' -File)
if ($runtimeFiles.Count -eq 0) { throw 'No redistributable VC runtime DLLs found' }
$runtimeFiles | Copy-Item -Destination $package

$toolsRoot = Join-Path $vsRoot 'VC/Tools/MSVC'
$dumpbin = Get-ChildItem -LiteralPath $toolsRoot -Directory |
    Sort-Object Name -Descending |
    ForEach-Object { Join-Path $_.FullName 'bin/Hostx64/x64/dumpbin.exe' } |
    Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
    Select-Object -First 1
if (-not $dumpbin) { throw 'dumpbin.exe not found for dependency audit' }
$imports = @(& $dumpbin /dependents $executable |
    ForEach-Object { if ($_ -match '^\s*([A-Za-z0-9_.-]+\.dll)\s*$') { $Matches[1] } } |
    Sort-Object -Unique)
if ($LASTEXITCODE -ne 0 -or $imports.Count -eq 0) { throw 'Cannot inspect executable imports' }

$systemDlls = @(
    'KERNEL32.dll', 'USER32.dll', 'GDI32.dll', 'ADVAPI32.dll',
    'SHELL32.dll', 'OLE32.dll', 'OLEAUT32.dll', 'IMM32.dll',
    'WINMM.dll', 'OPENGL32.dll', 'UCRTBASE.dll', 'WS2_32.dll',
    'COMDLG32.dll', 'SHLWAPI.dll', 'SETUPAPI.dll', 'DWMAPI.dll',
    'RPCRT4.dll', 'VERSION.dll', 'COMCTL32.dll', 'MSVCRT.dll',
    'NTDLL.dll', 'CRYPT32.dll', 'BCRYPT.dll', 'DXGI.dll',
    'D3D11.dll', 'D3D9.dll', 'IPHLPAPI.dll', 'SECUR32.dll'
)
foreach ($dependency in $imports) {
    if (Test-Path -LiteralPath (Join-Path $package $dependency) -PathType Leaf) { continue }
    if ($systemDlls -contains $dependency -or $dependency -match '^api-ms-win-') { continue }
    throw "Unpackaged, unrecognized DLL dependency: $dependency"
}

$audit = @(
    "Source commit: $sha"
    'Target: Windows x64 Release, SFML 2.6.0 statically linked'
    'VC runtime source: Visual Studio x64 Microsoft.VC143.CRT redistributable directory'
    'Campaign uses the replaceable OpenAL Soft DLL from the pinned SFML x64 distribution.'

    'Direct executable imports (dumpbin /dependents):'
    $imports
    'System DLLs and Universal CRT are supplied by a supported Windows installation.'
    'SFML is statically linked. v1.0.0 uses direct SFML drawing without custom GLSL and includes AI-assisted PNG artwork and an OFL-licensed Liberation Sans font.'
)
Set-Content -LiteralPath (Join-Path $package 'DEPENDENCIES.txt') -Value $audit -Encoding utf8

$files = @(Get-ChildItem -LiteralPath $package -File -Recurse | Sort-Object FullName)
$packageRoot = (Resolve-Path -LiteralPath $package).Path
$checksums = $files | ForEach-Object {
    $hash = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
    $relative = $_.FullName.Substring($packageRoot.Length + 1).Replace('\', '/')
    "$hash  $relative"
}
Set-Content -LiteralPath (Join-Path $package 'SHA256SUMS.txt') -Value $checksums -Encoding ascii
$files = @(Get-ChildItem -LiteralPath $package -File -Recurse)
if (-not ($files.Name -contains 'roborescue.exe')) { throw 'Package is missing executable' }
Write-Host "Packaged source commit $sha with $($runtimeFiles.Count) app-local VC runtime DLLs"
$files | Select-Object Name, Length | Format-Table -AutoSize
