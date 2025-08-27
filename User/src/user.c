#include "user.h"
char rx_buff[1] = {0};


int main() {
    HAL_Init();
    SystemClock_Config();

    MX_RTC_Init();
    MX_DMA_Init();
    MX_USART1_UART_Init();
    printf("printf test\r\n");
    usb_reset();

    MX_TIM6_Init();
    MX_GPIO_Init();
    MX_FMC_Init();
    MX_I2C2_Init();
    printf("hal init finished\r\n");

#if USE_WS2812B
    WS2812_init();
    printf("WS2812 init finished\r\n");
#endif
#if USE_DS18B20
    DS18B20_init();
    printf("ds18b20 init finished\r\n");
#endif
#if USE_AHT10
    aht10_init();
#endif
    printf("sensor init finished\r\n");

    lv_init();
    printf("lv init finished\r\n");
    lv_port_disp_init();
    printf("lv disp init finished\r\n");
    lv_port_indev_init();
    printf("lv index init finished\r\n");
    lv_port_fs_init();
    printf("lv fs init finished\r\n");

    load_font();
    gui_init();
    setup_ui(ui);
    events_init(ui);
    custom_init(ui);
    printf("lvgl init finished\r\n");

    HAL_TIM_Base_Start_IT(&htim6);
    HAL_UART_Receive_DMA(&huart1, (uint8_t *)rx_buff, 1);

    int count = 0;
    while (1) {
        lv_task_handler();
        delay_us(20);
    }
}
