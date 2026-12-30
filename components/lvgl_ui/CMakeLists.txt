# Builds the C code that the LVGL Pro Editor exports into lvgl_ui_project/.
#
# To update the screens: export in the Editor (Ctrl+B), then build the firmware.
# The file list comes from the export, so new screens need no change here.
# Without an export this component is empty and the firmware still builds.

get_filename_component(ui_dir "${CMAKE_CURRENT_LIST_DIR}/../../lvgl_ui_project" ABSOLUTE)
set(ui_list "${ui_dir}/file_list_gen.cmake")

# Reconfigure when the first export appears or the file list changes.
# (ESP-IDF also reads this file in script mode, where CONFIGURE_DEPENDS is an error.)
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    file(GLOB found CONFIGURE_DEPENDS "${ui_list}")
endif()

if(NOT EXISTS "${ui_list}")
    idf_component_register()
    message(STATUS "lvgl_ui: no exported C code in lvgl_ui_project - skipped")
    return()
endif()

set(LV_EDITOR_PROJECT_SOURCES)
include("${ui_dir}/user_config.cmake")   # hand-written C files
include("${ui_list}")                    # exported C files

# WHOLE_ARCHIVE: the linker must see our event functions next to the empty ones made below.
idf_component_register(SRCS ${LV_EDITOR_PROJECT_SOURCES} INCLUDE_DIRS "${ui_dir}" WHOLE_ARCHIVE)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${ui_list}" "${ui_dir}/user_config.cmake" "${ui_dir}/lvgl_ui_project_gen.c")

# The export compiles its empty event functions only for the Editor preview. Make the same
# "weak" ones here, so an event that is new in the Editor and has no C code yet does nothing
# instead of breaking the build. A real function with the same name always wins.
file(STRINGS "${ui_dir}/lvgl_ui_project_gen.c" weak_lines REGEX "^void __attribute__\\(\\(weak\\)\\)")
set(stubs "#include \"lvgl.h\"\n")
foreach(line IN LISTS weak_lines)
    string(APPEND stubs "${line} { LV_UNUSED(e); }\n")
endforeach()
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/event_stubs.c" CONTENT "${stubs}" @ONLY)
target_sources(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/event_stubs.c")

# The exported code then uses #include "lvgl.h"
target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
# Generated code: a compiler warning must not stop the firmware build
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error)
