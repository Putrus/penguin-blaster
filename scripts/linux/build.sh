#!/bin/bash

if [ -z "$1" ]; then
   echo "Usage: ./build.sh [debug|release]"
   exit 1
fi

CONFIGURATION="$1"
PRESET="gcc-linux-x86_64-$CONFIGURATION"

if [ ! -f "vcpkg/scripts/buildsystems/vcpkg.cmake" ]; then
   git submodule update --init --recursive
fi

cmake --preset="$PRESET"
if [ $? -ne 0 ]; then
   echo "CMake configuration failed!"
   exit $?
fi

cmake --build --preset="$PRESET"
if [ $? -ne 0 ]; then
   echo "CMake build failed!"
   exit $?
fi

DATA_DESTINATION="build/$PRESET/"

rm -rf "$DATA_DESTINATION/data"
cp -r data "$DATA_DESTINATION"