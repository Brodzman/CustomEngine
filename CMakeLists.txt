cmake_minimum_required(VERSION 3.28)
project(EngineFromScratch)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# =================================================================
# 1. SDL3 (Graphics)
# =================================================================
FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG main
)
FetchContent_MakeAvailable(SDL3)

# =================================================================
# 2. Lua (The Brain) - MANUAL BUILD METHOD
# =================================================================
# We download the official source code directly.
FetchContent_Declare(
        lua_official
        URL https://www.lua.org/ftp/lua-5.4.7.tar.gz
)
FetchContent_MakeAvailable(lua_official)

# NOW WE MANUALLY BUILD IT
# 1. Find all .c files in the 'src' folder
file(GLOB LUA_SOURCES "${lua_official_SOURCE_DIR}/src/*.c")

# 2. EXCLUDE 'lua.c' and 'luac.c'
# These files contain their own 'main()' function.
# If we include them, your game will crash because it has two main() functions.
list(REMOVE_ITEM LUA_SOURCES "${lua_official_SOURCE_DIR}/src/lua.c")
list(REMOVE_ITEM LUA_SOURCES "${lua_official_SOURCE_DIR}/src/luac.c")

# 3. Create the Library
add_library(lua_lib STATIC ${LUA_SOURCES})

# 4. Publicly broadcast the location of 'lua.h' to anyone who uses this library
target_include_directories(lua_lib PUBLIC "${lua_official_SOURCE_DIR}/src")


# =================================================================
# 3. Sol2 (The Bridge)
# =================================================================
FetchContent_Declare(
        sol2
        GIT_REPOSITORY https://github.com/ThePhD/sol2.git
        GIT_TAG v3.3.0
)
FetchContent_MakeAvailable(sol2)


# =================================================================
# 4. Your Engine
# =================================================================
add_executable(EngineFromScratch main.cpp)

# Link everything together
target_link_libraries(EngineFromScratch
        PRIVATE
        SDL3::SDL3
        lua_lib     # Our custom manual library
        sol2
)

# Copy DLLs
add_custom_command(TARGET EngineFromScratch POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:EngineFromScratch>
)