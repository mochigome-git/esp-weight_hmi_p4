# CMake project for ESP32-P4 Weighing Scale HMI
# Target: ESP32-P4 (Waveshare ESP32-P4-WIFI6-Touch-LCD-10.1)

cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

set(EXTRA_COMPONENT_DIRS "${CMAKE_SOURCE_DIR}/components")


# Reads a UUID from a file at project root and exposes it as DEFAULT_<name>.
# Only used when NVS has no saved value (see weight_config.c).
function(read_uuid_file name)
    set(path "${CMAKE_SOURCE_DIR}/${name}")

    # GLOB + CONFIGURE_DEPENDS is re-checked on every build, so creating,
    # editing or deleting the file triggers a reconfigure automatically.
    # (A plain if(EXISTS) only runs at configure time - a file added later
    # was never noticed, which is why MACHINE_ID was ignored.)
    file(GLOB found CONFIGURE_DEPENDS "${path}")
    if(NOT found)
        message(WARNING "${name} file not found - no default ${name} compiled in")
        return()
    endif()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")

    # First line that contains a hex digit (skips blank lines)
    file(STRINGS "${path}" val REGEX "[0-9a-fA-F]" LIMIT_COUNT 1)
    # Drop anything that isn't hex or '-': UTF-8 BOM, CR from CRLF, spaces,
    # quotes - all common when the file is created in a Windows editor
    string(REGEX REPLACE "[^0-9a-fA-F-]" "" val "${val}")
    string(TOLOWER "${val}" val)
    string(LENGTH "${val}" len)

    # CMake regex has no {n} quantifier, so check shape + length
    if(NOT len EQUAL 36 OR
       NOT val MATCHES "^[0-9a-f]+-[0-9a-f]+-[0-9a-f]+-[0-9a-f]+-[0-9a-f]+$")
        message(FATAL_ERROR "${name} does not contain a valid UUID: '${val}'")
    endif()

    add_compile_definitions(DEFAULT_${name}="${val}")
    message(STATUS "Default ${name}: ${val}")
endfunction()

# Images for OTA go to every HMI, so they must not carry the ids of one unit:
# weight_config.c overwrites the saved ids when the build's ids are new to it.
# tools/ota_release.py sets this.
option(OTA_IMAGE "Build without DEVICE_ID / MACHINE_ID" OFF)
if(OTA_IMAGE)
    message(STATUS "OTA image: no default DEVICE_ID / MACHINE_ID")
else()
    read_uuid_file(DEVICE_ID)
    read_uuid_file(MACHINE_ID)
endif()

# Firmware version = nearest git tag, i.e. the tag of the GitHub release
# ("v1.0.5" -> "1.0.5"; 3 commits after it -> "1.0.5-3-gabc1234").
# Falls back to the VERSION file when there is no tag or no git.
# ESP-IDF stores PROJECT_VER in the app descriptor, so firmware code reads it
# with esp_app_get_description()->version.
function(read_project_version out)
    find_package(Git QUIET)
    set(ver "")
    if(GIT_FOUND)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" describe --tags --match "v[0-9]*"
            WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
            OUTPUT_VARIABLE ver ERROR_VARIABLE err
            OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_STRIP_TRAILING_WHITESPACE)
        string(REGEX REPLACE "^v" "" ver "${ver}")

        # Reconfigure when a tag is fetched, moved or deleted, or HEAD moves.
        # Otherwise an existing build directory would keep the old version.
        foreach(what --git-dir --git-common-dir)
            execute_process(
                COMMAND "${GIT_EXECUTABLE}" rev-parse ${what}
                WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
                OUTPUT_VARIABLE dir ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)
            if(dir)
                get_filename_component(dir "${dir}" ABSOLUTE BASE_DIR "${CMAKE_SOURCE_DIR}")
                file(GLOB refs CONFIGURE_DEPENDS
                    "${dir}/HEAD" "${dir}/logs/HEAD" "${dir}/packed-refs")
                file(GLOB_RECURSE tags CONFIGURE_DEPENDS "${dir}/refs/tags/*")
                set_property(DIRECTORY APPEND PROPERTY
                    CMAKE_CONFIGURE_DEPENDS ${refs} ${tags})
            endif()
        endforeach()
    endif()

    if(NOT ver)
        set(path "${CMAKE_SOURCE_DIR}/VERSION")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")
        file(STRINGS "${path}" ver LIMIT_COUNT 1)
        string(STRIP "${ver}" ver)
        message(WARNING "No version from git (${err}) - using VERSION file: ${ver}. "
            "Run 'git fetch --tags' if the release exists on GitHub.")
    endif()

    message(STATUS "Firmware version: ${ver}")
    set(${out} "${ver}" PARENT_SCOPE)
endfunction()

set(FW_VERSION "" CACHE STRING "Firmware version, e.g. 1.0.5 (empty = from git)")
if(FW_VERSION)
    set(PROJECT_VER "${FW_VERSION}")
else()
    read_project_version(PROJECT_VER)
endif()

project(esp-weight_hmi_p4)

target_compile_options(__idf_chmorgan__esp-audio-player PRIVATE
    -Wno-ignored-qualifiers
)

# GCC 14 is overly strict about string truncation. We size buffers
# intentionally and accept truncation where it occurs.
idf_build_set_property(COMPILE_OPTIONS
    "-Wno-error=stringop-truncation;-Wno-error=format-truncation"
    APPEND
)
