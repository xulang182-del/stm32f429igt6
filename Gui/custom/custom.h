/*
* Copyright 2024 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef __CUSTOM_H_
#define __CUSTOM_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "gui_guider.h"
#define LV_IMG_PATH "S:/lvgl_app/images/"

extern uint8_t _img_cache_start[];
#define IMG_CACHE_ADDR ((uint32_t)_img_cache_start)
extern lv_img_dsc_t img_desc;

void custom_init(lv_ui *ui);
void load_bin_to_sdram(const char *path);
void init_file_explorer(lv_ui *ui);
void custom_screen_init(lv_ui *ui);
void custom_screen_serial_init(lv_ui *ui);
void custom_screen_file_init(lv_ui *ui);
void my_init_keyboard(lv_ui *ui);
#ifdef __cplusplus
}
#endif
#endif /* EVENT_CB_H_ */
