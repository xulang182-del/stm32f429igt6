#include "custom.h"
#include "events_init.h"
#include "gui_guider.h"
#include "lvgl.h"
#include "widgets_init.h"
#include <stdio.h>
#include "ff.h"

// 添加必要的文件系统初始化
extern void lv_port_fs_init(void);

// 添加在 lv_port_fs.c 中
bool lv_file_explorer_is_dir(const char *path) {
    FILINFO fno;
    FRESULT res = f_stat(path, &fno);
    
    if (res != FR_OK) {
        printf("f_stat failed for %s: %d\n", path, res);
        return false;
    }
    
    return (fno.fattrib & AM_DIR) ? true : false;
}

void setup_scr_screen_file(lv_ui *ui) {
    // 初始化文件系统
    lv_port_fs_init();
    
    // Write codes screen_file
    ui->screen_file = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_file, 1024, 600);
    lv_obj_set_scrollbar_mode(ui->screen_file, LV_SCROLLBAR_MODE_OFF);

    // Write style for screen_file, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_file, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_file_btn_1
    ui->screen_file_btn_1 = lv_button_create(ui->screen_file);
    lv_obj_set_pos(ui->screen_file_btn_1, 910, 5);
    lv_obj_set_size(ui->screen_file_btn_1, 100, 50);
    ui->screen_file_btn_1_label = lv_label_create(ui->screen_file_btn_1);
    lv_label_set_text(ui->screen_file_btn_1_label, "Back");
    lv_label_set_long_mode(ui->screen_file_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_file_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_file_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_file_btn_1_label, LV_PCT(100));

    // Write style for screen_file_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_file_btn_1, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_file_btn_1, lv_color_hex(0x2195f6),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_file_btn_1, LV_GRAD_DIR_NONE,
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_file_btn_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_file_btn_1, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_file_btn_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_file_btn_1, lv_color_hex(0xffffff),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_file_btn_1, &lv_font_montserratMedium_16,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_file_btn_1, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_file_btn_1, LV_TEXT_ALIGN_CENTER,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

    // The custom code of screen_file.
    lv_obj_t *file_explorer = lv_file_explorer_create(ui->screen_file);
    
    // 设置位置和大小
    lv_obj_set_pos(file_explorer, 10, 60); // 在返回按钮下方
    lv_obj_set_size(file_explorer, 1004, 530); // 预留空间给按钮
    lv_file_explorer_set_quick_access_path(file_explorer, LV_EXPLORER_HOME_DIR, "S:/");
    lv_file_explorer_set_sort(file_explorer, LV_EXPLORER_SORT_NONE);
    lv_file_explorer_open_dir(file_explorer, "S:/");
    // Update current screen layout.
    lv_obj_update_layout(ui->screen_file);

    // Init events for screen.
    events_init_screen_file(ui);
}