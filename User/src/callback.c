#include "callback.h"

int time_val = 0;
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

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        
    }
}
