// Заголовок Google Test: макросы TEST, EXPECT_* и т.д.
#ifdef _MSC_VER
#pragma warning(push, 0)
#endif
#include <gtest/gtest.h>
#ifdef _MSC_VER
#pragma warning(pop)
#endif

// std::string для проверки строки приветствия.
#include <string>

// Тестируемая функция GetGreeting().
#include "hello/hello.hpp"
// Сгенерированный CMake заголовок: HELLO_VERSION, HELLO_PROJECT_NAME.
#include "version.h"
// Номер сборки увеличивается при каждой пересборке (cmake/RefreshBuildInfo.cmake).
#include "generated/build_info.h"

// Проверка: строка приветствия содержит подстроку "Hello".
TEST(Hello, GreetingContainsHello) {
  const std::string s = hello::GetGreeting();
  // find вернёт npos, если подстроки нет — тогда тест упадёт.
  EXPECT_NE(s.find("Hello"), std::string::npos);
}

// Проверка: версия из CMake не пустая (configure_file подставил значение).
TEST(Hello, VersionNotEmpty) {
  EXPECT_STRNE(HELLO_VERSION, "");
}

// Проверка: имя проекта совпадает с ожидаемым в project().
TEST(Hello, ProjectNameMatches) {
  EXPECT_STREQ(HELLO_PROJECT_NAME, "HelloCI");
}

TEST(Hello, BuildNumberIncreasesFromScript) {
  EXPECT_GT(HELLO_BUILD_NUMBER, 0);
}
