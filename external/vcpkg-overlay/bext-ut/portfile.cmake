vcpkg_from_github(
  OUT_SOURCE_PATH SOURCE_PATH
  REPO boost-ext/ut
  REF "v${VERSION}"
  SHA512 28c1b8e3498d2b59b663ce6872b97de20ae1fd39707c99d8237724683f759ffe3735155c4c1c9d19f0d55001461f8f75b917ce5e668ee9debc6315897ad8a28a
  HEAD_REF master
)

vcpkg_cmake_configure(
  SOURCE_PATH "${SOURCE_PATH}"
  OPTIONS
  -DBOOST_UT_BUILD_BENCHMARKS=OFF
  -DBOOST_UT_BUILD_EXAMPLES=OFF
  -DBOOST_UT_BUILD_TESTS=OFF
  -DINCLUDE_INSTALL_DIR=include
  -DBOOST_UT_DISABLE_MODULE=ON
)

vcpkg_cmake_install()
vcpkg_copy_pdbs()
vcpkg_cmake_config_fixup(PACKAGE_NAME ut CONFIG_PATH lib/cmake/ut-${VERSION})

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug"
  "${CURRENT_PACKAGES_DIR}/lib"
)

configure_file("${CMAKE_CURRENT_LIST_DIR}/usage"
  "${CURRENT_PACKAGES_DIR}/share/${PORT}/usage" COPYONLY)

vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE.md")
