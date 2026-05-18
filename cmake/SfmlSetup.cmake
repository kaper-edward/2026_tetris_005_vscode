# SfmlSetup.cmake — locate or fetch SFML 3.x for the optional 005 SFML app.
#
# 005 uses only Graphics/Window/System. It does not use SFML Network, so Linux
# source builds do not require MbedTLS/Libssh2.

if(_TETRIS_SFML_SETUP_DONE)
    return()
endif()
set(_TETRIS_SFML_SETUP_DONE TRUE)

find_package(SFML 3 CONFIG QUIET COMPONENTS Graphics Window System)

if(SFML_FOUND)
    message(STATUS "SFML: using system installation (version ${SFML_VERSION})")
else()
    message(STATUS "SFML: system not found, fetching v3.1.0 from GitHub")
    message(STATUS "SFML: first configure may take 5~10 minutes")
    include(FetchContent)
    FetchContent_Declare(
        sfml
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.1.0
    )
    set(SFML_BUILD_AUDIO      OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK    OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES   OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC        OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(sfml)
endif()
