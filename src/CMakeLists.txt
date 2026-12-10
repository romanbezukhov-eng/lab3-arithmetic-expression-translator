add_library(translator_lib STATIC
        lexer.cpp
        pol_calculator.cpp
        pol_converter.cpp
        syntax_checker.cpp
        token.cpp
        translator.cpp
)

# чтобы app и tests видели заголовки из src
target_include_directories(translator_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})