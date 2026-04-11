# Invoked as: cmake -DOUT_FILE=<path> -P cmake/RefreshBuildInfo.cmake
if(NOT DEFINED OUT_FILE)
  message(FATAL_ERROR "OUT_FILE must be set")
endif()

string(TIMESTAMP HELLO_BUILD_TIMESTAMP "%Y-%m-%dT%H:%M:%SZ" UTC)
get_filename_component(_out_dir "${OUT_FILE}" DIRECTORY)
file(MAKE_DIRECTORY "${_out_dir}")

file(WRITE "${OUT_FILE}"
"#pragma once
#define HELLO_BUILD_TIMESTAMP \"${HELLO_BUILD_TIMESTAMP}\"
")
