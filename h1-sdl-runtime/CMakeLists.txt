cmake_minimum_required(VERSION 3.21)
project(h1_sdl_runtime LANGUAGES C)

if(NOT TARGET SDL2::SDL2)
    find_package(SDL2 2.0.18 CONFIG REQUIRED)
endif()

add_library(h1_sdl_runtime STATIC
    src/audio.c
    src/files.c
    src/input.c
    src/touch.c
    src/controller.c
    src/runtime.c
    src/video.c
)
target_compile_features(h1_sdl_runtime PUBLIC c_std_11)
target_compile_definitions(h1_sdl_runtime PRIVATE SDL_MAIN_HANDLED)
target_include_directories(h1_sdl_runtime PUBLIC include)
target_link_libraries(h1_sdl_runtime PUBLIC SDL2::SDL2)
if(MSVC)
    target_compile_options(h1_sdl_runtime PRIVATE /W4 /utf-8)
else()
    target_compile_options(h1_sdl_runtime PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(NOT ANDROID)
    add_executable(h1_sdl_demo examples/demo.c)
    target_link_libraries(h1_sdl_demo PRIVATE h1_sdl_runtime)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(h1_sdl_probe tests/runtime_probe.c)
    target_compile_definitions(h1_sdl_probe PRIVATE SDL_MAIN_HANDLED)
    target_include_directories(h1_sdl_probe PRIVATE src)
    target_link_libraries(h1_sdl_probe PRIVATE h1_sdl_runtime)
    add_test(NAME h1_sdl_runtime COMMAND h1_sdl_probe)
    add_executable(h1_controller_probe tests/controller_probe.c)
    target_compile_definitions(h1_controller_probe PRIVATE SDL_MAIN_HANDLED)
    target_include_directories(h1_controller_probe PRIVATE src)
    target_link_libraries(h1_controller_probe PRIVATE h1_sdl_runtime)
    add_test(NAME h1_controller_input COMMAND h1_controller_probe)
    add_executable(h1_touch_probe tests/touch_probe.c)
    target_compile_definitions(h1_touch_probe PRIVATE SDL_MAIN_HANDLED)
    target_include_directories(h1_touch_probe PRIVATE src)
    target_link_libraries(h1_touch_probe PRIVATE h1_sdl_runtime)
    add_test(NAME h1_touch_input COMMAND h1_touch_probe)
    set_tests_properties(h1_touch_input PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
    set_tests_properties(h1_sdl_runtime PROPERTIES
        ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
    set_tests_properties(h1_controller_input PROPERTIES
        ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
endif()

if(WIN32)
    get_target_property(sdl_target_type SDL2::SDL2 TYPE)
    if(sdl_target_type STREQUAL "SHARED_LIBRARY")
        add_custom_command(TARGET h1_sdl_demo POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL2::SDL2>" "$<TARGET_FILE_DIR:h1_sdl_demo>"
            VERBATIM)
        if(BUILD_TESTING)
            add_dependencies(h1_sdl_probe h1_sdl_demo)
            add_dependencies(h1_controller_probe h1_sdl_demo)
            add_dependencies(h1_touch_probe h1_sdl_demo)
        endif()
    endif()
endif()
