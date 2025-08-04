#include "lv_port_fs.h"
#include "ff.h" // FatFS 头文件
#include "lvgl.h"
#include "string.h" // 用于字符串处理

/*********************
 *      DEFINES
 *********************/
#define ROOT_PATH "0:/lvgl_app" // SD卡中资源文件的根目录
#define MAX_PATH_LEN 128

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void fs_init(void);
static char *convert_path(const char *path);

static void *fs_open(lv_fs_drv_t *drv, const char *path, lv_fs_mode_t mode);
static lv_fs_res_t fs_close(lv_fs_drv_t *drv, void *file_p);
static lv_fs_res_t fs_read(lv_fs_drv_t *drv, void *file_p, void *buf, uint32_t btr, uint32_t *br);
static lv_fs_res_t fs_write(lv_fs_drv_t *drv, void *file_p, const void *buf, uint32_t btw,
                            uint32_t *bw);
static lv_fs_res_t fs_seek(lv_fs_drv_t *drv, void *file_p, uint32_t pos, lv_fs_whence_t whence);
static lv_fs_res_t fs_size(lv_fs_drv_t *drv, void *file_p, uint32_t *size_p);
static lv_fs_res_t fs_tell(lv_fs_drv_t *drv, void *file_p, uint32_t *pos_p);

static void *fs_dir_open(lv_fs_drv_t *drv, const char *path);
static lv_fs_res_t fs_dir_read(lv_fs_drv_t *drv, void *rddir_p, char *fn);
static lv_fs_res_t fs_dir_close(lv_fs_drv_t *drv, void *rddir_p);

/**********************
 *  STATIC VARIABLES
 **********************/
