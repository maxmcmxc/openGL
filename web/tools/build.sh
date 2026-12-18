#!/usr/bin/env bash
# Rebuilds the browser version in web/ from the C++ scene.
# Needs (Debian/Ubuntu): g++ libglu1-mesa-dev libsdl2-dev imagemagick pngquant
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SRC="$ROOT/src"; WEB="$ROOT/web"; TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# 1. Record the geometry drawn by the original code (capture.cpp replaces the GL calls).
g++ -w -rdynamic -I"$SRC" -o "$TMP/capture" "$WEB/tools/capture.cpp" \
  "$SRC/declarations.cpp" "$SRC/Field/field.cpp" "$SRC/Objects/objects.cpp" \
  "$SRC/Character/character.cpp" "$SRC/Scenario/Step-1-Flying-Saucer/saucer.cpp" -lGLU -lSDL2
(cd "$TMP" && ./capture) && cp "$TMP/scene.json" "$WEB/scene.json"

# 2. Convert the textures to browser formats (the face photo is replaced by a drawn face in index.html).
T="$SRC/Textures/textures"; mkdir -p "$WEB/tex"
for p in caisse:caisse.tga:jpg sand40:sand40.bmp:jpg sand41:sand41.tga:jpg sol:sol.bmp:jpg rock:rock.png:png \
         grass:grass.tga:jpg fence2:fence2.png:png fence4:fence4.png:png soucoupe:soucoupe.bmp:jpg \
         halo:halo.bmp:png grind:grind.bmp:jpg; do
  IFS=: read -r name file ext <<<"$p"
  convert "$T/$file[0]" -resize '512x512>' -quality 85 "$WEB/tex/$name.$ext"
  if [ "$ext" = png ] && [ "$name" != halo ]; then pngquant --force --quality 60-85 --output "$WEB/tex/$name.png" "$WEB/tex/$name.png"; fi
done
echo "Done. Serve web/ with any static server, e.g.: python3 -m http.server --directory web"
