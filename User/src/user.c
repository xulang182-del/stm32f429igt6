#include "user.h"
char rx_buff[1] = {0};

void USB_reset() {
    // 上电后，先把PA12(D+线)置低，令USB主机认为设备已断开
    // 避免电脑USB主机发起枚举要求，等后面初始化时再置高
    __HAL_RCC_GPIOA_CLK_ENABLE();                                 // 使能GPIOA
    GPIO_InitTypeDef GPIO_InitStruct = {0};                       // 初始化结构体
    GPIO_InitStruct.Pin              = GPIO_PIN_12;               // 引脚
    GPIO_InitStruct.Mode             = GPIO_MODE_OUTPUT_PP;       // 工作模式:推挽输出
    GPIO_InitStruct.Speed            = GPIO_SPEED_FREQ_VERY_HIGH; // 引脚速率
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);                       // 初始化
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12,
                      GPIO_PIN_RESET); // PA12(D+线)置低电平：令电脑USB主机认为设备已断开，释放端口
}

int main() {
    HAL_Init();
    SystemClock_Config();
    USB_reset();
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
    lv_port_disp_init();
    lv_port_indev_init();
    lv_port_fs_init();
    // MX_USB_DEVICE_Init();

    gui_init();
    setup_ui(ui);
    events_init(ui);
    custom_init(ui);

    HAL_TIM_Base_Start_IT(&htim6);
    HAL_UART_Receive_DMA(&huart1, (uint8_t *)rx_buff, 1);

    int count = 0;
    while (1) {
        lv_task_handler();
        HAL_Delay(1);
    }
}
