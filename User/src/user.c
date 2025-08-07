#include "user.h"

char buf[32];


int main() {
    HAL_Init();
    SystemClock_Config();
    MX_USART1_UART_Init();
    MX_TIM6_Init();
    printf("printf test\r\n");
    MX_GPIO_Init();
    MX_FMC_Init();

    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    lv_port_fs_init();
    gui_init();
    setup_ui(ui);
    events_init(ui);

    HAL_TIM_Base_Start_IT(&htim6);
    while (1) {
        lv_task_handler();
        HAL_Delay(5);
    }
}
