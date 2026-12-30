/**
 * @file hmi_setting_card_gen.h
 */

#ifndef LVGL_PRO_HMI_SETTING_CARD_GEN_H
#define LVGL_PRO_HMI_SETTING_CARD_GEN_H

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

lv_obj_t * hmi_setting_card_create(lv_obj_t * parent, const char * title, const char * title_tag, const char * value, const char * value_tag, bool read_only);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_HMI_SETTING_CARD_GEN_H*/