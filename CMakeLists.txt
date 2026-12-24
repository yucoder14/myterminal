cmake_minimum_required(VERSION 3.16)
project(myterminal CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

# terminal model and layout: no wxWidgets, so the tests can use them directly
add_library(terminal_core STATIC
	src/PtyParser.cpp
	src/Screen.cpp
	src/Shell.cpp
	src/SplitTree.cpp
)
target_include_directories(terminal_core PUBLIC src)
if(APPLE)
	target_link_libraries(terminal_core PUBLIC proc)
else()
	target_link_libraries(terminal_core PUBLIC util)
endif()

find_package(wxWidgets REQUIRED COMPONENTS aui core base)
include(${wxWidgets_USE_FILE})

add_library(terminal_gui STATIC
	src/MainFrame.cpp
	src/TabPage.cpp
	src/TerminalPane.cpp
)
target_link_libraries(terminal_gui PUBLIC terminal_core ${wxWidgets_LIBRARIES})

add_executable(myterminal src/main.cpp)
target_link_libraries(myterminal PRIVATE terminal_gui)

enable_testing()
add_executable(core_tests tests/CoreTests.cpp)
target_link_libraries(core_tests PRIVATE terminal_core)
add_test(NAME core_tests COMMAND core_tests)

# opens a window and drives it with synthesized events; run by hand
add_executable(gui_smoke tests/GuiSmoke.cpp)
target_link_libraries(gui_smoke PRIVATE terminal_gui)
