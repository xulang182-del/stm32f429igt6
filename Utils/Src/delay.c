#include "delay.h"

/**
 * @bieaf 微秒延时函数
 * @detail 注意:由于指令执行需要时间, 实际的延时精度约为1微秒
 *
 * @param unsigned int Delay 延时的微秒
 */

void delay_us(uint32_t us) {
    uint32_t tickstart     = SysTick->VAL;
    uint32_t tickNum       = 0;
    uint32_t tickMax       = SysTick->LOAD + 1;
    uint32_t delay_usvalue = (tickMax / 1000) * us;
    while (1) {
        uint32_t cur_tick = SysTick->VAL;
        if (cur_tick > tickstart) {
            tickNum = tickstart + (tickMax - cur_tick);
        } else {
            tickNum = tickstart - cur_tick;
        }

        if (tickNum > delay_usvalue) {
            return;
        }
    }
}
