cmake_minimum_required(VERSION 3.16)
project(GardenDefenders VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.6 COMPONENTS Graphics Audio Window System REQUIRED)

set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/core/Constants.cpp
    src/core/GameState.cpp
    src/systems/GridSystem.cpp
    src/systems/EntityManager.cpp
    src/systems/InputSystem.cpp
    src/systems/Renderer.cpp
    src/systems/AudioSystem.cpp
    src/game/WaveManager.cpp
    src/game/CollisionSystem.cpp
    src/entities/Plant.cpp
    src/entities/Zombie.cpp
    src/entities/Projectile.cpp
    src/entities/SunToken.cpp
)

add_executable(GardenDefenders ${SOURCES})

target_include_directories(GardenDefenders PRIVATE src)

target_link_libraries(GardenDefenders PRIVATE
    sfml-graphics
    sfml-audio
    sfml-window
    sfml-system
)


add_custom_command(TARGET GardenDefenders POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:GardenDefenders>/assets
)
