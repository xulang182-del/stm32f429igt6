#ifndef __GT911_H
#define __GT911_H

#include "stm32f4xx_hal.h"
#include <stdio.h>
#include <string.h>

/* 设备地址（手册6.1节：支持0x28/0x29和0xBA/0xBB，此处配置为0x28/0x29） */
#define GT911_WRITE_ADDR 0x28
#define GT911_READ_ADDR  0x29

/* 引脚定义（根据硬件设计修改，手册4.引脚配置） */
#define T_SDA_PIN    GPIO_PIN_3
#define T_SDA_PORT   GPIOI
#define T_SCK_PIN    GPIO_PIN_6
#define T_SCK_PORT   GPIOH
#define T_RST_PIN    GPIO_PIN_8
#define T_RST_PORT   GPIOI
#define T_INT_PIN    GPIO_PIN_7
#define T_INT_PORT   GPIOH

/* 寄存器地址（手册8.1节及寄存器描述） */
#define GT911_ID_REG        0x8140  // ID寄存器
#define GT911_RESET_REG     0x8040  // 复位控制寄存器
#define GT911_TOUCH_STATUS  0x814E  // 触摸状态寄存器
#define GT911_FIRST_TOUCH   0x8150  // 第一个触摸点坐标
#define GT911_INT_MODE_REG  0x804D  // 中断模式寄存器
#define GT911_INT_POL_REG   0x8050  // 中断极性寄存器
#define GT911_SCAN_PERIOD   0x8046  // 扫描周期寄存器
#define GT911_GREEN_TIMEOUT 0x8048  // 进入绿色模式超时

/* SDA方向切换（手册6.1节I2C时序） */
#define SDA_IN()  do { T_SDA_PORT->MODER &= ~(3 << (T_SDA_PIN*2)); T_SDA_PORT->MODER |= 0 << (T_SDA_PIN*2); } while(0)
#define SDA_OUT() do { T_SDA_PORT->MODER &= ~(3 << (T_SDA_PIN*2)); T_SDA_PORT->MODER |= 1 << (T_SDA_PIN*2); } while(0)

/* 引脚操作（手册4.引脚功能描述） */
#define I2C_SDA_LOW()  HAL_GPIO_WritePin(T_SDA_PORT, T_SDA_PIN, GPIO_PIN_RESET)
#define I2C_SDA_HIGH() HAL_GPIO_WritePin(T_SDA_PORT, T_SDA_PIN, GPIO_PIN_SET)
#define I2C_SDA_READ() HAL_GPIO_ReadPin(T_SDA_PORT, T_SDA_PIN)

#define I2C_SCK_LOW()  HAL_GPIO_WritePin(T_SCK_PORT, T_SCK_PIN, GPIO_PIN_RESET)
#define I2C_SCK_HIGH() HAL_GPIO_WritePin(T_SCK_PORT, T_SCK_PIN, GPIO_PIN_SET)

#define I2C_RST_LOW()  HAL_GPIO_WritePin(T_RST_PORT, T_RST_PIN, GPIO_PIN_RESET)
#define I2C_RST_HIGH() HAL_GPIO_WritePin(T_RST_PORT, T_RST_PIN, GPIO_PIN_SET)

#define I2C_INT_READ() HAL_GPIO_ReadPin(T_INT_PORT, T_INT_PIN)

/* I2C时序延时（手册6.1节：t_lo≥1.3us, t_hi≥0.6us） */
#define I2C_DELAY() delay_us(2)  // 满足最小时序要求

/* 函数声明 */
void GT911_I2C_Init(void);
void GT911_I2C_Start(void);
void GT911_I2C_Stop(void);
uint8_t GT911_I2C_Wait_Ack(void);
void GT911_I2C_Ack(void);
void GT911_I2C_NAck(void);
uint8_t GT911_I2C_Send_Byte(uint8_t txd);
uint8_t GT911_I2C_Read_Byte(uint8_t ack);
void GT911_HardReset(void);
uint8_t GT911_WriteReg(uint16_t reg, uint8_t *buf, uint8_t len);
uint8_t GT911_ReadReg(uint16_t reg, uint8_t *buf, uint8_t len);
uint8_t GT911_Init(void);
void GT911_EnterSleep(void);
void GT911_ExitSleep(void);
uint8_t GT911_GetTouch(uint16_t *x, uint16_t *y);
void GT911_ScanI2C(void);

#endif