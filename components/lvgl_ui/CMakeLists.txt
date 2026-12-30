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

# WHOLE_ARCHIVE: the export has empty "weak" copies of the event functions. Without it the
# linker keeps those and drops the real ones.
idf_component_register(SRCS ${LV_EDITOR_PROJECT_SOURCES} INCLUDE_DIRS "${ui_dir}" WHOLE_ARCHIVE)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${ui_list}" "${ui_dir}/user_config.cmake")

# The exported code then uses #include "lvgl.h"
target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
# Generated code: a compiler warning must not stop the firmware build
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error)
