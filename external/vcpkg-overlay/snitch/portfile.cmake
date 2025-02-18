vcpkg_from_github(
  OUT_SOURCE_PATH SOURCE_PATH
  REPO snitch-org/snitch
  REF "v${VERSION}"
  SHA512 29b184b576093789b2d513581ccecd22e1b745dea7718ccfe37bfef1760371c04b077483efdcc4f881db2f7e6b520e967f5aacb5126729128e5e62c42365f450
)

vcpkg_cmake_configure(
  SOURCE_PATH "${SOURCE_PATH}"
  OPTIONS
  -DCMAKE_CXX_STANDARD=23
)

vcpkg_cmake_install()
vcpkg_cmake_config_fixup(
  CONFIG_PATH lib/cmake/snitch
)

vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE")

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/share")
