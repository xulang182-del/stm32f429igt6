#include "delay.h"

/**
 * @brief  微秒延时（基于 SysTick 定时器）
 * @param  us: 延时微秒数 (0 ~ 2^24 / (SystemCoreClock/1e6))，通常足够覆盖软件I2C需求
 */
void delay_us(uint32_t us) {
    uint32_t ticks = us * (SystemCoreClock / 1000000U); // 计算需要的时钟周期数
    uint32_t start = SysTick->VAL;                      // 记录当前计数值

    // SysTick 为向下计数器，处理溢出逻辑
    while (1) {
        uint32_t current = SysTick->VAL;
        uint32_t elapsed;

        if (current < start) {
            elapsed = start - current; // 未溢出时的差值
        } else {
            elapsed = (SysTick->LOAD + 1U) - (current - start); // 溢出时的差值
        }

        if (elapsed >= ticks) {
            break; // 延时完成
        }
    }
}

void delay_ms(uint32_t ms) {
    HAL_Delay(ms);
}
