# Вызывается: cmake -DOUT_FILE=... -DHELLO_BINARY_DIR=... -P cmake/RefreshBuildInfo.cmake
if(NOT DEFINED OUT_FILE)
  message(FATAL_ERROR "OUT_FILE must be set")
endif()
if(NOT DEFINED HELLO_BINARY_DIR)
  message(FATAL_ERROR "HELLO_BINARY_DIR must be set")
endif()

set(_counter_file "${HELLO_BINARY_DIR}/include/generated/build_number.txt")
if(EXISTS "${_counter_file}")
  file(READ "${_counter_file}" _n)
  string(STRIP "${_n}" _n)
  if(_n MATCHES "^[0-9]+$")
    math(EXPR _next "${_n} + 1")
  else()
    set(_next "1")
  endif()
else()
  set(_next "1")
endif()
file(WRITE "${_counter_file}" "${_next}\n")

string(TIMESTAMP HELLO_BUILD_TIMESTAMP "%Y-%m-%dT%H:%M:%SZ" UTC)
get_filename_component(_out_dir "${OUT_FILE}" DIRECTORY)
file(MAKE_DIRECTORY "${_out_dir}")

file(WRITE "${OUT_FILE}"
"#pragma once
#define HELLO_BUILD_TIMESTAMP \"${HELLO_BUILD_TIMESTAMP}\"
#define HELLO_BUILD_NUMBER ${_next}
")
