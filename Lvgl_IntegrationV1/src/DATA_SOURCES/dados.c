#include "dados.h"
#include <zephyr/zbus/zbus.h>
#include <ui_ponte.h>



ZBUS_CHAN_DEFINE(
    chan_ciclo, //Nomde do canal que estamos definindo no Zbus
    struct msg_ciclo, //tipo de dado que esse canal do Zbus vai usar. Precisa ser Struct ou Union 
    NULL, //Validador do Zbus, não estamos usando aqui
    NULL,  //user data do Zbus, não estamos usando aqui
    ZBUS_OBSERVERS(alias_ui), //Observadores do canal. Iniciamos com nenhum por equanto.
    ZBUS_MSG_INIT(.vel_kmh = 0, .fc_bpm = 0) //Valores iniciais da mensagem no Bus
);

