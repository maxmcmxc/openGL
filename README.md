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
### Windows
Prerequisite: MinGW

Build command: `mingw32-make`

### Linux
Prerequisites (Debian/Ubuntu):  
`sudo apt install g++ make libsdl2-dev libsdl2-mixer-dev libsdl2-image-dev freeglut3-dev libglew-dev libglu1-mesa-dev`

Build command: `make build-and-copy` (copies textures and sounds next to the binary)

## Launching the game
Windows: Release/game.exe  
Linux: ./Release/game (or `make run`)
