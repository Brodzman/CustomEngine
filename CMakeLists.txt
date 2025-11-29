cmake_minimum_required(VERSION 3.28)
project(EngineFromScratch)

# ---------------------------------------------------------
# 1. Project Settings
# ---------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Disables compiler-specific weirdness

# ---------------------------------------------------------
# 2. Download SDL3 (The "Fetch" Step)
# ---------------------------------------------------------
include(FetchContent)

# We define where to get SDL3
FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG main  # Gets the latest version
)

# This command actually downloads and builds it
FetchContent_MakeAvailable(SDL3)

# ---------------------------------------------------------
# 3. Create Your Executable
# ---------------------------------------------------------
add_executable(EngineFromScratch main.cpp)

# Link SDL3 to your program
target_link_libraries(EngineFromScratch PRIVATE SDL3::SDL3)

# ---------------------------------------------------------
# 4. THE CRITICAL FIX (DLL Copy)
# ---------------------------------------------------------
# This commands runs AFTER your program compiles.
# It copies SDL3.dll from the build folder to your .exe folder.
add_custom_command(TARGET EngineFromScratch POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:EngineFromScratch>
)