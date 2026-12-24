cmake_minimum_required(VERSION 3.16)
project(myterminal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(wxWidgets REQUIRED COMPONENTS aui core base)
include(${wxWidgets_USE_FILE})

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(myterminal ${SOURCES})
target_include_directories(myterminal PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(myterminal PRIVATE ${wxWidgets_LIBRARIES})

option(MYTERMINAL_TABS "Tabbed windows (off: one terminal per window)" ON)
target_compile_definitions(myterminal PRIVATE MYTERMINAL_TABS=$<BOOL:${MYTERMINAL_TABS}>)

# forkpty() lives in libSystem on macOS (<util.h>). A Linux port would need
# <pty.h> instead of <util.h> and: target_link_libraries(myterminal PRIVATE util)
