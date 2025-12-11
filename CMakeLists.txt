cmake_minimum_required(VERSION 3.6)

project(penguin-blaster
   VERSION 1.0.0
   LANGUAGES CXX
   DESCRIPTION "Penguin bomberman game"
   )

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

find_package(SFML COMPONENTS system window graphics audio CONFIG REQUIRED)

add_executable(penguin-blaster ${HEADERS} ${SOURCES})

target_link_libraries(penguin-blaster PUBLIC sfml-system sfml-network sfml-graphics sfml-window sfml-audio)