cmake_minimum_required(VERSION 3.28)
project(tetris_005_vscode CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# MinGW (GCC): std::print / std::println requires libstdc++exp on some toolchains.
if(MINGW)
    link_libraries(stdc++exp)
endif()

enable_testing()

# Auto-discover assignment subdirectories. This 005-only starter currently has
# one assignment, but keeping the pattern makes CMake Tools behavior predictable.
file(GLOB ASSIGNMENT_DIRS CONFIGURE_DEPENDS
     RELATIVE "${CMAKE_SOURCE_DIR}/assignments"
     "assignments/0*")
list(SORT ASSIGNMENT_DIRS)

foreach(dir IN LISTS ASSIGNMENT_DIRS)
    set(asn_path "${CMAKE_SOURCE_DIR}/assignments/${dir}")
    if(IS_DIRECTORY "${asn_path}" AND EXISTS "${asn_path}/CMakeLists.txt")
        add_subdirectory("assignments/${dir}")
    endif()
endforeach()
