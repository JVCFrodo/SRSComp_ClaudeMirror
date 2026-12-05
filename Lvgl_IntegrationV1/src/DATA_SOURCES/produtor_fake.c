#include <zephyr/kernel.h>
#include <zephyr/zbus/zbus.h>
#include <zephyr/logging/log.h>
#include "dados.h"

LOG_MODULE_REGISTER(produtor_fake, LOG_LEVEL_INF);

static void produtor_fake(void *p1, void *p2, void *p3){

    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    struct msg_ciclo msg;
    msg.vel_kmh = 0;
    msg.fc_bpm = 0;

    while(1){
    
        msg.fc_bpm++;
        msg.vel_kmh++;

        int ret = zbus_chan_pub(&chan_ciclo, &msg, K_MSEC(100));

        if(!ret) LOG_ERR("Publicacao no canal chan_ciclo falhou com codigo: %d", ret);

        k_msleep(1000);
    }

}

K_THREAD_DEFINE(produtor_fake_id, 1024, produtor_fake, 0, 0, 0, 7, 0, 0);

