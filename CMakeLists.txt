# 1. Set the minimum version of CMake required
cmake_minimum_required(VERSION 3.21)
cmake_policy(SET CMP0135 NEW)
# 2. Name your project and specify the language
project(ArcaneEnclave CXX)

# 3. Force the compiler to use modern C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- UPGRADE 1: THE MULTICORE TURBOCHARGER ---
if(MSVC)
    add_definitions(/MP)
endif()

# --- CORE SDL3 (Source Code) ---
include(FetchContent)
message(STATUS "Fetching SDL3 Core...")
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.12
)
FetchContent_MakeAvailable(SDL3)

# --- SDL3_IMAGE (Pre-Compiled Binaries) ---
message(STATUS "Fetching Pre-Compiled SDL3_image binaries...")
FetchContent_Declare(
    SDL3_image_bin
    URL https://github.com/libsdl-org/SDL_image/releases/download/prerelease-3.1.1/SDL3_image-devel-3.1.1-VC.zip
)
FetchContent_MakeAvailable(SDL3_image_bin)

# --- BUILD EXECUTABLE ---
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Engine.cpp
    src/World.cpp
    src/Character.cpp
    src/NameGenerator.cpp
)

# --- LINKER & INCLUDES ---
# We explicitly point the compiler to the pre-compiled .lib and include folders
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 "${sdl3_image_bin_SOURCE_DIR}/lib/x64/SDL3_image.lib")
target_include_directories(${PROJECT_NAME} PRIVATE "${sdl3_image_bin_SOURCE_DIR}/include")

# --- UPGRADE 2: VISUAL STUDIO IDE FIX ---
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT "${PROJECT_NAME}")

# --- DLL COPY SCRIPT ---
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    # Copy SDL3 Core DLLs
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND_EXPAND_LISTS

    # Copy ALL pre-compiled SDL3_image DLLs to the build folder
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${sdl3_image_bin_SOURCE_DIR}/lib/x64"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)

# --- UPGRADE 3: THE ASSET COPIER ---
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
)
