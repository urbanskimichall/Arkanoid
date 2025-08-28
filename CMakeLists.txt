cmake_minimum_required(VERSION 3.15)
project(GraArkanoid)

set(CMAKE_CXX_STANDARD 20)

# SFML
find_package(SFML 2.6 REQUIRED COMPONENTS system window graphics audio)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(GraArkanoid ${SOURCES}
        src/Platform.h
        src/Platform.cpp
        src/Ball.h
        src/Ball.cpp
        src/GameState.h
        src/PlayState.cpp
        src/PlayState.h
        src/PauseState.h
        src/PauseState.cpp
        src/MenuState.h
        src/MenuState.cpp
        src/GameOverState.h
        src/GameOverState.cpp
        src/Brick.h
        src/BrickManager.cpp
        src/BrickManager.h
        src/BreakableBrick.h
        src/BreakableBrick.cpp
        src/UnbreakableBrick.h
        src/UnbreakableBrick.cpp
        src/BrickFactory.cpp
        src/BrickFactory.h
        src/LevelManager.h
        src/LevelManager.cpp
        src/YouWinState.h
        src/YouWinState.cpp
        src/BonusEffect.h
        src/Bonus.h
        src/Bonus.cpp
        src/BiggerPlatformEffect.h
        src/BiggerPlatfomEffect.cpp
        src/SmallerPlatformEffect.h
        src/SmallerPlatformEffect.cpp
        src/FasterBallEffect.h
        src/FasterBallEffect.cpp
        src/SlowerBallEffect.h
        src/SlowerBallEffect.cpp
        src/ShooterPlatformEffect.h
        src/ShooterPlatformEffect.cpp
        src/Bullet.h
        src/Bullet.cpp
        src/HUD.h
        src/HUD.cpp
        src/GameStats.h
        src/GameStats.cpp
        src/Background.h
        src/Background.cpp
        src/ResourceManager.h
        src/ResourceManager.cpp
)
# FetchContent
include(FetchContent)
FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.2
)
FetchContent_MakeAvailable(json)

target_include_directories(GraArkanoid PRIVATE src)
target_link_libraries(GraArkanoid PRIVATE sfml-system sfml-window sfml-graphics sfml-audio nlohmann_json::nlohmann_json)

file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
# Testy
enable_testing()
add_subdirectory(tests)
