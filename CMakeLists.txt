cmake_minimum_required(VERSION 3.21)
project(QuirewiseCharset VERSION 0.1.0 LANGUAGES C)

# Quirewise charset: bounded text encoding conversion with generated tables.
# Depends only on quirewise-types (for QwStatus).

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

option(QUIREWISE_CHARSET_BUILD_SHARED "Build as a shared library" OFF)

if(QUIREWISE_CHARSET_BUILD_SHARED)
    set(QW_LIBRARY_TYPE SHARED)
else()
    set(QW_LIBRARY_TYPE STATIC)
endif()

if(NOT TARGET Quirewise::Types)
    if(QUIREWISE_TYPES_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_TYPES_SOURCE_DIR}"
                         "${CMAKE_CURRENT_BINARY_DIR}/quirewise-types")
    else()
        find_package(QuirewiseTypes CONFIG REQUIRED)
    endif()
endif()

add_library(quirewise_charset ${QW_LIBRARY_TYPE} src/charset.c)
add_library(Quirewise::Charset ALIAS quirewise_charset)
set_target_properties(quirewise_charset PROPERTIES
    EXPORT_NAME Charset
    OUTPUT_NAME quirewise_charset
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON)
target_compile_features(quirewise_charset PUBLIC c_std_11)
target_include_directories(quirewise_charset
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(quirewise_charset PUBLIC Quirewise::Types)
if(MSVC)
    target_compile_options(quirewise_charset PRIVATE /W4)
else()
    target_compile_options(quirewise_charset PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS quirewise_charset EXPORT QuirewiseCharsetTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT QuirewiseCharsetTargets
    NAMESPACE Quirewise::
    FILE QuirewiseCharsetTargets.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseCharset)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/QuirewiseCharsetConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseCharsetConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseCharset)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseCharsetConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseCharsetConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseCharsetConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseCharset)

if(BUILD_TESTING)
    add_executable(quirewise_charset_test tests/charset_test.c)
    target_compile_features(quirewise_charset_test PRIVATE c_std_11)
    target_link_libraries(quirewise_charset_test PRIVATE Quirewise::Charset)
    add_test(NAME quirewise_charset_test COMMAND quirewise_charset_test)
endif()