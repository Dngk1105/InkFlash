# Thiết kế: docs/design/display/display.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
ink_core_component(SRCS "ink_display_policy.cpp" "ink_display_policy_frame.cpp" "ink_display_policy_debt.cpp"
                        "ink_display_policy_decide.cpp" "ink_display_policy_cleanup.cpp")
