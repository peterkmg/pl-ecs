cmake_minimum_required(VERSION 3.27)

project(promise-land)

include(CTest)
include(cmake/setup_base.cmake)
include(cmake/setup_vcpkg.cmake)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

# ---- Submodules ----
add_subdirectory("projects/engine")
add_subdirectory("projects/game")
