cmake_minimum_required(VERSION 3.27)

project("PLEngine" VERSION 1.0.0 LANGUAGES CXX)

set(engine ${PROJECT_NAME} CACHE STRING "Engine library name")
set(${engine}_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}" CACHE STRING "Engine binary directory")

set(engine ${engine})
set(engine_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})

find_package(raylib CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(unordered_dense CONFIG REQUIRED)

set(dependencies raylib fmt::fmt spdlog::spdlog unordered_dense::unordered_dense)

file(GLOB_RECURSE headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE sources "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(${engine} SHARED ${headers} ${sources})

target_sources(${engine}
  PRIVATE
  ${sources}
  PUBLIC
  FILE_SET public_headers
  TYPE HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
  FILES ${headers}
)

if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(${engine} PRIVATE -O3)
# else()
  # target_compile_options(${engine} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  # target_link_options(${engine} PRIVATE -fsanitize=address,undefined)
endif()

if(MSVC)
  target_compile_options(${engine} PRIVATE /W4)
else()
  target_compile_options(${engine} PRIVATE -Wall -Wextra)
endif()

# set_property(TARGET ${engine} PROPERTY POSITION_INDEPENDENT_CODE ON)
target_compile_features(${engine} PRIVATE cxx_std_23)
target_precompile_headers(${engine} PRIVATE PCH.h)
target_include_directories(${engine} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(${engine} PUBLIC ${dependencies})

# ---- Tests ----
if(BUILD_TESTING)
  add_ut(${engine} ${dependencies})
endif()
