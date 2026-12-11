cmake_minimum_required(VERSION 3.28)

project(ShooterGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
)

FetchContent_MakeAvailable(SFML)

add_executable(ShooterGame
    main.cpp
    Player.cpp
    Bullet.cpp
    Enemy.cpp
)

if(WIN32)
    target_link_libraries(ShooterGame PRIVATE
    SFML::Graphics
    freetype
    harfbuzz
)
endif()

target_link_libraries(ShooterGame PRIVATE SFML::Graphics)