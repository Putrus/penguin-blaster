#!/bin/bash

if [ -z "$1" ]; then
   echo "Usage: ./build.sh [debug|release]"
   exit 1
fi

CONFIGURATION="$1"
PRESET="gcc-linux-x86_64-$CONFIGURATION"
EXE_DIR="build/$PRESET/"

cd "$EXE_DIR" || { echo "Failed to change directory to $EXE_DIR"; exit 1; }

./penguin-blaster
