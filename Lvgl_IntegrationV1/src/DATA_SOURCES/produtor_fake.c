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
    struct msg_ciclo msg_leitura;
    
    msg.vel_kmh = 0;
    msg.fc_bpm = 0;

    while(1){
    
        msg.fc_bpm++;
        msg.vel_kmh++;

        int ret = zbus_chan_pub(&chan_ciclo, &msg, K_MSEC(100));

        if(ret != 0) LOG_ERR("Publicacao no canal chan_ciclo falhou com codigo: %d", ret);
        k_msleep(2000);

        ret = zbus_chan_read(&chan_ciclo,&msg_leitura,K_MSEC(100));

        if(!ret)LOG_INF("Leitura do canal Zbus: Velocidade = %d, FC = %d",msg_leitura.vel_kmh, msg_leitura.fc_bpm);
        else LOG_ERR("Falha na leitura do canal ZBUS");


    }

}

K_THREAD_DEFINE(produtor_fake_id, 1024, produtor_fake, 0, 0, 0, 7, 0, 0);

