# Thiết kế: docs/design/code-structure.md
#
# Hàm CMake chung cho firmware, templates/ và host test. Mỗi luật viết một lần ở đây; CMakeLists của từng khối chỉ gọi lại.

# Gốc repo. Đặt ở đây (không phải trong macro) vì CMAKE_CURRENT_LIST_DIR trong macro là thư mục của nơi gọi.
get_filename_component(INK_ROOT_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)

# Cờ build chung, gọi sau include(project.cmake) và trước project().
# API deprecated và #warning thành lỗi build (docs/design/esp-idf-api.md, lớp 2).
# C++23 dùng chuẩn gnu++23, tắt exceptions và RTTI (khớp sdkconfig.defaults).
macro(ink_project_flags)
    idf_build_set_property(COMPILE_OPTIONS "-Werror=deprecated-declarations" APPEND)
    idf_build_set_property(COMPILE_OPTIONS "-Werror=cpp" APPEND)
    idf_build_set_property(CXX_COMPILE_OPTIONS "-std=gnu++23" APPEND)
    idf_build_set_property(CXX_COMPILE_OPTIONS "-fno-exceptions" APPEND)
    idf_build_set_property(CXX_COMPILE_OPTIONS "-fno-rtti" APPEND)
endmacro()

# Gọi sau project(). Sau mỗi lần build, xoá cờ -m*/-f* khỏi compile_commands.json cho clangd
# (tools/fix_compile_commands.py giải thích lý do).
macro(ink_fix_clangd)
    add_custom_target(ink_fix_clangd ALL
        COMMAND ${PYTHON} ${INK_ROOT_DIR}/tools/fix_compile_commands.py ${CMAKE_BINARY_DIR}/compile_commands.json
        COMMENT "Cleaning compile_commands.json for clangd"
        VERBATIM)
endmacro()

# Gọi sau project(). Bật -fstack-usage cho các component ink_*: mỗi .obj có thêm file .su ghi stack frame của từng hàm.
# `python tools/gate.py stack` đọc các file này. Không dùng -Wframe-larger-than vì cảnh báo chỉ hiện khi file được build lại.
function(ink_stack_usage)
    idf_build_get_property(components BUILD_COMPONENTS)
    foreach(component ${components})
        if(component MATCHES "^ink_")
            idf_component_get_property(lib ${component} COMPONENT_LIB)
            get_target_property(type ${lib} TYPE)
            if(NOT type STREQUAL "INTERFACE_LIBRARY") # ink_hal chỉ có header
                target_compile_options(${lib} PRIVATE -fstack-usage)
            endif()
        endif()
    endforeach()
endfunction()

# Thêm các thư mục chứa component vào EXTRA_COMPONENT_DIRS, bỏ qua thư mục chưa có.
macro(ink_extra_component_dirs)
    foreach(dir ${ARGN})
        if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/${dir}")
            list(APPEND EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/${dir}")
        endif()
    endforeach()
endmacro()

# Khối lõi thuần (C23 và/hoặc C++23).
#   ink_core_component(SRCS a.c b.cpp [REQUIRES ink_khac])
# Trong ESP-IDF: đăng ký component và áp cờ C++23 (-std=c++23 -fno-exceptions -fno-rtti) cho file .cpp.
# Trên PC (host test): tạo thư viện tĩnh, .c theo C23 (-std=c23), .cpp theo C++23 (-std=c++23 -fno-exceptions -fno-rtti).
# Include nhầm header ESP-IDF hay dùng phần mở rộng GNU là lỗi build.
# Là macro (không phải function) vì idf_component_register phải chạy trong scope của component.
macro(ink_core_component)
    cmake_parse_arguments(INK_CORE "" "" "SRCS;REQUIRES" ${ARGN})
    if(ESP_PLATFORM)
        idf_component_register(SRCS ${INK_CORE_SRCS} INCLUDE_DIRS "include" REQUIRES ${INK_CORE_REQUIRES})
        if(INK_CORE_SRCS)
            target_compile_options(${COMPONENT_LIB} PRIVATE
                $<$<COMPILE_LANGUAGE:CXX>:-std=c++23;-fno-exceptions;-fno-rtti>)
        endif()
    else()
        get_filename_component(INK_CORE_NAME "${CMAKE_CURRENT_LIST_DIR}" NAME)
        add_library(${INK_CORE_NAME} STATIC ${INK_CORE_SRCS})
        target_include_directories(${INK_CORE_NAME} PUBLIC include)
        target_link_libraries(${INK_CORE_NAME} PUBLIC ${INK_CORE_REQUIRES})
        target_compile_options(${INK_CORE_NAME} PRIVATE
            -Wall -Wextra -Werror -pedantic
            $<$<COMPILE_LANGUAGE:CXX>:-std=c++23;-fno-exceptions;-fno-rtti>)
    endif()
endmacro()

# Áp cờ C++23 (-fno-exceptions -fno-rtti) cho component ngoài core có file .cpp (ink_system, apps).
# Gọi sau idf_component_register(...) với ${COMPONENT_LIB} (trên ESP-IDF) hoặc tên target (trên PC).
function(ink_cpp_component_flags target)
    if(ESP_PLATFORM)
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++23;-fno-exceptions;-fno-rtti>)
    else()
        target_compile_options(${target} PRIVATE
            $<$<COMPILE_LANGUAGE:CXX>:-std=c++23;-fno-exceptions;-fno-rtti>)
    endif()
