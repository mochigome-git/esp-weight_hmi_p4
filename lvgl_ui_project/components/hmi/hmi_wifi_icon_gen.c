/**
 * @file hmi_wifi_icon_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_wifi_icon_gen.h"
#include "../../lvgl_ui_project.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * level;
} hmi_wifi_icon_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t hmi_wifi_icon_get_instance_event;
static void hmi_wifi_icon_get_instance_cb(lv_event_t * e);
static hmi_wifi_icon_t * hmi_wifi_icon_get_instance(lv_obj_t * obj);
static void hmi_wifi_icon_destroy_instance(hmi_wifi_icon_t * inst);
static void hmi_wifi_icon_delete_cb(lv_event_t * e);
static void hmi_wifi_icon_monoicon_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_icon_monoicon_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_icon_monoicon_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_icon_monoicon_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_wifi_icon_create(lv_obj_t * parent, int32_t level, lv_color_t color)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    if(hmi_wifi_icon_get_instance_event == 0) hmi_wifi_icon_get_instance_event = lv_event_register_id();
    hmi_wifi_icon_t * inst = lv_malloc(sizeof(hmi_wifi_icon_t));
    lv_memzero(inst, sizeof(hmi_wifi_icon_t));
    inst->level = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->level, level);

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "hmi_wifi_icon_#");
        lv_obj_add_event_cb(lv_obj_0, hmi_wifi_icon_get_instance_cb, hmi_wifi_icon_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, ICON_SIZE);
        lv_obj_set_height(lv_obj_0, ICON_SIZE);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_clear, 0);
        lv_obj_t * monoicon_0 = monoicon_create(lv_obj_0, icon_wifi);
        lv_obj_set_style_image_recolor(monoicon_0, color, 0);
        lv_obj_set_style_image_opa(monoicon_0, (255 * 30 / 100), 0);

        lv_obj_t * monoicon_1 = monoicon_create(lv_obj_0, icon_wifi);
        lv_obj_set_style_image_recolor(monoicon_1, color, 0);
        lv_subject_add_observer_obj(inst->level, hmi_wifi_icon_monoicon_1_hidden_binding_cb, monoicon_1, inst);

        lv_obj_t * monoicon_2 = monoicon_create(lv_obj_0, icon_wifi_high);
        lv_obj_set_style_image_recolor(monoicon_2, color, 0);
        lv_subject_add_observer_obj(inst->level, hmi_wifi_icon_monoicon_2_hidden_binding_cb, monoicon_2, inst);

        lv_obj_t * monoicon_3 = monoicon_create(lv_obj_0, icon_wifi_low);
        lv_obj_set_style_image_recolor(monoicon_3, color, 0);
        lv_subject_add_observer_obj(inst->level, hmi_wifi_icon_monoicon_3_hidden_binding_cb, monoicon_3, inst);

        lv_obj_t * monoicon_4 = monoicon_create(lv_obj_0, icon_wifi_zero);
        lv_obj_set_style_image_recolor(monoicon_4, color, 0);
        lv_subject_add_observer_obj(inst->level, hmi_wifi_icon_monoicon_4_hidden_binding_cb, monoicon_4, inst);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, hmi_wifi_icon_delete_cb, LV_EVENT_DELETE, inst);
    else hmi_wifi_icon_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void hmi_wifi_icon_set_level(lv_obj_t * obj, int32_t level)
{
    hmi_wifi_icon_t * inst = hmi_wifi_icon_get_instance(obj);
    if(inst) lv_subject_set_int(inst->level, level);
}

int32_t hmi_wifi_icon_get_level(lv_obj_t * obj)
{
    hmi_wifi_icon_t * inst = hmi_wifi_icon_get_instance(obj);
    return inst ? (int32_t)lv_subject_get_int(inst->level) : (int32_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_wifi_icon_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static hmi_wifi_icon_t * hmi_wifi_icon_get_instance(lv_obj_t * obj)
{
    hmi_wifi_icon_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, hmi_wifi_icon_get_instance_event, &inst);
    }
    return inst;
}

static void hmi_wifi_icon_destroy_instance(hmi_wifi_icon_t * inst)
{
    lv_subject_delete(inst->level);
    lv_free(inst);
}

static void hmi_wifi_icon_delete_cb(lv_event_t * e)
{
    hmi_wifi_icon_destroy_instance(lv_event_get_user_data(e));
}

static void hmi_wifi_icon_monoicon_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    hmi_wifi_icon_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->level) != 3);
}

static void hmi_wifi_icon_monoicon_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    hmi_wifi_icon_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->level) != 2);
}

static void hmi_wifi_icon_monoicon_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    hmi_wifi_icon_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->level) != 1);
}

static void hmi_wifi_icon_monoicon_4_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    hmi_wifi_icon_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(inst->level) != 0);
}

