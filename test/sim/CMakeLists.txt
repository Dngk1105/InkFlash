# Design: docs/design/code-structure.md
#
# The firmware on the PC with simulated hardware (sim.cpp). Built and driven by test_sim.py.
cmake_minimum_required(VERSION 3.22)
project(inkflash_sim C CXX)
set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)

get_filename_component(INK_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
file(GLOB_RECURSE INK_COMPONENT_LISTS "${INK_ROOT}/components/*/CMakeLists.txt")
set(INK_CORE_TARGETS "")
foreach(list_file ${INK_COMPONENT_LISTS})
    file(READ "${list_file}" content)
    if(NOT content MATCHES "ink_(core|third_party)_component\\(")
        continue()
    endif()
    get_filename_component(dir "${list_file}" DIRECTORY)
    get_filename_component(name "${dir}" NAME)
    add_subdirectory("${dir}" "${CMAKE_BINARY_DIR}/${name}")
    list(APPEND INK_CORE_TARGETS ${name})
endforeach()

set(APPS "${INK_ROOT}/components/apps")
file(GLOB FIRMWARE_SOURCES
    "${INK_ROOT}/main/main.cpp"
    "${INK_ROOT}/components/ink_system/*.cpp" "${INK_ROOT}/components/ink_system/views/*.gen.c"
    "${INK_ROOT}/components/ink_input/*.c" "${INK_ROOT}/components/ink_storage/*.cpp"
    "${APPS}/ink_app_home/*.cpp" "${APPS}/ink_app_home/views/*.gen.c"
    "${APPS}/ink_app_flashcard/*.cpp" "${APPS}/ink_app_flashcard/views/*.gen.c"
    "${APPS}/ink_app_settings/*.cpp" "${APPS}/ink_app_settings/views/*.gen.c")
add_executable(sim sim.cpp ${FIRMWARE_SOURCES})
target_include_directories(sim PRIVATE stubs)
foreach(name ink_system ink_input ink_storage ink_display ink_hal ink_platform ink_bsp ink_diag)
    target_include_directories(sim PRIVATE "${INK_ROOT}/components/${name}" "${INK_ROOT}/components/${name}/include")
endforeach()
foreach(name home flashcard settings foundations)
    target_include_directories(sim PRIVATE "${APPS}/ink_app_${name}" "${APPS}/ink_app_${name}/include")
endforeach()
target_link_libraries(sim PRIVATE ${INK_CORE_TARGETS})
target_compile_options(sim PRIVATE -Wall -Wextra -Werror -Wno-unused-parameter -Wno-narrowing)
# MinGW: gmtime_r() and the C99 printf formats, both of which newlib has.
target_compile_definitions(sim PRIVATE _POSIX_THREAD_SAFE_FUNCTIONS=200112L __USE_MINGW_ANSI_STDIO=1)
set_source_files_properties("${INK_ROOT}/components/ink_storage/ink_storage.cpp" PROPERTIES COMPILE_OPTIONS "-include;${CMAKE_CURRENT_LIST_DIR}/stubs/sim_files.h")
if(WIN32)
    target_link_options(sim PRIVATE -static)
endif()
