# Reproduce the build

Use Windows x64 and Visual Studio 2022 with Desktop development with C++, the Windows SDK and x64 tools. Install Git, CMake 3.21+ and Python 3.9+ on PATH. Extract the entire source ZIP, including dotfiles. Start Developer PowerShell for VS 2022 in the folder containing CMakeLists.txt. Use a fresh build directory.

The first configure requires internet access to fetch SFML 2.6.0 at 11b73743c42cf7ecd7c596ba83fdbf1150ffa96c. CMake builds static SFML and copies the OpenAL DLL. The post-build Python generator produces the PCM files from the source recipes. No Python package is needed for these commands.

~~~powershell
python scripts/validate_maps.py
python scripts/test_validate_maps.py
python scripts/test_course_gate.py
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON -DROBORESCUE_CUSTOM_SHADER=OFF
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure --no-tests=error
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure --no-tests=error
.\build\bin\Release\roborescue.exe --check-assets
.\build\bin\Release\roborescue.exe
~~~

Use the Debug folder instead to run that configuration. Audio and images stay next to the executable under assets. To exercise only simulation and layout on Linux with GCC and CMake, use the following commands.

~~~sh
cmake -S . -B build-sim -DBUILD_TESTING=ON -DROBORESCUE_BUILD_GAME=OFF
cmake --build build-sim --parallel
ctest --test-dir build-sim --output-on-failure --no-tests=error
~~~

For the optional Lecture 8 example, use a separate Python environment and run `python -m pip install pgzero==1.2.1` and `python scripts/course_gate_demo.py`. Move with the arrow keys. The game itself has no Pygame dependency.

## Identifying a build

BUILD-COMMIT.txt records the integration revision. VERSION.txt records the approved game baseline. Check an extracted archive in PowerShell before running or editing files.

~~~powershell
Get-Content SHA256SUMS.txt | ForEach-Object {
    $expected, $file = $_ -split '  ', 2
    if ((Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $expected) {
        throw "Checksum mismatch for $file"
    }
}
~~~

The release workflow requires a Git checkout to stamp the revision and stage the exact tracked source. A source ZIP needs no Git history for compilation. The packaging scripts require Git history and Windows build outputs. Use the workflow for distribution. Reproducibility here means pinned game source, dependency revision and build procedure. Toolchain versions, timestamps and linker output can change the resulting binary hash.
