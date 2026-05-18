# 005 — Ports And LocalGameApp.

option(BUILD_NCURSES_ADAPTER "Build optional ncurses renderer/input adapter" OFF)
option(BUILD_SFML_RENDERER "Build optional SFML renderer adapter" OFF)

add_library(tetris005_core
    tetris.cpp
    app/LocalGameApp.cpp
    app/RenderSnapshot.cpp
)
target_include_directories(tetris005_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/ports
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(case_runner_005 main.cpp)
target_link_libraries(case_runner_005 PRIVATE tetris005_core)

add_test(
    NAME assignment_005_cases_present
    COMMAND ${CMAKE_COMMAND}
        -DCASE_FILE=${CMAKE_CURRENT_SOURCE_DIR}/cases/vpl_evaluate.cases
        -DMIN_CASES=4
        -P ${CMAKE_SOURCE_DIR}/cmake/CheckVplCases.cmake
)
add_test(
    NAME case_runner_005_smoke
    COMMAND ${CMAKE_COMMAND}
        -DRUNNER=$<TARGET_FILE:case_runner_005>
        -P ${CMAKE_SOURCE_DIR}/cmake/RunCaseRunnerSmoke.cmake
)

if(BUILD_NCURSES_ADAPTER)
    set(CURSES_NEED_NCURSES TRUE)
    find_package(Curses)
    if(CURSES_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main_ncurses.cpp")
        find_path(NCURSES_HEADER_INCLUDE_DIR
            NAMES ncurses.h curses.h
            HINTS ${CURSES_INCLUDE_PATH} ${CURSES_INCLUDE_DIRS}
            PATH_SUFFIXES ncursesw ncurses
        )
        set(TETRIS005_CURSES_LIBRARIES ${CURSES_LIBRARIES})
        if(WIN32)
            set(TETRIS005_CURSES_LIBRARY_HINTS)
            foreach(curses_library IN LISTS CURSES_LIBRARIES CURSES_NCURSES_LIBRARY)
                if(curses_library AND EXISTS "${curses_library}")
                    get_filename_component(curses_library_dir "${curses_library}" DIRECTORY)
                    list(APPEND TETRIS005_CURSES_LIBRARY_HINTS "${curses_library_dir}")
                endif()
            endforeach()
            find_file(NCURSES_IMPORT_LIBRARY
                NAMES libncursesw.dll.a libncurses.dll.a
                HINTS ${TETRIS005_CURSES_LIBRARY_HINTS}
            )
            if(NCURSES_IMPORT_LIBRARY)
                set(TETRIS005_CURSES_LIBRARIES ${NCURSES_IMPORT_LIBRARY})
            endif()
        endif()

        add_executable(tetris005_ncurses
            main_ncurses.cpp
            adapters/ncurses/NcursesInput.cpp
            adapters/ncurses/NcursesRenderer.cpp
        )
        target_include_directories(tetris005_ncurses PRIVATE
            ${CURSES_INCLUDE_DIRS}
            ${CURSES_INCLUDE_PATH}
            ${NCURSES_HEADER_INCLUDE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/adapters/ncurses
        )
        add_dependencies(tetris005_ncurses case_runner_005)
        target_link_libraries(tetris005_ncurses PRIVATE tetris005_core ${TETRIS005_CURSES_LIBRARIES})
    else()
        message(WARNING "BUILD_NCURSES_ADAPTER=ON but Curses not found or main_ncurses.cpp missing — skipping tetris005_ncurses")
    endif()
endif()

if(BUILD_SFML_RENDERER)
    include(${CMAKE_SOURCE_DIR}/cmake/SfmlSetup.cmake)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main_sfml.cpp")
        add_executable(tetris005_sfml_app
            main_sfml.cpp
            adapters/sfml/SfmlInput.cpp
            adapters/sfml/SfmlRenderer.cpp
        )
        target_include_directories(tetris005_sfml_app PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/adapters/sfml
        )
        add_dependencies(tetris005_sfml_app case_runner_005)
        target_link_libraries(tetris005_sfml_app PRIVATE
            tetris005_core
            SFML::Graphics
            SFML::Window
        )
    else()
        message(WARNING "BUILD_SFML_RENDERER=ON but main_sfml.cpp missing — skipping tetris005_sfml_app")
    endif()
endif()
