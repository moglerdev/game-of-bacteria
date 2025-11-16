cmake_minimum_required(VERSION 3.25)
project(game_of_life LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Libtorch path (ROCm, CUDA oder CPU version)
set(CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/libtorch")

find_package(Torch REQUIRED)

include(FetchContent)

set(SDL_PIPEWIRE OFF CACHE BOOL "" FORCE)

# --- SDL3 Fetch ---
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.2.26
)
FetchContent_MakeAvailable(SDL3)

# --- Source Files ---
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

# --- Target ---
add_executable(game_of_life ${SRC_FILES})

# PyTorch erwartet PIC
set_property(TARGET game_of_life PROPERTY POSITION_INDEPENDENT_CODE ON)

# Link SDL + Torch
target_link_libraries(game_of_life PRIVATE SDL3::SDL3 "${TORCH_LIBRARIES}")

# Optional für IDEs
source_group(TREE "${CMAKE_SOURCE_DIR}/src" FILES ${SRC_FILES})
