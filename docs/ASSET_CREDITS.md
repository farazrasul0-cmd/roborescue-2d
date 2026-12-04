# Asset credits

All current artwork is original project code: the pixel sprite atlas is generated once at runtime by `src/core/Art.cpp`; the bitmap letters and repeated parallax silhouettes are drawn by `src/core/Game.cpp`. No externally sourced image, font, audio or background file is required. The three production text maps and two regression maps were authored for RoboRescue. No commercial game characters or third-party asset packs are included.

SFML 2.6.0 is a statically linked code dependency pinned to source commit `11b73743c42cf7ecd7c596ba83fdbf1150ffa96c` in CMake. The ZIP includes this notice, the executable, maps and app-local Visual C++ runtime DLLs. There are no separate texture or font files: the pixels are embedded as drawing code and assembled into an SFML texture at startup. If external assets are added later, record creator, source URL, license and modifications here before use.
