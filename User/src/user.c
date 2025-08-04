#include "user.h"

char buf[32];
lv_ui guider_ui;
lv_ui *ui    = &guider_ui;
int time_val = 0;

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
    setup_ui(ui);
    events_init(ui);

    HAL_TIM_Base_Start_IT(&htim6);
    while (1) {
        lv_task_handler();
        HAL_Delay(5);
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
