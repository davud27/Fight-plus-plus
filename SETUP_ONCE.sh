#!/bin/bash
# Installs raylib (the graphics library this project uses) on Ubuntu 24.04.
# Builds a pinned raylib release from source and installs it to /usr/local.
set -e

RAYLIB_VERSION=5.5

if pkg-config --exists raylib; then
  echo "raylib already installed ($(pkg-config --modversion raylib)), skipping."
  exit 0
fi

# build tools + raylib's dependencies (from raylib's Linux build instructions)
sudo apt-get update
sudo apt-get install -y build-essential cmake git pkg-config \
  libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev \
  libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev \
  libxkbcommon-dev

TMP_DIR=$(mktemp -d)
git clone --depth 1 --branch "$RAYLIB_VERSION" \
  https://github.com/raysan5/raylib.git "$TMP_DIR/raylib"
cmake -S "$TMP_DIR/raylib" -B "$TMP_DIR/raylib/build" \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLES=OFF
cmake --build "$TMP_DIR/raylib/build" -j"$(nproc)"
sudo cmake --install "$TMP_DIR/raylib/build"
sudo ldconfig
rm -rf "$TMP_DIR"

echo "raylib $RAYLIB_VERSION installed."
