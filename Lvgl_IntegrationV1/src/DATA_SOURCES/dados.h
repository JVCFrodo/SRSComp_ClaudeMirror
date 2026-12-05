#ifndef __DADOS_H__
#define __DADOS_H__

#include <stdint.h>
#include <zephyr/zbus/zbus.h>

struct msg_ciclo {
    int32_t vel_kmh;
    int32_t fc_bpm;

};

ZBUS_CHAN_DECLARE(chan_ciclo);


#endif
