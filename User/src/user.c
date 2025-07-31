#include "user.h"

#include "usart.h"
#include <stdio.h>
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif
PUTCHAR_PROTOTYPE {
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
char buf[32];
// lv_ui guider_ui;
// lv_ui *ui    = &guider_ui;
int time_val = 0;

void fill_color(uint16_t color) {
    for (int i = 0; i < 1024; i++) {
        for (size_t j = 0; j < 600; j++) {
            /* code */
            ltdc_lcd_framebuf[i][j] = color;
        }
    }
}

int main() {
    HAL_Init();
    SystemClock_Config();
    MX_USART1_UART_Init();
    MX_TIM6_Init();
    printf("printf test\r\n");
    MX_GPIO_Init();
    MX_FMC_Init();
    HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);
    MX_DMA2D_Init();
    MX_LTDC_Init();
    HAL_TIM_Base_Start_IT(&htim6);

    // 初始化GT911（遵循规格书8.6节自校准流程）
    if (GT911_Init() != 0) {
        printf("GT911 initialization failed\r\n");
        while (1);  // 初始化失败时阻塞
    }

    uint16_t x_coord = 0, y_coord = 0;
    uint8_t touch_detected = 0;
    printf("GT911 touch test started (7\"-8\" MID, 1024x600)\r\n");  // 符合规格书1.Overview的适用尺寸

    while (1) {
        // 读取触摸数据（规格书6.1节触摸数据格式）
        touch_detected = GT911_GetTouch(&x_coord, &y_coord);
        
        if (touch_detected) {
            // 输出触摸坐标（支持5点触摸，此处示例为第一点）
            printf("Touch: X=%d, Y=%d (max 5 points)\r\n", x_coord, y_coord);
        }

        HAL_Delay(50);  // 约20Hz刷新率（规格书2.Features支持最高100Hz）
    }

    // lv_init();
    // lv_port_disp_init();
    // setup_ui(ui);
    // events_init(ui);

    int value = 0;
    while (1) {
        value += 1;
        if (value % 10000 == 0) {
            sprintf(buf, "%d", value / 10000);
            // lv_label_set_text(ui->screen_progress, buf);
        }
        // lv_task_handler();
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        // lv_tick_inc(1);
        time_val += 1;
        if (time_val == 1000) {
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            time_val = 0;
        }
    }
}
