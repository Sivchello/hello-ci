#include <iostream>

#include "hello/hello.hpp"
#include "version.h"
#include "generated/build_info.h"

int main() {
  std::cout << hello::GetGreeting() << '\n';
  std::cout << HELLO_PROJECT_NAME << " " << HELLO_VERSION << '\n';
  std::cout << "Build: " << HELLO_BUILD_TIMESTAMP << '\n';
  return 0;
}
