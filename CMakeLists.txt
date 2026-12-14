cmake_minimum_required(VERSION 3.28)
project(cdfi LANGUAGES C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(${PROJECT_NAME})
add_executable(${PROJECT_NAME}-test)
add_subdirectory(src)

target_include_directories(${PROJECT_NAME} PRIVATE inc)
target_include_directories(${PROJECT_NAME}-test PRIVATE inc)
target_link_libraries(${PROJECT_NAME}-test PRIVATE
  dirs
  files
  invalid
  tst_asserts)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
  if(MSVC)
    target_compile_options(my_app PRIVATE /fsanitize=address)
  else()
    # Works for GCC and Clang
    target_compile_options(my_app PRIVATE -fsanitize=address
        -fno-omit-frame-pointer -g)
    target_link_options(my_app PRIVATE -fsanitize=address)
  endif()
endif()
target_compile_features(${PROJECT_NAME} PRIVATE c_std_17)
add_custom_target(run_test
    COMMAND "${CMAKE_BINARY_DIR}/bin/${PROJECT_NAME}-test"
    DEPENDS ${PROJECT_NAME}-test
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL
)
