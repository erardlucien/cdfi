cmake_minimum_required(VERSION 3.28)
target_sources(${PROJECT_NAME} PRIVATE app/main.c)
target_sources(${PROJECT_NAME}-test PRIVATE tests/main.c)
add_library(dirs app/dirs/dir.c)
add_library(asserts asserts/asserts.c)
target_include_directories(dirs PUBLIC ${CMAKE_SOURCE_DIR}/inc)
target_include_directories(asserts PUBLIC ${CMAKE_SOURCE_DIR}/inc)
# EOF
