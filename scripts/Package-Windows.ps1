param(
    [string]$PackageName = 'RoboRescue-Phase1-Windows-x64',
    [string]$LaunchGuide = 'docs/PHASE1_WINDOWS_LAUNCH.txt'
)
$ErrorActionPreference = 'Stop'

$package = Join-Path 'package' $PackageName
$executable = 'build/bin/Release/roborescue.exe'
if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) {
    throw "Release executable missing: $executable"
}

New-Item -ItemType Directory -Path $package -Force | Out-Null
Copy-Item -LiteralPath $executable -Destination $package
Copy-Item -LiteralPath $LaunchGuide -Destination (Join-Path $package 'LAUNCH.txt')
if ($PackageName -like 'RoboRescue-Phase2*-Windows-x64' -or
    $PackageName -eq 'RoboRescue-Phase3-Windows-x64' -or
    $PackageName -eq 'RoboRescue-Phase4-Windows-x64' -or
    $PackageName -like 'RoboRescue-Phase4.1*-Windows-x64') {
    New-Item -ItemType Directory -Path (Join-Path $package 'assets/maps') -Force | Out-Null
    $maps = @('laboratory.txt')
    if ($PackageName -eq 'RoboRescue-Phase3-Windows-x64') { $maps += 'mission_lab.txt' }
    if ($PackageName -eq 'RoboRescue-Phase4-Windows-x64' -or
        $PackageName -like 'RoboRescue-Phase4.1*-Windows-x64') {
        $maps += @('mission_lab.txt', 'level1_laboratory.txt', 'level2_factory.txt', 'level3_control.txt')
        Copy-Item -LiteralPath 'docs/ASSET_CREDITS.md' -Destination (Join-Path $package 'ASSET_CREDITS.md')
    }
    foreach ($map in $maps) {
        $builtMap = Join-Path 'build/bin/Release/assets/maps' $map
        if (-not (Test-Path -LiteralPath $builtMap -PathType Leaf)) {
            throw "Built game map missing: $builtMap"
        }
        Copy-Item -LiteralPath $builtMap -Destination (Join-Path $package 'assets/maps' $map)
    }
    if ($PackageName -like 'RoboRescue-Phase4.1*-Windows-x64') {
        $visualDirectories = @('backgrounds', 'fonts', 'sprites', 'tilesets', 'shaders')
        if ($PackageName -notlike '*Phase4.1B*' -and $PackageName -notlike '*Phase4.1C*' -and
            $PackageName -notlike '*Phase4.1E*') {
            $visualDirectories += 'effects'
        }
        if ($PackageName -like '*Phase4.1E*') {
            $visualDirectories += 'audio'
            Copy-Item -LiteralPath 'build/bin/Release/openal32.dll','build/bin/Release/SFML-LICENSE.md','docs/OpenAL-LGPL-2.1.txt' -Destination $package
            foreach ($cue in @('jump','land','energy','rescue','damage','warning','dash','emp','complete','repair','laboratory','factory','control','terminal','shutdown','dock','victory','sweep','lock','discharge')) {
                if ((Get-Item "build/bin/Release/assets/audio/$cue.wav").Length -le 44) {
                    throw "Empty audio file: $cue"
                }
            }
        }
        foreach ($directory in $visualDirectories) {
            $source = Join-Path 'build/bin/Release/assets' $directory
            if (-not (Test-Path -LiteralPath $source -PathType Container)) {
                throw "Built visual asset directory missing: $source"
            }
            Copy-Item -LiteralPath $source -Destination (Join-Path $package 'assets') -Recurse
        }
        $requiredAssets = if ($PackageName -like '*Phase4.1B*' -or
                              $PackageName -like '*Phase4.1C*' -or
                              $PackageName -like '*Phase4.1E*') {
            @('backgrounds/laboratory_plate.png', 'backgrounds/laboratory_machinery_v2.png',
              'sprites/player/rescue_unit_v2.png', 'sprites/player/FRAMES.txt',
              'tilesets/laboratory_terrain_v2.png', 'shaders/laboratory_composite.frag',
              'fonts/LiberationSans-Regular.ttf')
        } else {
            @('backgrounds/laboratory_plate.png', 'sprites/player/rescue_unit.png',
              'tilesets/laboratory_steel.png', 'fonts/LiberationSans-Regular.ttf')
        }
        foreach ($required in $requiredAssets) {
            if (-not (Test-Path -LiteralPath (Join-Path (Join-Path $package 'assets') $required) -PathType Leaf)) {
                throw "Required Level 1 visual asset missing: $required"
            }
        }
        if ($PackageName -like '*Phase4.1E*') {
            foreach ($required in @('backgrounds/factory.png','backgrounds/control.png','sprites/enemies/security.png',
                                   'sprites/enemies/SECURITY.txt','sprites/rescue/restrained_survivor.png',
                                   'sprites/rescue/RESTRAINT_FRAMES.txt')) {
                if (-not (Test-Path -LiteralPath (Join-Path (Join-Path $package 'assets') $required) -PathType Leaf)) {
                    throw "Required interactive rescue asset missing: $required"
                }
            }
        }
    }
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
    "VC runtime source: $crt"
    'Campaign uses the replaceable OpenAL Soft DLL from the pinned SFML x64 distribution.'

    'Direct executable imports (dumpbin /dependents):'
    $imports
    'System DLLs and Universal CRT are supplied by a supported Windows installation.'
    'SFML is statically linked. Phase 4.1 includes original PNG artwork and an OFL-licensed Liberation Sans font.'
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
