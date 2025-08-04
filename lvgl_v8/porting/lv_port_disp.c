#include "lv_port_disp.h"
#include "lcd.h"
#include <stdbool.h>


lv_disp_drv_t *g_disp_drv;
/*********************
 *      DEFINES
 *********************/
#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 600

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void disp_init(void);
static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);

/**********************
 *  STATIC VARIABLES
 **********************/
static volatile bool disp_flush_enabled = true;

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
void lv_port_disp_init(void) {
    disp_init();

    static lv_disp_draw_buf_t draw_buf_dsc;
    static lv_color_t buf_1[SCREEN_WIDTH * SCREEN_HEIGHT]
        __attribute__((section(".lcd_framebuf1")));
    static lv_color_t buf_2[SCREEN_WIDTH * SCREEN_HEIGHT]
        __attribute__((section(".lcd_framebuf2")));

    lv_disp_draw_buf_init(&draw_buf_dsc, buf_1, buf_2, SCREEN_WIDTH * SCREEN_HEIGHT);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);

    disp_drv.hor_res      = SCREEN_WIDTH;
    disp_drv.ver_res      = SCREEN_HEIGHT;
    disp_drv.flush_cb     = disp_flush;
    disp_drv.draw_buf     = &draw_buf_dsc;
    disp_drv.full_refresh = 0;
    disp_drv.wait_cb      = NULL;

    lv_disp_drv_register(&disp_drv);
    g_disp_drv = &disp_drv;
}

void disp_enable_update(void) { disp_flush_enabled = true; }

void disp_disable_update(void) { disp_flush_enabled = false; }

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void disp_init(void) {
    // 硬件初始化已在其他地方完成
}

static void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p) {
    if (!disp_flush_enabled) {
        lv_disp_flush_ready(disp_drv);
        return;
    }

    uint16_t width  = area->x2 - area->x1 + 1;
    uint16_t height = area->y2 - area->y1 + 1;

    dma2d_draw_bitmap(area->x1, area->y1, width, height, (uint16_t *)color_p);
    lv_disp_flush_ready(g_disp_drv);
}

void HAL_DMA2D_TC_Callback(DMA2D_HandleTypeDef *hdma2d) {
    printf("DMA2D_TC\r\n");
    while ((DMA2D->ISR & DMA2D_FLAG_TC) == 0)
        ;
    DMA2D->IFCR |= DMA2D_FLAG_TC;
    lv_disp_flush_ready(g_disp_drv);
}
