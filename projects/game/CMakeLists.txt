project("PLGame" VERSION 1.0.0 LANGUAGES CXX)

file(GLOB_RECURSE headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE sources "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

find_package(fmt CONFIG REQUIRED)
find_package(doctest CONFIG REQUIRED)

add_executable(${PROJECT_NAME} ${headers} ${sources})
target_compile_definitions(${PROJECT_NAME} PRIVATE _UNICODE)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_precompile_headers(${PROJECT_NAME} PRIVATE PCH.h)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include)
target_link_libraries(${PROJECT_NAME} PRIVATE PLEngine fmt::fmt doctest::doctest)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)

if(WIN32)
  foreach(entry ${PLEngine_LIBS})
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy ${entry} ${CMAKE_CURRENT_BINARY_DIR}
    )
  endforeach()
endif()

# ---- Tests ----
if(BUILD_TESTING)
  enable_testing()

  list(FILTER sources EXCLUDE REGEX "main.cpp$")

  add_executable(${PROJECT_NAME}Test ${headers} ${sources})
  target_compile_definitions(${PROJECT_NAME}Test PRIVATE _UNICODE BUILD_UNIT_TESTS)
  target_compile_features(${PROJECT_NAME}Test PRIVATE cxx_std_23)
  target_precompile_headers(${PROJECT_NAME}Test PRIVATE PCH.h)
  target_include_directories(${PROJECT_NAME}Test PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include)
  target_link_libraries(${PROJECT_NAME}Test PRIVATE PLEngine fmt::fmt doctest::doctest)

  doctest_discover_tests(${PROJECT_NAME}Test)
endif()
