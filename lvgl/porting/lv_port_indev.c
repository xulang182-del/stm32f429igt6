#include "lv_port_indev.h"

/*********************
 *      DEFINES
 *********************/
#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 600

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void touchpad_init(void);
static void touchpad_read(lv_indev_t *indev, lv_indev_data_t *data);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_indev_t *indev_touchpad;
static gt911_touch_t touch_data;
static int32_t last_valid_x     = SCREEN_WIDTH / 2;
static int32_t last_valid_y     = SCREEN_HEIGHT / 2;
static uint32_t last_press_time = 0;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_indev_init(void) {
    /*------------------
     * Touchpad
     * -----------------*/
    touchpad_init();

    /*Register a touchpad input device*/
    indev_touchpad = lv_indev_create();
    lv_indev_set_type(indev_touchpad, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev_touchpad, touchpad_read);

    /* 其他输入设备初始化可以保留但注释掉 */
    /*------------------
     * Mouse
     * -----------------*/
    // mouse_init();
    // ...

    /*------------------
     * Keypad
     * -----------------*/
    // keypad_init();
    // ...

    /*------------------
     * Encoder
     * -----------------*/
    // encoder_init();
    // ...

    /*------------------
     * Button
     * -----------------*/
    // button_init();
    // ...
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/*------------------
 * Touchpad
 * -----------------*/

/* Initialize your touchpad */
static void touchpad_init(void) {
    // 初始化GT911触摸芯片
    gt911_init();
}

/* Will be called by the library to read the touchpad */
static void touchpad_read(lv_indev_t *indev_drv, lv_indev_data_t *data) {
    static uint32_t last_scan = 0;
    uint32_t now              = HAL_GetTick();

    // 节流扫描（最小30ms间隔）
    if (now - last_scan < 30) {
        data->point.x = last_valid_x;
        data->point.y = last_valid_y;
        data->state =
            (now - last_press_time < 100) ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
        return;
    }
    last_scan = now;

    // 扫描触摸数据
    if (gt911_scan(&touch_data) && touch_data.valid && touch_data.points > 0) {
        // 只取第一个有效触摸点
        for (uint8_t i = 0; i < touch_data.points; i++) {
            // 跳过无效点
            if (touch_data.x[i] == 0xFFFF || touch_data.y[i] == 0xFFFF) continue;

            // 边界检查
            if (touch_data.x[i] < 0 || touch_data.x[i] >= SCREEN_WIDTH) continue;
            if (touch_data.y[i] < 0 || touch_data.y[i] >= SCREEN_HEIGHT) continue;

            // 更新最后有效坐标
            last_valid_x    = touch_data.x[i];
            last_valid_y    = touch_data.y[i];
            last_press_time = now;

            data->point.x = last_valid_x;
            data->point.y = last_valid_y;
            data->state   = LV_INDEV_STATE_PRESSED;

// 调试输出
#if LV_USE_LOG
            LV_LOG_USER("Touch: X=%d, Y=%d", (int)last_valid_x, (int)last_valid_y);
#endif

            return;
        }
    }

    // 没有有效触摸点
    data->point.x = last_valid_x;
    data->point.y = last_valid_y;
    data->state   = LV_INDEV_STATE_RELEASED;
}

/*------------------
 * 其他输入设备函数 (保留但注释掉)
 * -----------------*/

#if 0
/* Initialize your mouse */
static void mouse_init(void)
{
    /*Your code comes here*/
}

/* Will be called by the library to read the mouse */
static void mouse_read(lv_indev_t * indev_drv, lv_indev_data_t * data)
{
    /*Your code comes here*/
}

/* Initialize your keypad */
static void keypad_init(void)
{
    /*Your code comes here*/
}

/* Will be called by the library to read the keypad */
static void keypad_read(lv_indev_t * indev_drv, lv_indev_data_t * data)
{
    /*Your code comes here*/
}

/* Initialize your encoder */
static void encoder_init(void)
{
    /*Your code comes here*/
}

/* Will be called by the library to read the encoder */
static void encoder_read(lv_indev_t * indev_drv, lv_indev_data_t * data)
{
    /*Your code comes here*/
}

/* Initialize your buttons */
static void button_init(void)
{
    /*Your code comes here*/
}

/* Will be called by the library to read the button */
static void button_read(lv_indev_t * indev_drv, lv_indev_data_t * data)
{
    /*Your code comes here*/
}
#endif