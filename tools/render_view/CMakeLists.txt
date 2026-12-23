# Design: docs/design/figma-to-code.md
#
# Host renderer: build every generated view with ink_kit and ink_ui, and the states.c written by tools/figma2ink_lib/verify.py,
# using gcc on the PC. Do not run by hand; `python tools/figma2ink.py verify` configures it with:
#   RENDER_MAIN   path of the generated states.c
#   VIEW_SOURCES  view .gen.c files outside ink_kit (their directories are added to the include path)
cmake_minimum_required(VERSION 3.22)
project(inkflash_render_view C CXX)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT RENDER_MAIN)
    message(FATAL_ERROR "Run through tools/figma2ink.py verify (needs RENDER_MAIN)")
endif()

# Same pure C components as test/host, without their tests.
get_filename_component(INK_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
file(GLOB_RECURSE INK_COMPONENT_LISTS "${INK_ROOT}/components/*/CMakeLists.txt")
foreach(list_file ${INK_COMPONENT_LISTS})
    file(READ "${list_file}" content)
    string(FIND "${content}" "ink_core_component(" core_pos)
    string(FIND "${content}" "ink_third_party_component(" third_party_pos)
    if(core_pos EQUAL -1 AND third_party_pos EQUAL -1)
        continue()
    endif()
    get_filename_component(dir "${list_file}" DIRECTORY)
    get_filename_component(name "${dir}" NAME)
    add_subdirectory("${dir}" "${CMAKE_BINARY_DIR}/${name}")
endforeach()

add_executable(render_view "${RENDER_MAIN}" ${VIEW_SOURCES})
foreach(view_source ${VIEW_SOURCES})
    get_filename_component(view_dir "${view_source}" DIRECTORY)
    target_include_directories(render_view PRIVATE "${view_dir}")
endforeach()
target_link_libraries(render_view PRIVATE ink_kit)
target_compile_options(render_view PRIVATE -Wall -Wextra -Werror -pedantic)
if(WIN32)
    target_link_options(render_view PRIVATE -static)
endif()
