cmake_minimum_required(VERSION 3.16)
project(pacman C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Raylib (téléchargée automatiquement)
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
    GIT_SHALLOW ON
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

# Tous les .c du dossier src
file(GLOB SOURCES src/*.c)
add_executable(pacman ${SOURCES})

target_include_directories(pacman PRIVATE include)
target_link_libraries(pacman PRIVATE raylib)

# Avertissements
if (MSVC)
    target_compile_options(pacman PRIVATE /W3)
else()
    target_compile_options(pacman PRIVATE -Wall -Wextra)
endif()

# Lancer depuis la racine pour que assets/ soit trouvé
set_target_properties(pacman PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

