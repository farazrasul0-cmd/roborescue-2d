cmake_minimum_required(VERSION 3.21)
project(RoboRescue VERSION 1.0.0 LANGUAGES CXX)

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
add_library(roborescue_sim STATIC src/entities/Player.cpp src/core/InputState.cpp
    src/core/Practice.cpp src/core/Machinery.cpp src/core/TileMap.cpp src/core/World.cpp src/core/MissionSession.cpp src/core/Animation.cpp
    src/core/TerrainTopology.cpp src/core/VisualDynamics.cpp
    src/core/Survivor.cpp src/core/Interaction.cpp src/core/EnemyPerception.cpp)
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
    add_executable(roborescue_phase2_tests tests/Phase2Tests.cpp)
    target_link_libraries(roborescue_phase2_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_phase2_tests)
    foreach(case IN ITEMS map_valid map_file map_missing_file map_empty map_invalid_character
            map_width map_missing_spawn map_duplicate_spawn map_bad_spawn gravity jump
            air_jump held_jump landing deterministic walk_off floor_collision no_penetration
            right_wall adjacent_tiles left_wall ceiling platform_landing hazard_damage
            hazard_invulnerability failure restart energy_pickup energy_once energy_clamp
            camera_follow camera_left camera_right camera_small restart_pickup)
        add_test(NAME p2_${case} COMMAND roborescue_phase2_tests ${case})
    endforeach()
    foreach(case IN ITEMS map_real reachable_platform map_route intro_platform intro_walk_off
            map_pickup_coordinates map_clearance map_pickups_all map_no_penetration
            map_energy_clamp map_pickups_disappear map_restart_pickups
            map_pickup_1 map_pickup_2 map_pickup_3 map_pickup_4 map_pickup_5)
        add_test(NAME p2_${case} COMMAND roborescue_phase2_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/laboratory.txt")
    endforeach()
    add_executable(roborescue_phase3_tests tests/Phase3Tests.cpp)
    target_link_libraries(roborescue_phase3_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_phase3_tests)
    foreach(case IN ITEMS mission_map mission_start instructions locked_exit rescue_once
            patrol_bounds enemy_damage enemy_invulnerability pause_freezes restart_state menu_reset complete_route
            route_pickups complete_once gameover missing_resources)
        add_test(NAME p3_${case} COMMAND roborescue_phase3_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/mission_lab.txt")
    endforeach()
    add_executable(roborescue_phase4_tests tests/Phase4Tests.cpp)
    target_link_libraries(roborescue_phase4_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_phase4_tests)
    foreach(case IN ITEMS level_maps repeat_campaign invalid_counts missing_map no_skip
            multifloor_geometry multifloor_route multifloor_jump_budget
            level1_route level2_route level3_route all_pickups all_rescues
            no_penetration enemy_support transitions health_policy finish_once
            victory_replay restart_level menu_reset pause_level animation_idle
            animation_run animation_air animation_damage animation_restart)
        add_test(NAME p4_${case} COMMAND roborescue_phase4_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/level1_laboratory.txt"
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/level2_factory.txt"
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/level3_control.txt")
    endforeach()
    add_executable(roborescue_visual_tests tests/VisualTests.cpp)
    target_link_libraries(roborescue_visual_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_visual_tests)
    foreach(case IN ITEMS top_edges inner_corners walls isolated camera_bounds
            vertical_camera jump_camera drop_camera jump_poses display_settings shader_fallback
            animation_timing animation_priority animation_landing particles_cap
            particles_expire sprite_metadata quality_cycle asset_manifest)
        add_test(NAME visual_${case} COMMAND roborescue_visual_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    endforeach()
    add_executable(roborescue_d1_tests tests/PhaseD1Tests.cpp)
    target_link_libraries(roborescue_d1_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_d1_tests)
    foreach(case IN ITEMS state_machine blocked_contact hound_sight
            hound_fsm hound_platform hound_reset outside_range
            contact_rescue rescue_sequence duplicate_count keep_moving
            pause_timer restart_captive)
        add_test(NAME d1_${case} COMMAND roborescue_d1_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/level1_laboratory.txt")
    endforeach()
    add_executable(roborescue_d2_tests tests/PhaseD2Tests.cpp)
    target_link_libraries(roborescue_d2_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_d2_tests)
    foreach(case IN ITEMS barrier rail seed invalid_path repair carry reset_routes
            dash dash_wall cooldown insufficient emp emp_wall enemy_edges
            pause_skills basic_route tactical_route statistics no_farming)
        add_test(NAME d2_${case} COMMAND roborescue_d2_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps/level1_laboratory.txt")
    endforeach()
    add_executable(display_tests tests/DisplayTests.cpp)
    target_link_libraries(display_tests PRIVATE roborescue_sim)
    roborescue_warnings(display_tests)
    foreach(case IN ITEMS native ultrawide tall windowed rounding)
        add_test(NAME display_${case} COMMAND display_tests ${case})
    endforeach()
    add_executable(course_tests tests/CourseTests.cpp)
    target_link_libraries(course_tests PRIVATE roborescue_sim)
    roborescue_warnings(course_tests)
    foreach(case IN ITEMS boards invalid fallback motor clean hit duplicate pause restart bank)
        add_test(NAME course_${case} COMMAND course_tests ${case})
    endforeach()
    add_executable(roborescue_rc_tests tests/ReleaseTests.cpp)
    target_link_libraries(roborescue_rc_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_rc_tests)
    foreach(case IN ITEMS metrics edges detection pause_warning restart_core load_stress boarding)
        add_test(NAME rc_${case} COMMAND roborescue_rc_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps")
    endforeach()
    add_executable(roborescue_campaign_tests tests/CampaignTests.cpp)
    target_link_libraries(roborescue_campaign_tests PRIVATE roborescue_sim)
    roborescue_warnings(roborescue_campaign_tests)
    foreach(case IN ITEMS factory_walk factory_skills control_walk control_skills
            lift_ceiling lift_cycle lift_pause door terminal_wall drone guard scanner
            scanner_emp scanner_audio scanner_sweep arc_cycle arc_damage guardian seed_replay)
        add_test(NAME campaign_${case} COMMAND roborescue_campaign_tests ${case}
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/maps")
    endforeach()
endif()

# The exact commit is the upstream SFML 2.6.0 tag; no installed SFML is used.
option(ROBORESCUE_CUSTOM_SHADER "Optional background shader extension" OFF)
option(ROBORESCUE_BUILD_GAME "Fetch SFML 2.6.0 and build the graphical prototype" ON)
if(ROBORESCUE_BUILD_GAME)
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build SFML as static libraries" FORCE)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(SFML_BUILD_AUDIO ON CACHE BOOL "Use SFML audio" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "No networking" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "No SFML examples" FORCE)
    set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "No upstream tests" FORCE)
    FetchContent_Declare(sfml
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 11b73743c42cf7ecd7c596ba83fdbf1150ffa96c
        GIT_SHALLOW FALSE
    )
    FetchContent_MakeAvailable(sfml)

    add_executable(roborescue src/main.cpp src/core/Audio.cpp src/core/Game.cpp
        src/core/LaboratoryVisuals.cpp src/core/SceneRenderer.cpp)
    set_target_properties(roborescue PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    if(ROBORESCUE_CUSTOM_SHADER)
        target_compile_definitions(roborescue PRIVATE ROBORESCUE_CUSTOM_SHADER)
    else()
        target_compile_definitions(roborescue PRIVATE ROBORESCUE_COURSE)
    endif()
    target_link_libraries(roborescue PRIVATE roborescue_sim sfml-graphics sfml-audio)
    target_compile_features(roborescue PRIVATE cxx_std_17)
    roborescue_warnings(roborescue)
    add_custom_command(TARGET roborescue POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:roborescue>/assets"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/scripts/synthesize.py"
            "$<TARGET_FILE_DIR:roborescue>/assets/audio"
        COMMENT "Copy game assets and synthesize original audio" VERBATIM)
    if(NOT ROBORESCUE_CUSTOM_SHADER)
        add_custom_command(TARGET roborescue POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:roborescue>/assets/shaders" VERBATIM)
    endif()
    if(WIN32)
        add_custom_command(TARGET roborescue POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll"
                "$<TARGET_FILE_DIR:roborescue>/openal32.dll"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${sfml_SOURCE_DIR}/license.md" "$<TARGET_FILE_DIR:roborescue>/SFML-LICENSE.md"
            VERBATIM)
    endif()
endif()
