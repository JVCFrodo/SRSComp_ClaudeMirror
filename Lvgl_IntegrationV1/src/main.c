/*
 * Copyright (c) 2018 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <lvgl.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <lvgl_input_device.h>
#include <lvgl_zephyr.h>
#include "ui_ponte.h"
#include <zephyr/init.h>
#include <nrfx_clock.h>

#define LOG_LEVEL CONFIG_LOG_DEFAULT_LEVEL
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(app);

static uint32_t count;

volatile uint32_t vel_fake = 0;
volatile uint32_t FC_fake = 120;


#ifdef CONFIG_RESET_COUNTER_SW0
static struct gpio_dt_spec button_gpio = GPIO_DT_SPEC_GET_OR(
		DT_ALIAS(sw0), gpios, {0});
static struct gpio_callback button_callback;

static void button_isr_callback(const struct device *port,
				struct gpio_callback *cb,
				uint32_t pins)
{
	ARG_UNUSED(port);
	ARG_UNUSED(cb);
	ARG_UNUSED(pins);

	count = 0;
}
#endif /* CONFIG_RESET_COUNTER_SW0 */


static void lv_btn_click_callback(lv_event_t *e)
{
	ARG_UNUSED(e);

	count = 0;
}


static void ui_work_handler(){

	lv_subject_set_int(&subj_vel, vel_fake);
	lv_subject_set_int(&subj_FC, FC_fake);

}


static const struct gpio_dt_spec bl = GPIO_DT_SPEC_GET(DT_NODELABEL(bl), gpios);

//####################### Sets CPU Core Speed to 128 MHz and therefore SPI to 32MHz #################

static int config_clk(void){
	
	int ret = 1;
	ret = nrfx_clock_divider_set(NRF_CLOCK_DOMAIN_HFCLK, NRF_CLOCK_HFCLK_DIV_1);
	return ret;
}

SYS_INIT(config_clk, PRE_KERNEL_1, 0);
//####################### END #################


int main(void)
{
	char count_str[11] = {0};
	const struct device *display_dev;
	lv_obj_t *hello_world_label;
	lv_obj_t *count_label;
	int ret;

//################ Display Config Init #################

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		LOG_ERR("Device not ready, aborting test");
		return 0;
	}
	LOG_INF("Device Init OK");

//################ Backligth GPIO Config Init #################
	if(!gpio_is_ready_dt(&bl)){

		LOG_ERR("Failed to Start GPIO, aborting test");

		return 0;
	}
	else LOG_INF("GPIO Init OK");
	gpio_pin_configure_dt(&bl, GPIO_OUTPUT | GPIO_OUTPUT_INIT_LOW);
	gpio_pin_set_dt(&bl, 1);

//############### UI Initialization ####################

	lvgl_lock();
	ui_ponte_subjects_init();
	
	lv_obj_t* label_vel; 
	label_vel = lv_label_create(lv_screen_active());
	lv_label_bind_text(label_vel, &subj_vel, "Vel %d km/h");
	lv_obj_align(label_vel, LV_ALIGN_BOTTOM_MID, 0, 0);
	lv_obj_set_style_text_font(label_vel, &lv_font_montserrat_28, LV_STATE_DEFAULT);

	lv_obj_t* label_FC; 
	label_FC = lv_label_create(lv_screen_active());
	lv_label_bind_text(label_FC, &subj_FC, "FC %d bpm");
	lv_obj_align(label_FC, LV_ALIGN_BOTTOM_MID, 0, -30);
	lv_obj_set_style_text_font(label_FC, &lv_font_montserrat_28, LV_STATE_DEFAULT);


	lvgl_unlock();
	


#ifdef CONFIG_RESET_COUNTER_SW0
	if (gpio_is_ready_dt(&button_gpio)) {
		int err;

		err = gpio_pin_configure_dt(&button_gpio, GPIO_INPUT);
		if (err) {
			LOG_ERR("failed to configure button gpio: %d", err);
			return 0;
		}

		gpio_init_callback(&button_callback, button_isr_callback,
				   BIT(button_gpio.pin));

		err = gpio_add_callback(button_gpio.port, &button_callback);
		if (err) {
			LOG_ERR("failed to add button callback: %d", err);
			return 0;
		}

		err = gpio_pin_interrupt_configure_dt(&button_gpio,
						      GPIO_INT_EDGE_TO_ACTIVE);
		if (err) {
			LOG_ERR("failed to enable button callback: %d", err);
			return 0;
		}
	}
#endif /* CONFIG_RESET_COUNTER_SW0 */

	if (IS_ENABLED(CONFIG_LV_Z_POINTER_INPUT) || IS_ENABLED(CONFIG_LV_Z_BUTTON_INPUT)) {
		lv_obj_t *hello_world_button;

		hello_world_button = lv_button_create(lv_screen_active());
		lv_obj_align(hello_world_button, LV_ALIGN_OUT_TOP_MID, 0, -15);
		lv_obj_add_event_cb(hello_world_button, lv_btn_click_callback, LV_EVENT_CLICKED,
				    NULL);
		hello_world_label = lv_label_create(hello_world_button);
	} else {
		hello_world_label = lv_label_create(lv_screen_active());
	}

	lv_label_set_text(hello_world_label, "Hello world!");
	lv_obj_align(hello_world_label, LV_ALIGN_TOP_MID, 0, 0);

	lv_timer_handler();
	ret = display_blanking_off(display_dev);
	if (ret < 0 && ret != -ENOSYS) {
		LOG_ERR("Failed to turn blanking off (error %d)", ret);
		return 0;
	}

	ret = ui_ponte_iniciar();
	if (ret < 0 && ret != -ENOSYS) {
	LOG_ERR("Failed to initialize ui bridge. Error code: %d", ret);
	return 0;
	}
	//k_timer_start(&fake_timer, K_SECONDS(1), K_SECONDS(1));
	return 0;



}
