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


static void screen_btn_file_browser_event_handler (lv_event_t *e)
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

static void screen_btn_serial_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_serial, guider_ui.screen_serial_del, &guider_ui.screen_del, setup_scr_screen_serial, LV_SCR_LOAD_ANIM_NONE, 200, 200, true, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_btn_file_browser, screen_btn_file_browser_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_btn_serial, screen_btn_serial_event_handler, LV_EVENT_ALL, ui);
}

static void screen_file_btn_back_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen, guider_ui.screen_del, &guider_ui.screen_file_del, setup_scr_screen, LV_SCR_LOAD_ANIM_NONE, 200, 200, true, true);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_file (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_file_btn_back, screen_file_btn_back_event_handler, LV_EVENT_ALL, ui);
}

static void screen_serial_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        break;
    }
    default:
        break;
    }
}

static void screen_serial_btn_send_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        break;
    }
    default:
        break;
    }
}

static void screen_serial_btn_back_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen, guider_ui.screen_del, &guider_ui.screen_serial_del, setup_scr_screen, LV_SCR_LOAD_ANIM_NONE, 200, 200, true, true);
        break;
    }
    default:
        break;
    }
}

static void screen_serial_btn_paste_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_textarea_set_text(guider_ui.screen_serial_ta_receive, "");
        break;
    }
    default:
        break;
    }
}

static void screen_serial_btn_clear_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_textarea_set_text(guider_ui.screen_serial_ta_receive, "");
        break;
    }
    default:
        break;
    }
}

void events_init_screen_serial (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_serial, screen_serial_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_serial_btn_send, screen_serial_btn_send_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_serial_btn_back, screen_serial_btn_back_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_serial_btn_paste, screen_serial_btn_paste_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_serial_btn_clear, screen_serial_btn_clear_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
