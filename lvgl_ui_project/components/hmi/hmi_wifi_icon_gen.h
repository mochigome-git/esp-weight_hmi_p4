/**
 * @file hmi_wifi_icon_gen.h
 */

#ifndef LVGL_PRO_HMI_WIFI_ICON_GEN_H
#define LVGL_PRO_HMI_WIFI_ICON_GEN_H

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

lv_obj_t * hmi_wifi_icon_create(lv_obj_t * parent, int32_t level, lv_color_t color);
/**
 * Set the `level` property of a hmi_wifi_icon, and notify everything bound to it.
 * @param obj       pointer to a hmi_wifi_icon, or to any widget inside one
 * @param level  the new value
 */
void hmi_wifi_icon_set_level(lv_obj_t * obj, int32_t level);

/**
 * Get the current `level` property of a hmi_wifi_icon.
 * @param obj       pointer to a hmi_wifi_icon, or to any widget inside one
 * @return          the current value, or 0 if `obj` is not in a hmi_wifi_icon
 */
int32_t hmi_wifi_icon_get_level(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_HMI_WIFI_ICON_GEN_H*/