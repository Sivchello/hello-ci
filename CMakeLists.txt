# Минимальная версия CMake, для которой написан этот файл (проверка при запуске cmake).
cmake_minimum_required(VERSION 3.16)

# Имя проекта, семантическая версия и язык: только C++ (без C).
project(HelloCI VERSION 1.0.0 LANGUAGES CXX)

# Использовать стандарт C++17 для всех целей, если не переопределено.
set(CMAKE_CXX_STANDARD 17)
# Запретить откат компилятора на более старый стандарт без явного разрешения.
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Не включать расширения GNU/MSVC для «чистого» C++17.
set(CMAKE_CXX_EXTENSIONS OFF)

# Подключить модуль CTest: включает опцию BUILD_TESTING и поддержку add_test.
include(CTest)

# Каталог в build-дереве, куда кладём сгенерированные заголовки (version.h, build_info.h).
set(HELLO_GENERATED_INCLUDE_DIR "${CMAKE_BINARY_DIR}/include")
# Скопировать шаблон version.h.in в version.h, подставив @переменные@ из CMake (только @ONLY).
configure_file(
  "${CMAKE_SOURCE_DIR}/include/version.h.in"
  "${HELLO_GENERATED_INCLUDE_DIR}/version.h"
  @ONLY
)

# Путь к заголовку с меткой времени сборки (перезаписывается при каждой сборке).
set(HELLO_BUILD_INFO_HEADER "${HELLO_GENERATED_INCLUDE_DIR}/generated/build_info.h")
# На Windows путь вида D:\a\... (раннер GitHub Actions) при передаче в shell ломается: \a — escape.
# Для аргументов cmake -D и -P используем стиль с прямыми слэшами — CMake и cmd это принимают.
string(REPLACE "\\" "/" HELLO_BUILD_INFO_HEADER_ARG "${HELLO_BUILD_INFO_HEADER}")
string(REPLACE "\\" "/" HELLO_BINARY_DIR_ARG "${CMAKE_BINARY_DIR}")
string(REPLACE "\\" "/" HELLO_REFRESH_BUILD_INFO_SCRIPT "${CMAKE_SOURCE_DIR}/cmake/RefreshBuildInfo.cmake")
# Правило: при необходимости файла build_info.h запустить скрипт RefreshBuildInfo.cmake.
add_custom_command(
  OUTPUT "${HELLO_BUILD_INFO_HEADER}"
  COMMAND "${CMAKE_COMMAND}"
          "-DOUT_FILE=${HELLO_BUILD_INFO_HEADER_ARG}"
          "-DHELLO_BINARY_DIR=${HELLO_BINARY_DIR_ARG}"
          "-P" "${HELLO_REFRESH_BUILD_INFO_SCRIPT}"
  COMMENT "Generating build_info.h"
  VERBATIM
)

# Фиктивная цель, чтобы явно зависеть от сгенерированного build_info.h до линковки hello.
add_custom_target(hello_build_info DEPENDS "${HELLO_BUILD_INFO_HEADER}")

# Статическая библиотека с логикой приветствия (удобно линковать в тесты).
add_library(hello_core STATIC
  src/hello.cpp
)
# Публичные include: исходные заголовки проекта и сгенерированные в build/.
target_include_directories(hello_core
  PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
    "${HELLO_GENERATED_INCLUDE_DIR}"
)
# Без предупреждений компилятора; предупреждение = ошибка (MSVC: /W4 /WX, GCC/Clang: -Wall -Wextra -Wpedantic -Werror).
target_compile_options(hello_core PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)

# Исполняемый файл приложения.
add_executable(hello
  src/main.cpp
)
target_compile_options(hello PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic;-Werror>
)
# Приватная линковка: hello использует hello_core, зависимость не экспортируется дальше.
target_link_libraries(hello PRIVATE hello_core)
# Сначала обновить build_info.h, затем собирать hello (порядок сборки).
add_dependencies(hello hello_build_info)

# Если тесты не отключены (-DBUILD_TESTING=OFF), подключить подкаталог с тестами.
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

# Правило установки: положить hello.exe в префикс установки в подкаталог bin (нужно для CPack).
install(TARGETS hello
  RUNTIME DESTINATION bin
)

# Имя пакета для CPack (архив/установщик).
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
# Версия пакета совпадает с project(... VERSION ...).
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
# Поле «поставщик» в метаданных пакета.
set(CPACK_PACKAGE_VENDOR "HelloCI")
# При cpack подключается скрипт: локально имя ZIP дополняется номером сборки (файл build_number.txt).
configure_file(
  "${CMAKE_SOURCE_DIR}/cmake/CPackExtra.cmake.in"
  "${CMAKE_BINARY_DIR}/CPackExtra.cmake"
  @ONLY
)
set(CPACK_PROJECT_CONFIG_FILE "${CMAKE_BINARY_DIR}/CPackExtra.cmake")
# Генерировать ZIP (без MSI/NSIS). CACHE — чтобы при отдельном запуске cpack из каталога build
# переменная попадала в CPackConfig.cmake и не было «CPack generator not specified».
set(CPACK_GENERATOR "ZIP" CACHE STRING "CPack: генераторы (ZIP и т.д.)")
# Имя архива по умолчанию; в CI можно передать -DCPACK_PACKAGE_FILE_NAME=... (версия + номер сборки).
if(NOT CPACK_PACKAGE_FILE_NAME)
  set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_NAME}")
endif()

# Подключить цели package / package_source и настройки CPack выше.
include(CPack)
