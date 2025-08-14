#include "user.h"
char rx_buff[1] = {0};

int main() {
    HAL_Init();
    SystemClock_Config();
    MX_RTC_Init();
    MX_DMA_Init();
    MX_USART1_UART_Init();
    MX_TIM6_Init();
    printf("printf test\r\n");
    MX_GPIO_Init();
    MX_FMC_Init();
    MX_I2C2_Init();

    WS2812_init();
    DS18B20_init();
    aht10_init();
    
    lv_init();
    // lv_mem_init();
    printf("LV_MEM_ADR: %x\r\n", LV_MEM_ADR);
    void* test_ptr = lv_malloc(256);
    printf("test_ptr = %x\r\n", test_ptr);
    void* test_ptr_1 = lv_malloc(1024 * 5);
    printf("test_ptr_1 = %x\r\n", test_ptr);

    lv_port_disp_init();
    lv_port_indev_init();
    lv_port_fs_init();

    gui_init();
    setup_ui(ui);

    events_init(ui);
    custom_init(ui);

    HAL_TIM_Base_Start_IT(&htim6);
    HAL_UART_Receive_DMA(&huart1, (uint8_t *)rx_buff, 1);

    int count = 0;
    while (1) {
        lv_task_handler();
        HAL_Delay(5);
    }
}
