# Модуль для загрузки внешних проектов (GoogleTest) прямо из CMake.
include(FetchContent)

# Объявить зависимость googletest: откуда клонировать и какой тег (версия).
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
# На MSVC заставить gtest использовать тот же CRT, что и основной проект (избегает конфликтов).
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# Скачать (при необходимости), добавить подпроект и создать цели GTest::gtest и др.
FetchContent_MakeAvailable(googletest)

# Исполняемый файл с тестами (один бинарник, несколько TEST).
add_executable(hello_tests
  test_hello.cpp
)
# gtest_main даёт main(); hello_core — тестируемая логика; include из родительского CMakeLists.
target_link_libraries(hello_tests
  PRIVATE
    GTest::gtest_main
    hello_core
)
# Доступ к version.h в каталоге сборки (HELLO_GENERATED_INCLUDE_DIR задан в корне).
target_include_directories(hello_tests PRIVATE "${HELLO_GENERATED_INCLUDE_DIR}")

# Макросы gtest_discover_tests из модуля GoogleTest (CMake).
include(GoogleTest)
# Зарегистрировать отдельные TEST в CTest; PRE_TEST — поиск тестов при запуске (удобно для MSVC).
gtest_discover_tests(hello_tests DISCOVERY_MODE PRE_TEST)
