project("PLGame" VERSION 1.0.0 LANGUAGES CXX)

set(game ${PROJECT_NAME})

file(GLOB_RECURSE headers "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE sources "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

find_package(fmt CONFIG REQUIRED)

set(dependencies fmt::fmt raylib)

add_executable(${game} ${headers} ${sources})

set_target_properties(${game} PROPERTIES ENABLE_EXPORTS ON)

if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_options(${engine} PRIVATE -O3)
endif()

target_compile_options(${game} PRIVATE -Wall -Wextra)
target_compile_definitions(${game} PRIVATE _UNICODE)
target_compile_features(${game} PRIVATE cxx_std_23)
target_precompile_headers(${game} PRIVATE PCH.h)
target_include_directories(${game} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${game} PRIVATE ${engine} ${dependencies})

if(WIN32)
  file(GLOB engine_libs "${${engine}_BINARY_DIR}/*.dll" "${${engine}_BINARY_DIR}/*.pdb")

  add_custom_command(TARGET ${game} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${engine_libs} $<TARGET_FILE_DIR:${game}>
    COMMAND_EXPAND_LISTS
  )
endif()

add_custom_command(TARGET ${game} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/resources" $<TARGET_FILE_DIR:${game}>/resources
  COMMAND_EXPAND_LISTS
)

# ---- Tests ----
if(BUILD_TESTING)
  add_ut(${game} ${dependencies})
  target_include_directories(${game}Test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
endif()
