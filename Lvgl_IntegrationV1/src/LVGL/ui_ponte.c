#include <zephyr/zbus/zbus.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <lvgl.h>
#include <lvgl_zephyr.h>
#include "dados.h"
#include "ui_ponte.h"



LOG_MODULE_REGISTER(ui_ponte_logs, LOG_LEVEL_INF);

lv_subject_t subj_vel;
lv_subject_t subj_FC;

static void ui_cb(const struct zbus_channel *chan, const void *msg); //Declaração do callback que transforma os dados do Zbus em dados para o LVGL

void ui_ponte_subjects_init(void){

    lv_subject_init_int(&subj_vel, 0);
    lv_subject_init_int(&subj_FC, 0);
}

static void ui_cb(const struct zbus_channel *chan, const void *msg){

    if(chan != &chan_ciclo){
        LOG_ERR("UI callback called with invalid Zbus Channel name. This CB only works for chan 'chan_ciclo'");
        return;
    }

    const struct msg_ciclo *m = msg;

    lv_subject_set_int(&subj_vel, m->vel_kmh);
    lv_subject_set_int(&subj_FC, m->fc_bpm);
}

ZBUS_ASYNC_LISTENER_DEFINE_WITH_ENABLE(alis_ui, ui_cb, false);


int ui_ponte_iniciar(void){


    const struct msg_ciclo *m;

    int ret = zbus_async_listener_set_work_queue(&alis_ui, lvgl_get_workqueue());
    if(ret<0){
        LOG_ERR("Falha na atribuição do Zbus Listener ao workqueue. Codigo de erro: %d", ret);
        return ret;
    }

    zbus_chan_read(&chan_ciclo, &m, K_MSEC(100));
    lvgl_lock();

    lv_subject_set_int(&subj_vel, m->vel_kmh);
    lv_subject_set_int(&subj_FC, m->fc_bpm);
    lvgl_unlock();

    ret = zbus_obs_set_enable(&alis_ui, true);
        if(ret<0){
        LOG_ERR("Falha no enable do Zbus Listener. Codigo de erro: %d", ret);
        return ret;
    }

    return 0;

}

