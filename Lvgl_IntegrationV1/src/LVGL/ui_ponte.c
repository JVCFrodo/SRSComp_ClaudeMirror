
/*
#include <zephyr/zbus/zbus.h>
#include <lvgl.h>
#include <lvgl_zephyr.h>



static lv_subject_t subj_vel;
static lv_subject_t subj_FC;

static void ui_cb(const struct zbus_channel *chan, const void *msg){



}

ZBUS_ASYNC_LISTENER_DEFINE_WITH_ENABLE(alias_ui, ui_cb, false);

static void ui_ponte_iniciar(){

zbus_async_listener_set_work_queue(&alis_ui, lvgl_get_workqueue());
zbus_obs_set_enable(&alis_ui, true);

}

*/