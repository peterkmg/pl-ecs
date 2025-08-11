cmake_minimum_required(VERSION 3.27)

project("pl-ecs" VERSION 1.0.0 LANGUAGES CXX)

find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(unordered_dense CONFIG REQUIRED)

set(engine_dependencies
  fmt::fmt
  spdlog::spdlog
  unordered_dense::unordered_dense
)

file(GLOB_RECURSE engine_headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")

add_library(${PROJECT_NAME} INTERFACE)

target_sources(${PROJECT_NAME}
  INTERFACE
  FILE_SET HEADERS
  TYPE HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
  FILES ${engine_headers}
)

target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_23)
target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(${PROJECT_NAME} INTERFACE ${engine_dependencies})

if(BUILD_TESTING)
  add_ut(${PROJECT_NAME} ${engine_dependencies})

  target_compile_definitions(${PROJECT_NAME}Test PRIVATE PL_LOGLEVEL_INFO)

  if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    if(MSVC)
      target_compile_options(${PROJECT_NAME}Test PRIVATE /O3)
    else()
      target_compile_options(${PROJECT_NAME}Test PRIVATE -O3)
    endif()
  endif()

  if(MSVC)
    target_compile_options(${PROJECT_NAME}Test PRIVATE /W4)
  else()
    target_compile_options(${PROJECT_NAME}Test PRIVATE -Wall -Wextra -Wpedantic)
  endif()

  message(STATUS "Engine tests configured with info-level logging")
endif()
