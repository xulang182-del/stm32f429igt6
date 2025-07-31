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
lv_ui guider_ui;
lv_ui *ui    = &guider_ui;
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

    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    setup_ui(ui);
    events_init(ui);

    int value = 0;
    while (1) {
        value += 1;
        if (value % 10000 == 0) {
            sprintf(buf, "%d", value / 10000);
            lv_label_set_text(ui->screen_progress, buf);
        }
        lv_task_handler();
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        lv_tick_inc(1);
        time_val += 1;
        if (time_val == 1000) {
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            time_val = 0;
        }
    }
}
