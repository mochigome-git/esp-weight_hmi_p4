/**
 * @file hmi_keyboard_gen.h
 */

#ifndef LVGL_PRO_HMI_KEYBOARD_GEN_H
#define LVGL_PRO_HMI_KEYBOARD_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * hmi_keyboard_create(lv_obj_t * parent, lv_obj_t * textarea, lv_keyboard_mode_t mode, bool numbers, bool japanese);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_HMI_KEYBOARD_GEN_H*/