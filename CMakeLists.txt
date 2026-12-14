cmake_minimum_required(VERSION 3.28)
project(cdfi LANGUAGES C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)
if(ENABLE_SANITIZERS)
  add_compile_options(
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
    -fno-sanitize-recover=all
    -g
  )
  add_link_options(-fsanitize=address,undefined)
endif()

add_library(project_warnings INTERFACE)

target_compile_options(project_warnings INTERFACE
  -Wall
  -Wextra
  -Wpedantic
  -Wshadow
  -Wconversion
  -Wsign-conversion
  -Wdouble-promotion
  -Wformat=2
  -Wundef
  -Wnull-dereference
  -Wstrict-prototypes
  -Wold-style-definition
  -Wmissing-prototypes
  -Wmissing-declarations
  -Wwrite-strings
  -Wvla
)

option(ENABLE_WERROR "Treat compiler warnings as errors" OFF)
if(ENABLE_WERROR)
  target_compile_options(project_warnings INTERFACE -Werror)
endif()

add_executable(${PROJECT_NAME})
add_executable(${PROJECT_NAME}-test)
add_subdirectory(src)

target_include_directories(${PROJECT_NAME} PRIVATE inc)
target_include_directories(${PROJECT_NAME}-test PRIVATE inc)
target_link_libraries(${PROJECT_NAME}-test PRIVATE
  project_warnings
  dirs
  files
  invalid
  tst_asserts)

target_compile_features(${PROJECT_NAME}-test PRIVATE c_std_17)
target_compile_features(${PROJECT_NAME} PRIVATE c_std_17)
add_custom_target(run_test
    COMMAND "${CMAKE_BINARY_DIR}/bin/${PROJECT_NAME}-test"
    DEPENDS ${PROJECT_NAME}-test
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL
)
