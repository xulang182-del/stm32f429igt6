/**
 * @file lv_file_explorer_private.h
 *
 */

#ifndef LV_FILE_EXPLORER_PRIVATE_H
#define LV_FILE_EXPLORER_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * INCLUDES
 */

#include "../../core/lv_obj_private.h"
#include "lv_file_explorer.h"

#if LV_USE_FILE_EXPLORER != 0

/*
 * DEFINES
 */

/**
 * TYPEDEFS
 **/

/*Data of canvas*/
struct lv_file_explorer_t {
    lv_obj_t obj;
    lv_obj_t * cont;
    lv_obj_t * head_area;
    lv_obj_t * browser_area;
    lv_obj_t * file_table;
    lv_obj_t * path_label;
#if LV_FILE_EXPLORER_QUICK_ACCESS
    lv_obj_t * quick_access_area;
    lv_obj_t * list_device;
    lv_obj_t * list_places;
    char * home_dir;
    char * music_dir;
    char * pictures_dir;
    char * video_dir;
    char * docs_dir;
    char * fs_dir;
#endif
    const char * sel_fn;
    char   current_path[LV_FILE_EXPLORER_PATH_MAX_LEN];
    lv_file_explorer_sort_t sort;
    
    // 新增成员
    char menu_file_path[LV_FILE_EXPLORER_PATH_MAX_LEN];
    lv_obj_t *context_menu;
    lv_obj_t *file_grid;
    char sel_path[LV_FILE_EXPLORER_PATH_MAX_LEN]; // 当前选中项的完整路径
    lv_obj_t * ctrl_area;      // 控制按钮区域
    lv_obj_t * btn_del;        // 删除按钮
    lv_obj_t * btn_copy;       // 复制按钮
    lv_obj_t * btn_cut;        // 剪切按钮
    lv_obj_t * btn_paste;      // 粘贴按钮
    lv_obj_t * btn_new;        // 新建按钮
    lv_obj_t * btn_rename;     // 重命名按钮
    lv_obj_t * btn_send;       // 发送按钮
    lv_obj_t * btn_open;       // 打开按钮
    lv_obj_t * btn_path;       // 路径复制按钮
};

typedef enum {
    FE_MENU_CUT,
    FE_MENU_COPY,
    FE_MENU_DELETE,
    FE_MENU_RENAME,
    FE_MENU_SEND,
    FE_MENU_COPY_PATH
} fe_menu_action_t;

/**
 * GLOBAL PROTOTYPES
 **/
static void browser_file_event_handler(lv_event_t *e);
static void menu_event_handler(lv_event_t *e);
/**
 * MACROS
 **/

#endif /* LV_USE_FILE_EXPLORER != 0 */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_FILE_EXPLORER_PRIVATE_H*/