endfunction()

# Component bọc mã nguồn ngoài nằm trong third_party/ (docs/design/code-structure.md, mục Luật phụ thuộc).
#   ink_third_party_component(SRCS ink_ten.c
#                             THIRD_PARTY_DIR third_party/ten/src
#                             THIRD_PARTY_SRCS a.c b.c
#                             [DEFINITIONS TEN=1] [REQUIRES ink_khac])
# SRCS là code của repo, biên dịch như mọi khối. THIRD_PARTY_SRCS là tên file trong THIRD_PARTY_DIR (tính từ gốc repo):
# biên dịch theo gnu11 và tắt cảnh báo, vì mã ngoài không viết theo chuẩn của repo. DEFINITIONS áp cho cả khối dùng
# header của mã ngoài. Trên PC, THIRD_PARTY_DIR là thư mục include dạng SYSTEM để -pedantic của khối gọi không soi vào.
macro(ink_third_party_component)
    cmake_parse_arguments(INK_TP "" "THIRD_PARTY_DIR" "SRCS;THIRD_PARTY_SRCS;DEFINITIONS;REQUIRES" ${ARGN})
    set(INK_TP_DIR "${INK_ROOT_DIR}/${INK_TP_THIRD_PARTY_DIR}")
    if(NOT EXISTS "${INK_TP_DIR}")
        message(FATAL_ERROR "Thiếu ${INK_TP_DIR}: chạy git submodule update --init")
    endif()
    set(INK_TP_PATHS "")
    foreach(src ${INK_TP_THIRD_PARTY_SRCS})
        list(APPEND INK_TP_PATHS "${INK_TP_DIR}/${src}")
    endforeach()
    if(ESP_PLATFORM)
        idf_component_register(SRCS ${INK_TP_SRCS} ${INK_TP_PATHS}
                               INCLUDE_DIRS "include" "${INK_TP_DIR}"
                               REQUIRES ${INK_TP_REQUIRES})
        target_compile_definitions(${COMPONENT_LIB} PUBLIC ${INK_TP_DEFINITIONS})
    else()
        get_filename_component(INK_TP_NAME "${CMAKE_CURRENT_LIST_DIR}" NAME)
        add_library(${INK_TP_NAME} STATIC ${INK_TP_SRCS} ${INK_TP_PATHS})
        target_include_directories(${INK_TP_NAME} PUBLIC include)
        target_include_directories(${INK_TP_NAME} SYSTEM PUBLIC "${INK_TP_DIR}")
        target_compile_definitions(${INK_TP_NAME} PUBLIC ${INK_TP_DEFINITIONS})
        target_link_libraries(${INK_TP_NAME} PUBLIC ${INK_TP_REQUIRES})
        target_compile_options(${INK_TP_NAME} PRIVATE -Wall -Wextra -Werror)
    endif()
    # Sau idf_component_register: lúc ESP-IDF đọc CMakeLists ở chế độ script để lấy REQUIRES, lệnh này không chạy được.
    set_source_files_properties(${INK_TP_PATHS} PROPERTIES COMPILE_OPTIONS "-std=gnu11;-w")
endmacro()
