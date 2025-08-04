/*
* Copyright 2025 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif


static void screen_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_file, guider_ui.screen_file_del, &guider_ui.screen_del, setup_scr_screen_file, LV_SCR_LOAD_ANIM_NONE, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_btn_1, screen_btn_1_event_handler, LV_EVENT_ALL, ui);
}

static void screen_file_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen, guider_ui.screen_del, &guider_ui.screen_file_del, setup_scr_screen, LV_SCR_LOAD_ANIM_NONE, 200, 200, false, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_file (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_file_btn_1, screen_file_btn_1_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}

static void file_explorer_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * explorer = lv_event_get_target(e);
    
    if (code == LV_EVENT_VALUE_CHANGED) {
        const char * selected_path = lv_file_explorer_get_selected_file_path(explorer);
        const char * selected_name = lv_file_explorer_get_selected_file_name(explorer);
        
        if (lv_file_explorer_is_dir(explorer, selected_path)) {
            // 如果是目录，打开它
            lv_file_explorer_open_dir(explorer, selected_path);
        } else {
            // 如果是文件，执行操作
            printf("Selected file: %s\n", selected_path);
            // 这里可以添加文件处理代码
        }
    }
    
    if (code == LV_EVENT_READY) {
        printf("File explorer ready\n");
    }
    
    if (code == LV_EVENT_CANCEL) {
        printf("File explorer canceled\n");
        lv_file_explorer_close(explorer);
    }
}


