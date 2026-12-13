#!/bin/bash
set -e

if [ -z "$1" ]; then
   echo "Usage: ./build.sh [debug|release]"
   exit 1
fi

CONFIGURATION="$(echo "$1" | tr '[:upper:]' '[:lower:]')"
if [ "$CONFIGURATION" != "debug" ] && [ "$CONFIGURATION" != "release" ]; then
   echo "Invalid configuration: $1. Valid options: debug, release"
   exit 1
fi

PRESET="macos-$CONFIGURATION"

cmake --preset="$PRESET"
cmake --build --preset="$PRESET"

echo "Build finished successfully!"
