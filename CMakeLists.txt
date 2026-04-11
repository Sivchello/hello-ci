cmake_minimum_required(VERSION 3.16)

project(HelloCI VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

set(HELLO_GENERATED_INCLUDE_DIR "${CMAKE_BINARY_DIR}/include")
configure_file(
  "${CMAKE_SOURCE_DIR}/include/version.h.in"
  "${HELLO_GENERATED_INCLUDE_DIR}/version.h"
  @ONLY
)

set(HELLO_BUILD_INFO_HEADER "${HELLO_GENERATED_INCLUDE_DIR}/generated/build_info.h")
add_custom_command(
  OUTPUT "${HELLO_BUILD_INFO_HEADER}"
  COMMAND "${CMAKE_COMMAND}"
          -DOUT_FILE="${HELLO_BUILD_INFO_HEADER}"
          -P "${CMAKE_SOURCE_DIR}/cmake/RefreshBuildInfo.cmake"
  COMMENT "Generating build_info.h"
  VERBATIM
)

add_custom_target(hello_build_info DEPENDS "${HELLO_BUILD_INFO_HEADER}")

add_library(hello_core STATIC
  src/hello.cpp
)
target_include_directories(hello_core
  PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
    "${HELLO_GENERATED_INCLUDE_DIR}"
)

add_executable(hello
  src/main.cpp
)
target_link_libraries(hello PRIVATE hello_core)
add_dependencies(hello hello_build_info)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

install(TARGETS hello
  RUNTIME DESTINATION bin
)

set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VENDOR "HelloCI")
set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_NAME}")

include(CPack)
