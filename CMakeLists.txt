cmake_minimum_required(VERSION 3.27)

project(promise-land)

include(CTest)
include(cmake/setup_base.cmake)
include(cmake/setup_vcpkg.cmake)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

option(BUILD_DOCS "Build documentation" OFF)
option(BUILD_TESTING "Build unit tests" OFF)

if(BUILD_TESTING)
  message(STATUS "Build unit tests: Enabled.")
  enable_testing()
else()
  message(STATUS "Build unit tests: Disabled.")
endif()

if(BUILD_DOCS)
  message(STATUS "Build documentation: Enabled.")
  add_subdirectory(docs)
endif()

# ---- Submodules ----
add_subdirectory("projects/engine")
add_subdirectory("projects/game")
