cmake_minimum_required(VERSION 3.21)
project(RoboRescue VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(roborescue_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# The simulation is independent of SFML so tests can run without a display.
add_library(roborescue_sim STATIC src/entities/Player.cpp src/core/InputState.cpp)
target_include_directories(roborescue_sim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(roborescue_sim PUBLIC cxx_std_17)
roborescue_warnings(roborescue_sim)

include(CTest)
if(BUILD_TESTING)
    add_executable(roborescue_tests tests/PlayerTests.cpp)
    target_link_libraries(roborescue_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_tests)
    foreach(case IN ITEMS left right idle opposing left_boundary right_boundary equivalent_steps focus_loss)
        add_test(NAME ${case} COMMAND roborescue_tests ${case})
    endforeach()
endif()

# The exact commit is the upstream SFML 2.6.0 tag; no installed SFML is used.
option(ROBORESCUE_BUILD_GAME "Fetch SFML 2.6.0 and build the graphical prototype" ON)
if(ROBORESCUE_BUILD_GAME)
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build SFML as static libraries" FORCE)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "No audio in Phase 1" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "No networking" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "No SFML examples" FORCE)
    set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "No upstream tests" FORCE)
    FetchContent_Declare(sfml
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 11b73743c42cf7ecd7c596ba83fdbf1150ffa96c
        GIT_SHALLOW FALSE
    )
    FetchContent_MakeAvailable(sfml)

    add_executable(roborescue src/main.cpp src/core/Game.cpp)
    set_target_properties(roborescue PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    target_link_libraries(roborescue PRIVATE roborescue_sim sfml-graphics)
    target_compile_features(roborescue PRIVATE cxx_std_17)
    roborescue_warnings(roborescue)
endif()
