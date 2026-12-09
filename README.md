# MyGTWmap — native C++ 3D game map

This is a native C++ game prototype (not a website), built with Raylib 5.5.

## Included
- A 20,000 × 20,000 flat terrain.
- Free 3D camera and mobile touch movement/look controls.
- Keyboard and mouse controls for desktop testing.
- Original GTA San Andreas texture `grass4dirtyb` from `mountainsfs.txd`, downloaded automatically by CMake into `assets/grass4dirtyb.png`.

## Build
Install CMake and a C++ compiler, then run:

    cmake -S . -B build
    cmake --build build --config Release

CMake downloads the grass texture from the Prineside GTA SA texture archive during configuration. An internet connection is required for the first configure. Run the game from the repository root so the relative asset path resolves.

Texture source: https://dev.prineside.com/en/gtasa_samp_game_texture/view/mountainsfs/
Direct image used by the build: https://files.prineside.com/gtasa_samp_game_texture/png/mountainsfs.grass4dirtyb.png

## Android
The game source is C++ and uses Raylib touch APIs. Packaging an Android APK still requires an Android NDK/SDK build setup; this repository currently contains the native game source and CMake project.
