cmake_minimum_required(VERSION 3.27)

project(promise-land)

# ---- Options ----

# # Use system vcpkg
option(USE_SYSTEM_VCPKG "Use system vcpkg" OFF)

# ---- Macros ----
macro(set_from_environment VARIABLE)
  if(NOT DEFINED ${VARIABLE} AND DEFINED ENV{${VARIABLE}})
    set(${VARIABLE} $ENV{${VARIABLE}})
  endif()
endmacro()

# ---- Config ----
if(USE_SYSTEM_VCPKG)
  set_from_environment(VCPKG_ROOT)

  if(NOT DEFINED VCPKG_ROOT)
    set(msg "VCPKG_ROOT is not defined and submodules aren't initialized!")
    set(msg "${msg}\nUse commands below to initialize:")
    set(msg "${msg}\n  git submodule init")
    set(msg "${msg}\n  git submodule update")
    message(FATAL_ERROR ${msg})
  endif()
else()
  set(VCPKG_ROOT ${CMAKE_SOURCE_DIR}/external/vcpkg)
endif()

if(NOT DEFINED VCPKG_TARGET_TRIPLET)
  if(WIN32)
    set(VCPKG_TARGET_TRIPLET "x64-windows")
  elseif(APPLE)
    set(VCPKG_TARGET_TRIPLET "x64-osx")
  else()
    set(VCPKG_TARGET_TRIPLET "x64-linux-dynamic")
  endif()
endif()

# ---- Vcpkg ----
set(CMAKE_TOOLCHAIN_FILE ${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake)
include(${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG OFF)

# ---- Submodules ----
add_subdirectory("projects/engine")
add_subdirectory("projects/game")
