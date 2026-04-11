include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(hello_tests
  test_hello.cpp
)
target_link_libraries(hello_tests
  PRIVATE
    GTest::gtest_main
    hello_core
)
target_include_directories(hello_tests PRIVATE "${HELLO_GENERATED_INCLUDE_DIR}")

include(GoogleTest)
gtest_discover_tests(hello_tests DISCOVERY_MODE PRE_TEST)
