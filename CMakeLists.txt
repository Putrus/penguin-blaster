cmake_minimum_required(VERSION 3.21)

project(penguin-blaster
   VERSION 1.0.0
   LANGUAGES CXX
   DESCRIPTION "Penguin bomberman game"
)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Download and configure SFML via FetchContent
include(FetchContent)

# Build SFML statically to avoid missing DLL dependencies on Windows
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
set(SFML_INSTALL_PKGCONFIG_FILES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
   SFML
   GIT_REPOSITORY https://github.com/SFML/SFML.git
   GIT_TAG 2.6.2
   GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SFML)

set(HEADERS
   inc/AnimatedSprite.h
   inc/Block.h
   inc/Bomb.h
   inc/Bomberman.h
   inc/Collisionable.h
   inc/Context.h
   inc/Eventable.h
   inc/Explosion.h
   inc/MenuItem.h
   inc/Player.h
   inc/PlayerSprite.h
   inc/ResourceManager.h
   inc/Resources.h
   inc/State.h
   inc/StateEnd.h
   inc/StateGame.h
   inc/StateGuide.h
   inc/StateMenu.h
   inc/StateStack.h
   inc/Updatable.h
   inc/Upgrade.h
)

set(SOURCES
   src/AnimatedSprite.cpp
   src/Block.cpp
   src/Bomb.cpp
   src/Bomberman.cpp
   src/Collisionable.cpp
   src/Context.cpp
   src/Explosion.cpp
   src/MenuItem.cpp
   src/Player.cpp
   src/PlayerSprite.cpp
   src/Resources.cpp
   src/State.cpp
   src/StateEnd.cpp
   src/StateGame.cpp
   src/StateGuide.cpp
   src/StateMenu.cpp
   src/StateStack.cpp
   src/Upgrade.cpp
   src/main.cpp
)

add_executable(penguin-blaster ${HEADERS} ${SOURCES})

target_include_directories(penguin-blaster PRIVATE inc)

target_link_libraries(penguin-blaster PRIVATE
   sfml-graphics
   sfml-audio
   sfml-window
   sfml-system
)

# Automatically copy data directory to target folder after build
add_custom_command(TARGET penguin-blaster POST_BUILD
   COMMAND ${CMAKE_COMMAND} -E copy_directory
      "${CMAKE_CURRENT_SOURCE_DIR}/data"
      "$<TARGET_FILE_DIR:penguin-blaster>/data"
   COMMENT "Copying data/ folder to output directory..."
)

# On Windows, SFML Audio requires openal32.dll at runtime.
# Automatically copy openal32.dll from SFML's extlibs if present.
if(WIN32)
   if(CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
      set(SFML_EXTLIBS_ARCH "ARM64")
   elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
      set(SFML_EXTLIBS_ARCH "x64")
   else()
      set(SFML_EXTLIBS_ARCH "x86")
   endif()

   set(OPENAL_DLL_PATH "${sfml_SOURCE_DIR}/extlibs/bin/${SFML_EXTLIBS_ARCH}/openal32.dll")
   if(NOT EXISTS "${OPENAL_DLL_PATH}" AND DEFINED SFML_SOURCE_DIR)
      set(OPENAL_DLL_PATH "${SFML_SOURCE_DIR}/extlibs/bin/${SFML_EXTLIBS_ARCH}/openal32.dll")
   endif()

   if(EXISTS "${OPENAL_DLL_PATH}")
      add_custom_command(TARGET penguin-blaster POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OPENAL_DLL_PATH}"
            "$<TARGET_FILE_DIR:penguin-blaster>"
         COMMENT "Copying openal32.dll to output directory..."
      )
   endif()
endif()
