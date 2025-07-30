/**
 * @file lv_port_disp_templ.c
 *
 */

/*Copy this file as "lv_port_disp.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include "lv_port_disp.h"
#include "dma2d.h"
#include "ltdc.h"
#include <stdbool.h>

/*********************
 *      DEFINES
 *********************/
#define DOUBLE_BUFFER_ENABLED 1 /* 启用双缓冲 */

#define MY_DISP_HOR_RES 1024
#define MY_DISP_VER_RES 600
#ifndef MY_DISP_HOR_RES
#warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen width, default value 320 is used for now.
#define MY_DISP_HOR_RES 1024
#endif

#ifndef MY_DISP_VER_RES
#warning Please define or replace the macro MY_DISP_VER_RES with the actual screen height, default value 240 is used for now.
#define MY_DISP_VER_RES 600
#endif

#define BYTE_PER_PIXEL                                                                             \
    (LV_COLOR_FORMAT_GET_SIZE(LV_COLOR_FORMAT_RGB565)) /*will be 2 for RGB565                      \
                                                        */

/**********************
 *      TYPEDEFS
 **********************/
static lv_display_t *g_disp_drv = NULL;
static bool dma2d_in_progress   = false;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void disp_init(void);
static void disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);

/**********************
 *  STATIC VARIABLES
 **********************/
/* 定义两个帧缓冲区，分别位于SDRAM的不同区域，确保按4字节对齐 */
LV_ATTRIBUTE_MEM_ALIGN
static uint16_t frame_buffer_1[MY_DISP_VER_RES][MY_DISP_HOR_RES]
    __attribute__((aligned(4))) __attribute__((section(".lcd_framebuf1")));

LV_ATTRIBUTE_MEM_ALIGN
static uint16_t frame_buffer_2[MY_DISP_VER_RES][MY_DISP_HOR_RES]
    __attribute__((aligned(4))) __attribute__((section(".lcd_framebuf2")));

/* 当前活动的帧缓冲区指针 */
static uint16_t (*active_frame_buffer)[MY_DISP_HOR_RES]   = frame_buffer_1;
static uint16_t (*inactive_frame_buffer)[MY_DISP_HOR_RES] = frame_buffer_2;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_disp_init(void) {
    disp_init();

    lv_display_t *disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_flush_cb(disp, disp_flush);
    g_disp_drv = disp;

    /* 使用双缓冲和直接渲染模式 */
    lv_display_set_buffers(disp, (uint8_t *)frame_buffer_1, (uint8_t *)frame_buffer_2,
                           MY_DISP_HOR_RES * MY_DISP_VER_RES * BYTE_PER_PIXEL,
                           LV_DISPLAY_RENDER_MODE_DIRECT);

    /* 初始化LTDC使用第一个帧缓冲区（修正函数名） */
    HAL_LTDC_SetAddress(&hltdc, (uint32_t)frame_buffer_1, 0);
    __HAL_LTDC_LAYER_ENABLE(&hltdc, 0);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/*Initialize your display and the required peripherals.*/
static void disp_init(void) {
    /* 初始化LTDC和DMA2D */
    MX_LTDC_Init();
    MX_DMA2D_Init();

    /* 启用LTDC和DMA2D时钟 */
    __HAL_RCC_LTDC_CLK_ENABLE();
    __HAL_RCC_DMA2D_CLK_ENABLE();
}

volatile bool disp_flush_enabled = true;

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void) { disp_flush_enabled = true; }

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void) { disp_flush_enabled = false; }

/*Flush the content of the internal buffer the specific area on the display.
 *`px_map` contains the rendered image as raw pixel map and it should be copied to `area` on the
 *display. You can use DMA or any hardware acceleration to do this operation in the background but
 *'lv_display_flush_ready()' has to be called when it's finished.*/
static void disp_flush(lv_display_t *disp_drv, const lv_area_t *area, uint8_t *px_map) {
    if (!disp_flush_enabled || dma2d_in_progress) {
        lv_display_flush_ready(disp_drv);
        return;
    }

    uint32_t width  = area->x2 - area->x1 + 1;
    uint32_t height = area->y2 - area->y1 + 1;

    dma2d_in_progress = true;

    uint32_t src_address = (uint32_t)px_map;
    uint32_t dst_address = (uint32_t)&inactive_frame_buffer[area->y1][area->x1];

    // 确保目标地址按4字节对齐
    if (dst_address % 4 != 0) {
        dst_address = (dst_address + 3) & ~0x03;
        // 调整宽度以适应地址调整
        width -= (dst_address - (uint32_t)&inactive_frame_buffer[area->y1][area->x1]);
    }
    HAL_DMA2D_Start_IT(&hdma2d, src_address, dst_address, width, height);
}

void HAL_DMA2D_TC_Callback(DMA2D_HandleTypeDef *hdma2d) {
    dma2d_in_progress = false;
    lv_display_flush_ready(g_disp_drv);
}

void HAL_DMA2D_ErrorCallback(DMA2D_HandleTypeDef *hdma2d) {
    dma2d_in_progress = false;

    uint32_t isr        = DMA2D->ISR;
    uint32_t error_code = hdma2d->ErrorCode;
    printf("DMA2D ERROR! ISR=0x%08X, ErrorCode=0x%08X\r\n", isr, error_code);

    // 仅在实际检测到错误标志时打印具体错误
    if (isr & DMA2D_FLAG_TE) printf("Transfer Error\r\n");
    if (isr & DMA2D_FLAG_CE) printf("Configuration Error\r\n");
    if (isr & DMA2D_FLAG_CAE) printf("CLUT Access Error\r\n");

    lv_display_flush_ready(g_disp_drv);
}

#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif