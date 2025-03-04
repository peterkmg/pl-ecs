file(GLOB ENGINE_LIBS "${ENGINE_BINARY_DIR}/*.dll" "${ENGINE_BINARY_DIR}/*.pdb")

if(ENGINE_LIBS)
  message(STATUS "Copying dynamic libraries: ${ENGINE_BINARY_DIR} --> ${GAME_BINARY_DIR}")
  file(COPY ${ENGINE_LIBS} DESTINATION ${GAME_BINARY_DIR})
else()
  message(STATUS "Nothing to copy")
endif()
