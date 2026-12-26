cmake_minimum_required(VERSION 3.20)

project(prime_palindrome VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(PRIME_PALINDROME_WERROR "Treat compiler warnings as errors" OFF)
option(PRIME_PALINDROME_SANITIZE "Build with AddressSanitizer and UBSan" OFF)

function(enable_project_warnings target)
  if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
    if(PRIME_PALINDROME_WERROR)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

# --- CLN dependency ---------------------------------------------------------

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
  pkg_check_modules(CLN QUIET IMPORTED_TARGET cln)
endif()

add_library(cln_dependency INTERFACE)
if(TARGET PkgConfig::CLN)
  target_link_libraries(cln_dependency INTERFACE PkgConfig::CLN)
else()
  find_path(CLN_INCLUDE_DIR NAMES cln/cln.h
    HINTS /opt/homebrew/include /usr/local/include)
  find_library(CLN_LIBRARY NAMES cln
    HINTS /opt/homebrew/lib /usr/local/lib)
  if(NOT CLN_INCLUDE_DIR OR NOT CLN_LIBRARY)
    message(FATAL_ERROR
      "CLN not found. Install it (brew install cln or apt install libcln-dev) "
      "or set CLN_INCLUDE_DIR and CLN_LIBRARY.")
  endif()
  target_include_directories(cln_dependency INTERFACE ${CLN_INCLUDE_DIR})
  target_link_libraries(cln_dependency INTERFACE ${CLN_LIBRARY})
endif()

if(PRIME_PALINDROME_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# --- Targets ----------------------------------------------------------------

add_library(prime_palindrome_core STATIC src/prime_palindrome.cpp)
target_include_directories(prime_palindrome_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(prime_palindrome_core PUBLIC cln_dependency)
enable_project_warnings(prime_palindrome_core)

add_executable(prime-palindrome src/main.cpp)
target_link_libraries(prime-palindrome PRIVATE prime_palindrome_core)
enable_project_warnings(prime-palindrome)

include(GNUInstallDirs)
install(TARGETS prime-palindrome RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# --- Tests ------------------------------------------------------------------

include(CTest)
if(BUILD_TESTING)
  find_package(Catch2 3 QUIET)
  if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.8.1)
    FetchContent_MakeAvailable(Catch2)
  endif()

  add_executable(prime_palindrome_tests tests/test_prime_palindrome.cpp)
  target_link_libraries(prime_palindrome_tests PRIVATE
    prime_palindrome_core Catch2::Catch2WithMain)
  enable_project_warnings(prime_palindrome_tests)

  include(Catch)
  catch_discover_tests(prime_palindrome_tests)

  add_test(NAME cli_help COMMAND prime-palindrome --help)
  set_tests_properties(cli_help PROPERTIES
    PASS_REGULAR_EXPRESSION "Usage: .*--print-palindromes")

  add_test(NAME cli_unknown_argument COMMAND prime-palindrome --no-such-flag)
  set_tests_properties(cli_unknown_argument PROPERTIES WILL_FAIL TRUE)

  add_test(NAME cli_missing_upper_part COMMAND prime-palindrome)
  set_tests_properties(cli_missing_upper_part PROPERTIES WILL_FAIL TRUE)

  add_test(NAME cli_bad_upper_part COMMAND prime-palindrome 12a3)
  set_tests_properties(cli_bad_upper_part PROPERTIES WILL_FAIL TRUE)

  add_test(NAME cli_short_upper_part COMMAND prime-palindrome 7)
  set_tests_properties(cli_short_upper_part PROPERTIES WILL_FAIL TRUE)
endif()

# --- Tooling ----------------------------------------------------------------

set(FORMAT_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/prime_palindrome.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/prime_palindrome.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_prime_palindrome.cpp)

find_program(CLANG_FORMAT_EXE NAMES clang-format
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_FORMAT_EXE)
  add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${FORMAT_SOURCES}
    COMMENT "Formatting C++ sources")
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${FORMAT_SOURCES}
    COMMENT "Checking C++ formatting")
endif()

find_program(CLANG_TIDY_EXE NAMES clang-tidy
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_TIDY_EXE)
  add_custom_target(tidy
    COMMAND ${CLANG_TIDY_EXE} -p ${CMAKE_BINARY_DIR} --quiet
      ${CMAKE_CURRENT_SOURCE_DIR}/src/prime_palindrome.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running clang-tidy"
    USES_TERMINAL)
endif()
