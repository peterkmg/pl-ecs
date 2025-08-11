cmake_minimum_required(VERSION 3.27)

project("pl-game" VERSION 1.0.0 LANGUAGES CXX)

find_package(fmt CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)

set(game_dependencies
  pl-ecs
  fmt::fmt
  raylib
)

file(GLOB_RECURSE game_headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE game_sources "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(${PROJECT_NAME} ${game_headers} ${game_sources})

set_target_properties(${PROJECT_NAME} PROPERTIES
  ENABLE_EXPORTS ON
  CXX_STANDARD 23
  CXX_STANDARD_REQUIRED ON
)

if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /O2)
  else()
    target_compile_options(${PROJECT_NAME} PRIVATE -O3)
  endif()
endif()

if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
  target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_compile_definitions(${PROJECT_NAME} PRIVATE _UNICODE)
target_precompile_headers(${PROJECT_NAME} PRIVATE PCH.h)
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME} PRIVATE ${game_dependencies})

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/resources"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/resources
  COMMENT "Copying game resources to build directory"
)

if(BUILD_TESTING)
  add_ut(${PROJECT_NAME} ${game_dependencies})
endif()
