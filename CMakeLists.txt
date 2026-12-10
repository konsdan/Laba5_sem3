cmake_minimum_required(VERSION 4.3)
project(perlin_map LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# предупреждения для всех целей
add_library(perlin_map_warnings INTERFACE)
target_compile_options(perlin_map_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wshadow -Wconversion>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# библиотека математики шума
add_library(perlin_noise
    src/PerlinNoise2D.cpp
)
target_include_directories(perlin_noise PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(perlin_noise PRIVATE perlin_map_warnings)

# библиотека генерации карты
add_library(map_core
    src/Biome.cpp
    src/WorldMap.cpp
    src/MapGenerator.cpp
)
target_include_directories(map_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(map_core
    PUBLIC perlin_noise
    PRIVATE perlin_map_warnings
)

# библиотека вывода и ui
add_library(map_ui
    src/ConsoleRenderer.cpp
    src/ConsoleUI.cpp
)
target_include_directories(map_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(map_ui
    PUBLIC map_core
    PRIVATE perlin_map_warnings
)

# исполняемый файл
add_executable(perlin_map src/main.cpp)
target_link_libraries(perlin_map PRIVATE map_ui)