#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "fltk::fltk" for configuration "Release"
set_property(TARGET fltk::fltk APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::fltk PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "C;CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libfltk.a"
  )

list(APPEND _cmake_import_check_targets fltk::fltk )
list(APPEND _cmake_import_check_files_for_fltk::fltk "${_IMPORT_PREFIX}/lib/libfltk.a" )

# Import target "fltk::forms" for configuration "Release"
set_property(TARGET fltk::forms APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::forms PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_forms.a"
  )

list(APPEND _cmake_import_check_targets fltk::forms )
list(APPEND _cmake_import_check_files_for_fltk::forms "${_IMPORT_PREFIX}/lib/libfltk_forms.a" )

# Import target "fltk::images" for configuration "Release"
set_property(TARGET fltk::images APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::images PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_images.a"
  )

list(APPEND _cmake_import_check_targets fltk::images )
list(APPEND _cmake_import_check_files_for_fltk::images "${_IMPORT_PREFIX}/lib/libfltk_images.a" )

# Import target "fltk::gl" for configuration "Release"
set_property(TARGET fltk::gl APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::gl PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_gl.a"
  )

list(APPEND _cmake_import_check_targets fltk::gl )
list(APPEND _cmake_import_check_files_for_fltk::gl "${_IMPORT_PREFIX}/lib/libfltk_gl.a" )

# Import target "fltk::fltk-shared" for configuration "Release"
set_property(TARGET fltk::fltk-shared APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::fltk-shared PROPERTIES
  IMPORTED_IMPLIB_RELEASE "${_IMPORT_PREFIX}/lib/libfltk.dll.a"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/libfltk-1.4.dll"
  )

list(APPEND _cmake_import_check_targets fltk::fltk-shared )
list(APPEND _cmake_import_check_files_for_fltk::fltk-shared "${_IMPORT_PREFIX}/lib/libfltk.dll.a" "${_IMPORT_PREFIX}/bin/libfltk-1.4.dll" )

# Import target "fltk::forms-shared" for configuration "Release"
set_property(TARGET fltk::forms-shared APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::forms-shared PROPERTIES
  IMPORTED_IMPLIB_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_forms.dll.a"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/libfltk_forms-1.4.dll"
  )

list(APPEND _cmake_import_check_targets fltk::forms-shared )
list(APPEND _cmake_import_check_files_for_fltk::forms-shared "${_IMPORT_PREFIX}/lib/libfltk_forms.dll.a" "${_IMPORT_PREFIX}/bin/libfltk_forms-1.4.dll" )

# Import target "fltk::images-shared" for configuration "Release"
set_property(TARGET fltk::images-shared APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::images-shared PROPERTIES
  IMPORTED_IMPLIB_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_images.dll.a"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/libfltk_images-1.4.dll"
  )

list(APPEND _cmake_import_check_targets fltk::images-shared )
list(APPEND _cmake_import_check_files_for_fltk::images-shared "${_IMPORT_PREFIX}/lib/libfltk_images.dll.a" "${_IMPORT_PREFIX}/bin/libfltk_images-1.4.dll" )

# Import target "fltk::gl-shared" for configuration "Release"
set_property(TARGET fltk::gl-shared APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::gl-shared PROPERTIES
  IMPORTED_IMPLIB_RELEASE "${_IMPORT_PREFIX}/lib/libfltk_gl.dll.a"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/libfltk_gl-1.4.dll"
  )

list(APPEND _cmake_import_check_targets fltk::gl-shared )
list(APPEND _cmake_import_check_files_for_fltk::gl-shared "${_IMPORT_PREFIX}/lib/libfltk_gl.dll.a" "${_IMPORT_PREFIX}/bin/libfltk_gl-1.4.dll" )

# Import target "fltk::fluid" for configuration "Release"
set_property(TARGET fltk::fluid APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::fluid PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/fluid.exe"
  )

list(APPEND _cmake_import_check_targets fltk::fluid )
list(APPEND _cmake_import_check_files_for_fltk::fluid "${_IMPORT_PREFIX}/bin/fluid.exe" )

# Import target "fltk::fluid-cmd" for configuration "Release"
set_property(TARGET fltk::fluid-cmd APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(fltk::fluid-cmd PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/bin/fluid-cmd.exe"
  )

list(APPEND _cmake_import_check_targets fltk::fluid-cmd )
list(APPEND _cmake_import_check_files_for_fltk::fluid-cmd "${_IMPORT_PREFIX}/bin/fluid-cmd.exe" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
