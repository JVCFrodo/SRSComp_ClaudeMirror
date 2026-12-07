#ifndef __UI_PONTE_H__
#define __UI_PONTE_H__

#include <stdint.h>
#include <lvgl.h>

extern lv_subject_t subj_vel;
extern lv_subject_t subj_FC;

static void ui_ponte_subjecs_init(void); //Chamar com lvgl_lock() antes de inicializar as telas.
static int ui_ponte_iniciar(void); //Inicia a ponte entre Zbus e LVGL. Rodar depois de criar as telas.
static void ui_cb(const struct zbus_channel *chan, const void *msg); //Declaração do callback que transforma os dados do Zbus em dados para o LVGL


#endif
