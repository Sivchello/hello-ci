// Заголовок Google Test: макросы TEST, EXPECT_* и т.д.
#include <gtest/gtest.h>

// std::string для проверки строки приветствия.
#include <string>

// Тестируемая функция GetGreeting().
#include "hello/hello.hpp"
// Сгенерированный CMake заголовок: HELLO_VERSION, HELLO_PROJECT_NAME.
#include "version.h"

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
