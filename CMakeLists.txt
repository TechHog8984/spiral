cmake_minimum_required(VERSION 4.1)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

project(spiral LANGUAGES CXX)

set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG -g0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -g0")
set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

find_package(X11 REQUIRED)
find_package(GLEW REQUIRED)

include(FetchContent)

FetchContent_Declare(
  PolyHook2
  GIT_REPOSITORY https://github.com/stevemk14ebr/PolyHook_2_0
  GIT_BRANCH master
  GIT_SHALLOW TRUE
)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(PLATFORM Desktop CACHE STRING "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

FetchContent_MakeAvailable(
  PolyHook2
  raylib
)

set(SOURCES
  src/core/application.cpp
  src/core/jobs.cpp
  src/core/logging.cpp

  src/game/gamevalues.cpp
  src/game/hooks.cpp

  src/lua/environment/drawing.cpp
  src/lua/environment/environment.cpp
  src/lua/environment/spiraltask.cpp
  src/lua/execution.cpp
  src/lua/lua.cpp

  src/overlay/overlay.cpp
  src/overlay/ui.cpp
  src/overlay/x11util.cpp

  src/entry.cpp
)

set(INCLUDES
  src
  deps

  ${raylib_SOURCE_DIR}/src/external/glfw/include
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_link_options(${PROJECT_NAME} PRIVATE
  $<$<CONFIG:Release>:-Wl,--exclude-libs,ALL>
)

target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDES})
target_link_libraries(${PROJECT_NAME}
  PRIVATE
    PolyHook_2

    raylib
    X11::X11
    X11::Xext
    GLEW::GLEW

    ${CMAKE_DL_LIBS}
)

