cmake_minimum_required(VERSION 3.16)
project(PacmanAI LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/includes/*.hpp)

add_executable(pacman ${SOURCES} ${HEADERS})
target_include_directories(pacman PRIVATE
    ${CMAKE_SOURCE_DIR}/includes
    ${CMAKE_SOURCE_DIR}/includes/third_party)
target_link_libraries(pacman PRIVATE raylib)
target_compile_definitions(pacman PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets/")
target_compile_options(pacman PRIVATE -Wall -Wextra)
set_source_files_properties(${CMAKE_SOURCE_DIR}/src/third_party/raygui_impl.cpp
    PROPERTIES COMPILE_OPTIONS "-w")
set_target_properties(pacman PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

if (APPLE)
    target_link_libraries(pacman PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()