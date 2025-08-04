#include "lv_port_indev.h"
#include "gt911.h"

/*********************
 *      DEFINES
 *********************/
#define TOUCHPAD_MIN_X 0
#define TOUCHPAD_MAX_X 1024
#define TOUCHPAD_MIN_Y 0
#define TOUCHPAD_MAX_Y 800

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void touchpad_init(void);
static void touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_indev_drv_t indev_drv;
static gt911_touch_t touch_data;
static bool last_touch_state = false;
static lv_coord_t last_x     = 0;
static lv_coord_t last_y     = 0;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
void lv_port_indev_init(void) {
    /* 初始化触摸控制器 */
    touchpad_init();

    /* 注册输入设备 */
    lv_indev_drv_init(&indev_drv);
    indev_drv.type    = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpad_read;
    lv_indev_drv_register(&indev_drv);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void touchpad_init(void) { gt911_init(); }

static void touchpad_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data) {
    (void)indev_drv;

    static uint32_t last_read = 0;
    uint32_t now              = lv_tick_get();

    /* 每20ms读取一次触摸数据 */
    if (now - last_read > 20) {
        if (gt911_scan(&touch_data)) {
            if (touch_data.valid && touch_data.points > 0) {
                last_touch_state = true;

                /* 取第一个触摸点 */
                last_x = touch_data.x[0];
                last_y = touch_data.y[0];

                /* 坐标转换 */
                data->point.x = last_x;
                data->point.y = last_y;
            } else {
                last_touch_state = false;
            }
        }
        last_read = now;
    }

    data->state   = last_touch_state ? LV_INDEV_STATE_PR : LV_INDEV_STATE_REL;
    data->point.x = last_x;
    data->point.y = last_y;
}