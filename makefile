SOURCES = src/*.cpp\
	 src/Camera/*.cpp\
	 src/Character/*.cpp\
	 src/Field/*.cpp\
	 src/Landmark/*.cpp\
	 src/Objects/*.cpp\
	 src/Scenario/Step-1-Flying-Saucer/*.cpp\
	 src/Textures/*.cpp

ifeq ($(OS),Windows_NT)
# Windows (MinGW): headers and libraries bundled in ./include and ./lib
INCLUDES = -I ./include
LIBRARY_PATH = -L./lib
LIBS = -lmingw32 -lopengl32 -lglu32 -lglew32 -lfreeglut -lSDL2 -lSDL2_mixer -lSDL2_image
TARGET = ./Release/game.exe
else
# Linux: system packages, e.g. on Debian/Ubuntu:
#   sudo apt install g++ make libsdl2-dev libsdl2-mixer-dev libsdl2-image-dev freeglut3-dev libglew-dev libglu1-mesa-dev
INCLUDES =
LIBRARY_PATH =
LIBS = -lGL -lGLU -lGLEW -lglut -lSDL2 -lSDL2_mixer -lSDL2_image
TARGET = ./Release/game
endif

all: build-and-run

ifeq ($(OS),Windows_NT)
copy-textures:
	xcopy "src\Textures\textures" Release\textures /E/H/Y

copy-sounds:
	xcopy "src\Sound" Release\sounds /E/H/Y
else
copy-textures:
	mkdir -p Release/textures && cp -r src/Textures/textures/. Release/textures/

copy-sounds:
	mkdir -p Release/sounds && cp -r src/Sound/. Release/sounds/
endif

build-and-copy: copy-textures copy-sounds build

build:
ifneq ($(OS),Windows_NT)
	mkdir -p Release
endif
	g++ ${INCLUDES} ${LIBRARY_PATH} -o ${TARGET} ${SOURCES} ${LIBS}

run:
	${TARGET}

build-and-run: build run
