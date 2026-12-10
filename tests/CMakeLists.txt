include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# нужно только на windows, на остальных системах не мешает
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(translator_tests
        test_lexer.cpp
        test_pol_calculator.cpp
        test_pol_converter.cpp
)
target_link_libraries(translator_tests PRIVATE translator_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(translator_tests)