#ifndef __UI_PONTE_H__
#define __UI_PONTE_H__

#include <stdint.h>
#include <lvgl.h>

extern lv_subject_t subj_vel;
extern lv_subject_t subj_FC;

void ui_ponte_subjects_init(void); //Chamar com lvgl_lock() antes de inicializar as telas.
int ui_ponte_iniciar(void); //Inicia a ponte entre Zbus e LVGL. Rodar depois de criar as telas.



#endif
