# MyGTWmap — C++ mobile 3D map

This is a native C++ game prototype, not an HTML website.

## Current prototype
- C++17 and Raylib 5.5.
- One flat terrain, 20,000 × 20,000 world units.
- Free 3D camera with look, movement and vertical travel.
- Touch sticks for mobile input; keyboard/mouse for desktop testing.
- Repeating UV coordinates for a tiled ground texture.

## Desktop build
Install CMake and a C++ compiler, then run:
    cmake -S . -B build
    cmake --build build --config Release

Run the executable from the repository root so relative asset paths resolve.

## GTA SA grass texture
Put the source texture at:
    assets/grass4dirtyb.png

The program repeats that image over the terrain. The original GTA SA image is not included in this repository yet; the game displays a warning if the file is absent. This avoids pretending an unverified external URL is a bundled asset.

## Android
The source uses Raylib input APIs suitable for touch controls. Android APK packaging still requires an Android NDK/SDK project wrapper and a verified texture asset; this commit replaces the browser prototype with the actual C++ game source and build definition.
