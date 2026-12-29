#
# leptonica
#

# ##############################################################################

# ##############################################################################
# SHARED LIBRARY leptonica
# ##############################################################################

file(GLOB hdr "*.h")
file(GLOB src "*.c")

string(REPLACE "-O3" "-O2" CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")

add_library(leptonica ${src} ${hdr})
target_include_directories(
  leptonica
  PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
    "$<INSTALL_INTERFACE:include>"
    "$<INSTALL_INTERFACE:include/leptonica>")
set_target_properties(
  leptonica
  PROPERTIES
    VERSION 6.0.0
    SOVERSION 6
    OUTPUT_NAME
    "leptonica$<$<BOOL:${MSVC}>:-${PROJECT_VERSION}$<$<CONFIG:DEBUG>:d>>")

if(MINGW)
  set_target_properties(
    leptonica PROPERTIES SUFFIX
                         "-${PROJECT_VERSION}${CMAKE_SHARED_LIBRARY_SUFFIX}")
endif(MINGW)

if(BUILD_SHARED_LIBS)
  target_compile_definitions(leptonica PRIVATE -DLIBLEPT_EXPORTS)
endif()

if(NOT SW_BUILD)
  if(ENABLE_GIF AND GIF_LIBRARIES)
    # find_package(GIF) does not set an include directory; a stale cache
    # entry from a failed or partial configure may leave GIF_INCLUDE_DIR
    # unset (or "NOTFOUND"), which would break the build.
    if(NOT GIF_INCLUDE_DIR OR GIF_INCLUDE_DIR MATCHES "NOTFOUND")
      # Clear a possibly stale cache entry before searching again.
      unset(GIF_INCLUDE_DIR CACHE)
      find_path(GIF_INCLUDE_DIR NAMES gif_lib.h)
    endif()
    if(GIF_INCLUDE_DIR AND NOT GIF_INCLUDE_DIR MATCHES "NOTFOUND")
      target_include_directories(leptonica PRIVATE ${GIF_INCLUDE_DIR})
    endif()
    target_link_libraries(leptonica PRIVATE ${GIF_LIBRARIES})
  endif()
  if(ENABLE_JPEG AND JPEG_LIBRARIES)
    target_include_directories(leptonica PRIVATE ${JPEG_INCLUDE_DIR})
    target_link_libraries(leptonica PRIVATE ${JPEG_LIBRARIES})
  endif()
  if(ENABLE_OPENJPEG AND OPENJPEG_LIBRARIES)
    target_include_directories(leptonica PRIVATE ${OPENJPEG_INCLUDE_DIRS})
    target_link_libraries(leptonica PRIVATE openjp2)
  endif()
  if(ENABLE_PNG AND PNG_LIBRARIES)
    target_include_directories(leptonica PRIVATE ${PNG_INCLUDE_DIRS})
    target_link_libraries(leptonica PRIVATE ${PNG_LIBRARIES})
  endif()
  if(ENABLE_TIFF AND TIFF_LIBRARIES)
    # TIFF_INCLUDE_DIRS is set by find_package(TIFF) both when the package is
    # found via its CMake config files (e.g. libtiff built from source, as in
    # the cmake-win64 workflow) and via CMake's FindTIFF module. A stale cache
    # entry from a failed or partial configure may leave the variables unset
    # (or "NOTFOUND"), so refresh them before use.
    if(NOT TIFF_INCLUDE_DIRS OR TIFF_INCLUDE_DIRS MATCHES "NOTFOUND")
      find_package(TIFF)
    endif()
    if(NOT TIFF_INCLUDE_DIRS OR TIFF_INCLUDE_DIRS MATCHES "NOTFOUND")
      # Clear possibly stale cache entries before searching again.
      unset(TIFF_INCLUDE_DIR CACHE)
      find_path(TIFF_INCLUDE_DIR NAMES tiffio.h)
      if(TIFF_INCLUDE_DIR AND NOT TIFF_INCLUDE_DIR MATCHES "NOTFOUND")
        set(TIFF_INCLUDE_DIRS "${TIFF_INCLUDE_DIR}")
      endif()
    endif()
    if(TIFF_INCLUDE_DIRS AND NOT TIFF_INCLUDE_DIRS MATCHES "NOTFOUND")
      target_include_directories(leptonica PRIVATE ${TIFF_INCLUDE_DIRS})
    endif()
    target_link_libraries(leptonica PRIVATE ${TIFF_LIBRARIES})
  endif()
  if(ENABLE_WEBP AND WebP_LIBRARIES)
    if(TARGET WebP::webp)
      target_link_libraries(leptonica PRIVATE WebP::webp)
      if(TARGET WebP::libwebpmux)
        target_link_libraries(leptonica PRIVATE WebP::libwebpmux)
      endif()
    else()
      target_link_libraries(leptonica PRIVATE ${WebP_LIBRARIES})
      target_include_directories(leptonica PRIVATE ${WebP_INCLUDE_DIR})
    endif()
  endif()
  if(ENABLE_ZLIB AND ZLIB_LIBRARIES)
    target_include_directories(leptonica PRIVATE ${ZLIB_INCLUDE_DIRS})
    target_link_libraries(leptonica PRIVATE ${ZLIB_LIBRARIES})
  endif()
endif()

if(UNIX)
  target_link_libraries(leptonica PRIVATE m)
  set(lib ${CMAKE_SHARED_LIBRARY_PREFIX})
  set(dll ${CMAKE_SHARED_LIBRARY_SUFFIX})
  set(old_target ${lib}lept${dll})
  if(SYM_LINK)
    add_custom_target(
      lept ALL
      ${CMAKE_COMMAND} -E create_symlink "$<TARGET_FILE:leptonica>"
      ${old_target}
      DEPENDS ${PROJECT_NAME}
      COMMENT "Creating lept symlink")
    install(FILES ${CMAKE_BINARY_DIR}/src/${old_target} DESTINATION ${CMAKE_INSTALL_LIBDIR})
  endif(SYM_LINK)
endif()

if(MSVC)
  target_link_libraries(leptonica PRIVATE user32.lib gdi32.lib)
endif()

if(NOT SW_BUILD)
  export(TARGETS leptonica FILE ${CMAKE_BINARY_DIR}/LeptonicaTargets.cmake)
else()
  target_link_libraries(
    leptonica
    PRIVATE org.sw.demo.gif org.sw.demo.jpeg org.sw.demo.glennrp.png
            org.sw.demo.tiff org.sw.demo.webmproject.webp
            org.sw.demo.uclouvain.openjpeg.openjp2)
  file(WRITE ${CMAKE_BINARY_DIR}/LeptonicaTargets.cmake
       "include(${CMAKE_BINARY_DIR}/cppan.cmake)\n")
  export(
    TARGETS leptonica
    APPEND
    FILE ${CMAKE_BINARY_DIR}/LeptonicaTargets.cmake)
endif()

install(
  TARGETS leptonica
  EXPORT LeptonicaTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(EXPORT LeptonicaTargets DESTINATION ${leptonica_INSTALL_CMAKE_DIR})
# utils_internal.h has prototypes of functions for use in the library only
set(install_hdr ${hdr})
list(FILTER install_hdr EXCLUDE REGEX "/utils_internal\\.h$")
install(FILES ${install_hdr} ${CMAKE_BINARY_DIR}/src/endianness.h
        DESTINATION include/leptonica)

# ##############################################################################
