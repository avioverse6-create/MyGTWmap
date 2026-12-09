cmake_minimum_required(VERSION 3.20)
project(MyGTWmap LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch the original GTA San Andreas grass texture into the game assets.
# This URL was checked: it serves the grass4dirtyb preview/source image.
set(ASSET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")
set(GRASS_TEXTURE "${ASSET_DIR}/grass4dirtyb.png")
file(MAKE_DIRECTORY "${ASSET_DIR}")

set(NEED_GRASS_DOWNLOAD TRUE)
if(EXISTS "${GRASS_TEXTURE}")
  file(SIZE "${GRASS_TEXTURE}" GRASS_TEXTURE_SIZE)
  if(GRASS_TEXTURE_SIZE GREATER 8)
    set(NEED_GRASS_DOWNLOAD FALSE)
  endif()
endif()

if(NEED_GRASS_DOWNLOAD)
  file(DOWNLOAD
    "https://files.prineside.com/gtasa_samp_game_texture/png/mountainsfs.grass4dirtyb.png"
    "${GRASS_TEXTURE}"
    STATUS GRASS_DOWNLOAD_STATUS
    TLS_VERIFY ON
    SHOW_PROGRESS
  )
  list(GET GRASS_DOWNLOAD_STATUS 0 GRASS_DOWNLOAD_CODE)
  if(NOT GRASS_DOWNLOAD_CODE EQUAL 0)
    list(GET GRASS_DOWNLOAD_STATUS 1 GRASS_DOWNLOAD_MESSAGE)
    file(REMOVE "${GRASS_TEXTURE}")
    message(FATAL_ERROR "Could not download GTA SA grass texture: ${GRASS_DOWNLOAD_MESSAGE}")
  endif()
endif()

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(MyGTWmap src/main.cpp)
target_link_libraries(MyGTWmap PRIVATE raylib)
