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
	

	if(gpio_pin_configure_dt(&bl, GPIO_OUTPUT | GPIO_OUTPUT_ACTIVE)) //Success returns 0, so no inversion (!) needed.
	{
		LOG_ERR("Falied to configure Display Backligth GPIO pin");
		return 0;
	}
	

//############### UI Initialization ####################

	lvgl_lock();
	ui_ponte_subjects_init();

	hello_world_label = lv_label_create(lv_screen_active());
	lv_label_set_text(hello_world_label, "Hello world!");
	lv_obj_align(hello_world_label, LV_ALIGN_TOP_MID, 0, 0);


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
