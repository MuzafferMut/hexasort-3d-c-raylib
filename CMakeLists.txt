cmake_minimum_required(VERSION 3.14)
project(Hexasort VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Allow FetchContent subprojects (e.g. raylib 5.5) with older cmake_minimum_required on CMake 4+
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0")
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

if(EMSCRIPTEN)
    set(PLATFORM "Web" CACHE STRING "" FORCE)
endif()

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

set(SOURCES
    src/main.c
)

if(WIN32)
    list(APPEND SOURCES assets/resource.rc)
endif()

add_executable(hexasort ${SOURCES})

target_link_libraries(hexasort PRIVATE raylib)

if(EMSCRIPTEN)
    set_target_properties(hexasort PROPERTIES
        OUTPUT_NAME "index"
        SUFFIX ".html"
    )
    target_link_options(hexasort PRIVATE
        "-sUSE_GLFW=3"
        "-sALLOW_MEMORY_GROWTH=1"
        "--shell-file" "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html"
    )
endif()

if(MINGW)
    target_compile_options(hexasort PRIVATE -Wall)
    target_link_options(hexasort PRIVATE $<$<CONFIG:Release>:-mwindows>)
elseif(MSVC)
    target_compile_options(hexasort PRIVATE /W3)
else()
    target_compile_options(hexasort PRIVATE -Wall)
endif()

if(APPLE)
    target_link_libraries(hexasort PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()
