# OpenGL Project

## Overview
C/C++ project using openGL 1.2 and SDL 2  
Main goal is(was) to escape in the UFO by jumping over the boxes.

## Controls
z : up  
q : left  
d: right  
s: down  
space : jump  
Use the mouse to move  

## Build
### Prerequisite
MinGW

### Build command
mingw32-make

## Launching the game
Release/game.exe

## Browser version
`web/` holds a WebGL port of the game that runs in any browser, including on phones (touch controls).
The scene in `web/scene.json` is recorded from the C++ drawing code by `web/tools/capture.cpp`, so it matches the native game.
It adds a walk mode with gravity and jumping: get past the fence and step into the UFO's beam to escape.

- Rebuild after changing the scene: `web/tools/build.sh` (Linux; needs g++, libglu1-mesa-dev, libsdl2-dev, imagemagick, pngquant)
- Play locally: `python3 -m http.server --directory web`, then open http://localhost:8000
