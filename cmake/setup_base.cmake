macro(set_from_environment VARIABLE)
  if(NOT DEFINED ${VARIABLE} AND DEFINED ENV{${VARIABLE}})
    set(${VARIABLE} $ENV{${VARIABLE}})
  endif()
endmacro()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

# set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR}/package)

macro(add_ut tar deps)
  file(GLOB_RECURSE test_headers "${CMAKE_CURRENT_SOURCE_DIR}/test/*.h")
  file(GLOB_RECURSE test_sources "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp" EXCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/test/main.cpp")

  add_executable(${tar}Test "test/main.cpp" ${test_headers} ${test_sources})
  target_precompile_headers(${tar}Test PRIVATE PCH.h)
  target_compile_definitions(${tar}Test PRIVATE BOOST_UT_DISABLE_MODULE)
  target_link_libraries(${tar}Test PUBLIC ${tar} ${deps})
  target_compile_features(${tar}Test PRIVATE cxx_std_20)

  add_test(NAME ${tar}Test COMMAND ${tar}Test)
endmacro()
