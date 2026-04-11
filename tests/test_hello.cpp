#include <gtest/gtest.h>

#include <string>

#include "hello/hello.hpp"
#include "version.h"

TEST(Hello, GreetingContainsHello) {
  const std::string s = hello::GetGreeting();
  EXPECT_NE(s.find("Hello"), std::string::npos);
}

TEST(Hello, VersionNotEmpty) {
  EXPECT_STRNE(HELLO_VERSION, "");
}

TEST(Hello, ProjectNameMatches) {
  EXPECT_STREQ(HELLO_PROJECT_NAME, "HelloCI");
}
