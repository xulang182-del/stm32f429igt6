/*
 * Copyright 2024 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
 * accordance with the applicable license terms. By expressly accepting such terms or by
 * downloading, installing, activating and/or otherwise using the software, you are agreeing that
 * you have read, and that you agree to comply with and are bound by, such license terms.  If you do
 * not agree to be bound by the applicable license terms, then you may not retain, install, activate
 * or otherwise use the software.
 */

/*********************
 *      INCLUDES
 *********************/
#include "custom.h"
#include "AHT10.h"
#include "lv_port_fs.h"
#include "lvgl.h"
#include "rtc.h"
#include <stdio.h>
#include "sections.h"
extern lv_ui *ui;

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**
 * Create a demo application
 */

lv_img_dsc_t img_desc = {.header =
                             {
                                 .w  = 1024,
                                 .h  = 600,
                                 .cf = LV_COLOR_FORMAT_RGB565,
                             },
                         .data_size = 1024 * 600 * 2,
                         .data      = (uint8_t *)IMG_CACHE_ADDR};

void load_bin_to_sdram(const char *path) {
    FIL fil;
    UINT bytes_read;
    FRESULT res = f_open(&fil, path, FA_READ);
    if (res != FR_OK) {
        printf("load %s fail, error code: %d\r\n", path, res);
        return;
    }

    f_lseek(&fil, 0);
    f_read(&fil, (void *)IMG_CACHE_ADDR, f_size(&fil), &bytes_read);
    printf("load %s success, read bytes: %d\r\n", path, bytes_read);
    f_close(&fil);
}

extern int screen_digital_clock_1_hour_value;
extern int screen_digital_clock_1_min_value;
extern int screen_digital_clock_1_sec_value;
extern char screen_digital_clock_1_meridiem[];

void init_file_explorer(lv_ui *ui) {
    ui->screen_file_file_explorer = lv_file_explorer_create(ui->screen_file);
    lv_file_explorer_set_quick_access_path(ui->screen_file_file_explorer, LV_EXPLORER_FS_DIR,
                                           "S:/");
    lv_file_explorer_set_quick_access_path(ui->screen_file_file_explorer, LV_EXPLORER_HOME_DIR,
                                           "S:/lvgl_app/");
    lv_obj_set_size(ui->screen_file_file_explorer, 1024, 550);
    lv_obj_set_pos(ui->screen_file_file_explorer, 0, 50);
}

void custom_screen_init(lv_ui *ui) {
    ui->g_kb_top_layer = lv_keyboard_create(ui->screen);
    lv_obj_add_flag(ui->g_kb_top_layer, LV_OBJ_FLAG_HIDDEN);
    lv_image_set_src(ui->screen_img_3, &img_desc);
}

void custom_screen_serial_init(lv_ui *ui) {
    ui->g_kb_top_layer = lv_keyboard_create(ui->screen_serial);
    lv_obj_add_flag(ui->g_kb_top_layer, LV_OBJ_FLAG_HIDDEN);
}

void custom_screen_file_init(lv_ui *ui) { init_file_explorer(ui); }

void custom_timer(lv_timer_t *timer) {
    lv_obj_t *current_screen = lv_scr_act();
    if (current_screen == ui->screen) {
        char str[20];
        float humidity = 0, temperature = 0;
        aht10_read_data(&humidity, &temperature);
        sprintf(str, "%.02f", temperature);
        lv_label_set_text(ui->screen_label_temp, str);
        sprintf(str, "%.02f", humidity);
        lv_label_set_text(ui->screen_label_hum, str);
    }
}

void custom_init(lv_ui *ui) {
    bool custom_timer_enabled = false;
    RTC_TimeTypeDef s_time;
    HAL_RTC_GetTime(&hrtc, &s_time, RTC_FORMAT_BIN);
    screen_digital_clock_1_sec_value  = s_time.Seconds;
    screen_digital_clock_1_min_value  = s_time.Minutes;
    screen_digital_clock_1_hour_value = s_time.Hours;
    lv_timer_create(custom_timer, 1000, NULL);
    custom_timer_enabled = true;
}
