#!/bin/bash
set -e

if [ -z "$1" ]; then
   echo "Usage: ./run.sh [debug|release]"
   exit 1
fi

CONFIGURATION="$(echo "$1" | tr '[:upper:]' '[:lower:]')"
PRESET="linux-$CONFIGURATION"
EXE_DIR="build/$PRESET"

if [ ! -f "$EXE_DIR/penguin-blaster" ]; then
   echo "Error: Executable not found at $EXE_DIR/penguin-blaster"
   echo "Please build the project first: ./scripts/linux/build.sh $CONFIGURATION"
   exit 1
fi

cd "$EXE_DIR"
./penguin-blaster