static FATFS fs; // FatFS 文件系统对象

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_fs_init(void) {
    /* 初始化存储设备和文件系统 */
    fs_init();
    printf("lv_port_fs_init\r\n");

    /* 注册文件系统接口到LVGL */
    static lv_fs_drv_t fs_drv;
    lv_fs_drv_init(&fs_drv);

    /* 设置字段 */
    fs_drv.letter     = 'S'; // 盘符 S:
    fs_drv.cache_size = 256; // 启用缓存提高性能

    /* 文件操作回调 */
    fs_drv.open_cb  = fs_open;
    fs_drv.close_cb = fs_close;
    fs_drv.read_cb  = fs_read;
    fs_drv.write_cb = fs_write;
    fs_drv.seek_cb  = fs_seek;
    fs_drv.tell_cb  = fs_tell;

    /* 目录操作回调 */
    fs_drv.dir_close_cb = fs_dir_close;
    fs_drv.dir_open_cb  = fs_dir_open;
    fs_drv.dir_read_cb  = fs_dir_read;

    lv_fs_drv_register(&fs_drv);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* 初始化存储设备和文件系统 */
static void fs_init(void) {
    // 挂载SD卡 (驱动号: 0)
    FRESULT res = f_mount(&fs, "0:", 1);
    if (res != FR_OK) {
        printf("SD card mount failed! Error: %d\r\n", res);
    } else {
        printf("SD card mounted successfully\r\n");
    }
}

/* 路径转换函数 */
static char *convert_path(const char *path) {
    static char new_path[MAX_PATH_LEN];

    // 跳过盘符部分 (例如 "S:")
    const char *relative_path = strchr(path, ':');
    if (relative_path) {
        relative_path++; // 跳过冒号

        // 处理可能的斜杠
        if (*relative_path == '/') relative_path++;

        // 构建完整路径: 根目录 + 相对路径
        snprintf(new_path, MAX_PATH_LEN, "%s/%s", ROOT_PATH, relative_path);
    } else {
        snprintf(new_path, MAX_PATH_LEN, "%s/%s", ROOT_PATH, path);
    }

    return new_path;
}

/* 打开文件 */
static void *fs_open(lv_fs_drv_t *drv, const char *path, lv_fs_mode_t mode) {
    LV_UNUSED(drv);

    FIL *file = lv_mem_alloc(sizeof(FIL));
    if (file == NULL) return NULL;

    char *actual_path = convert_path(path);
    BYTE fatfs_mode   = 0;

    if (mode & LV_FS_MODE_RD) fatfs_mode |= FA_READ;
    if (mode & LV_FS_MODE_WR) fatfs_mode |= FA_WRITE;

    // 只写模式需要创建文件
    if ((mode & LV_FS_MODE_WR) && !(mode & LV_FS_MODE_RD)) {
        fatfs_mode |= FA_CREATE_ALWAYS | FA_WRITE;
    }

    FRESULT res = f_open(file, actual_path, fatfs_mode);

    if (res != FR_OK) {
        lv_mem_free(file);
        printf("f_open(%s) failed: %d", actual_path, res);
        return NULL;
    } else {
        printf("f_open(%s) success\r\n", actual_path);
    }

    return file;
}

/* 关闭文件 */
static lv_fs_res_t fs_close(lv_fs_drv_t *drv, void *file_p) {
    LV_UNUSED(drv);
    FIL *file = (FIL *)file_p;

    FRESULT res = f_close(file);
    lv_mem_free(file);

    return (res == FR_OK) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/* 读取文件 */
static lv_fs_res_t fs_read(lv_fs_drv_t *drv, void *file_p, void *buf, uint32_t btr, uint32_t *br) {
    LV_UNUSED(drv);
    FIL *file = (FIL *)file_p;

    UINT bytes_read;
    FRESULT res = f_read(file, buf, btr, &bytes_read);

    if (br) *br = bytes_read;

    return (res == FR_OK) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/* 写入文件 */
static lv_fs_res_t fs_write(lv_fs_drv_t *drv, void *file_p, const void *buf, uint32_t btw,
                            uint32_t *bw) {
    LV_UNUSED(drv);
    FIL *file = (FIL *)file_p;

    UINT bytes_written;
    FRESULT res = f_write(file, buf, btw, &bytes_written);

    if (bw) *bw = bytes_written;

    return (res == FR_OK) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/* 文件定位 */
static lv_fs_res_t fs_seek(lv_fs_drv_t *drv, void *file_p, uint32_t pos, lv_fs_whence_t whence) {
    LV_UNUSED(drv);
    FIL *file = (FIL *)file_p;

    FRESULT res;
    switch (whence) {
    case LV_FS_SEEK_SET:
        res = f_lseek(file, pos);
        break;
    case LV_FS_SEEK_CUR: {
        FSIZE_t cur = f_tell(file);
        res         = f_lseek(file, cur + pos);
        break;
    }
    case LV_FS_SEEK_END: {
        FSIZE_t size;
        res  = f_lseek(file, f_size(file));
        size = f_tell(file);
        res  = f_lseek(file, size - pos);
        break;
    }
    default:
        return LV_FS_RES_NOT_IMP;
    }

    return (res == FR_OK) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/* 获取文件指针位置 */
static lv_fs_res_t fs_tell(lv_fs_drv_t *drv, void *file_p, uint32_t *pos_p) {
    LV_UNUSED(drv);
    FIL *file = (FIL *)file_p;

    *pos_p = (uint32_t)f_tell(file);
    return LV_FS_RES_OK;
}

/* 打开目录 */
static void *fs_dir_open(lv_fs_drv_t *drv, const char *path) {
    LV_UNUSED(drv);

    DIR *dir = lv_mem_alloc(sizeof(DIR));
    if (dir == NULL) return NULL;

    char *actual_path = convert_path(path);
    FRESULT res       = f_opendir(dir, actual_path);

    if (res != FR_OK) {
        lv_mem_free(dir);
        printf("f_opendir(%s) failed: %d", actual_path, res);
        return NULL;
    }

    return dir;
}

/* 读取目录 */
static lv_fs_res_t fs_dir_read(lv_fs_drv_t *drv, void *rddir_p, char *fn) {
    LV_UNUSED(drv);
    DIR *dir = (DIR *)rddir_p;

    FILINFO fno;
    FRESULT res = f_readdir(dir, &fno);

    if (res != FR_OK || fno.fname[0] == 0) {
        return LV_FS_RES_UNKNOWN;
    }

    // 过滤系统文件
    if (fno.fname[0] == '.') {
        return fs_dir_read(drv, rddir_p, fn);
    }

    strncpy(fn, fno.fname, LV_FS_MAX_PATH_LEN);
    return LV_FS_RES_OK;
}

/* 关闭目录 */
static lv_fs_res_t fs_dir_close(lv_fs_drv_t *drv, void *rddir_p) {
    LV_UNUSED(drv);
    DIR *dir = (DIR *)rddir_p;

    FRESULT res = f_closedir(dir);
    lv_mem_free(dir);

    return (res == FR_OK) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}
