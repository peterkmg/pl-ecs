cmake_minimum_required(VERSION 3.27)

project("PLEngine" VERSION 1.0.0 LANGUAGES CXX)

set(engine ${PROJECT_NAME})
set(engine_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})

find_path(RAYLIB_CPP_INCLUDE_DIR "raylib.hpp")
find_package(raylib CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(doctest CONFIG REQUIRED)

file(GLOB_RECURSE headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE sources "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(${PROJECT_NAME} SHARED ${headers} ${sources})

target_sources(${PROJECT_NAME}
  PRIVATE
  ${sources}
  PUBLIC
  FILE_SET public_headers
  TYPE HEADERS
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
  FILES ${headers}
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_precompile_headers(${PROJECT_NAME} PRIVATE PCH.h)
target_compile_definitions(${PROJECT_NAME} PRIVATE _UNICODE)
target_include_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_CPP_INCLUDE_DIR})
target_link_libraries(
  ${PROJECT_NAME}
  PRIVATE fmt::fmt doctest::doctest
  PUBLIC raylib
)

install(TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME}Targets
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  FILE_SET public_headers DESTINATION include
)

if(WIN32)
  set(PLEngine_LIBS
    "${CMAKE_CURRENT_BINARY_DIR}/glfw3.dll"
    "${CMAKE_CURRENT_BINARY_DIR}/raylib.dll"
    "${CMAKE_CURRENT_BINARY_DIR}/PLEngine.pdb"
    "${CMAKE_CURRENT_BINARY_DIR}/PLEngine.dll"
    CACHE INTERNAL "PLEngine_LIBS"
  )

  # Add shared libraries to package
  install(FILES ${PLEngine_LIBS} DESTINATION bin)
endif()

# ---- Tests ----
if(BUILD_TESTING)
  message(STATUS "Unittest building ENABLED.")
  enable_testing()

  add_executable(${PROJECT_NAME}Test ${headers} ${sources})
  target_compile_definitions(${PROJECT_NAME}Test PRIVATE _UNICODE BUILD_UNIT_TESTS)
  target_precompile_headers(${PROJECT_NAME}Test PRIVATE PCH.h)
  target_include_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_CPP_INCLUDE_DIR})
  target_link_libraries(
    ${PROJECT_NAME}Test
    PRIVATE fmt::fmt doctest::doctest
    PUBLIC raylib
  )
  target_compile_features(${PROJECT_NAME}Test PRIVATE cxx_std_23)

  include(${doctest_DIR}/doctest.cmake)
  doctest_discover_tests(${PROJECT_NAME}Test)
endif()
