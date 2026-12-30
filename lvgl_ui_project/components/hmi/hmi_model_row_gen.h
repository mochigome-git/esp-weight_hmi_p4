/**
 * @file hmi_model_row_gen.h
 */

#ifndef LVGL_PRO_HMI_MODEL_ROW_GEN_H
#define LVGL_PRO_HMI_MODEL_ROW_GEN_H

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

lv_obj_t * hmi_model_row_create(lv_obj_t * parent, const char * model, const char * lower, const char * standard, const char * upper);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_HMI_MODEL_ROW_GEN_H*/