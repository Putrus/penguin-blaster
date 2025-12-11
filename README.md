# Platformer

# Build

## CMake
The minimum required version is 3.6. 

### Windows
```
scripts\windows\build.bat [debug|release]
```

### Linux
```
./scripts/linux/build.sh [debug|release]
```

### MacOS
```
git submodule update --init --recursive
```
```
vcpkg/bootstrap-vcpkg.sh
```
```
mkdir build
```
```
cd build
```
```
cmake ..
```
```
cmake --build .
```

## Run

### Windows
```
scripts\windows\run.bat [debug|release]
```

### Linux
```
./scripts/linux/run.sh [debug|release] 
```
