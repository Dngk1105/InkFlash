# Design: docs/design/app-framework.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
idf_component_register(SRCS "ink_app_flashcard.cpp" "ink_app_flashcard_card.cpp"
                            "views/flashcard_concept_view.gen.c" "views/flashcard_deck_view.gen.c"
                            "views/flashcard_summary_view.gen.c" "views/flashcard_word_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_system
                       PRIV_REQUIRES ink_display ink_fsrs ink_kit ink_platform ink_record ink_settings ink_study ink_ui)
ink_cpp_component_flags(${COMPONENT_LIB})
