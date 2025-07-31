#include "gt911.h"
#include "delay.h"

/**
 * @brief I2C引脚初始化（手册4.引脚配置及6.1节I2C电气特性）
 * 注：SDA/SCK需配置为开漏输出（OD），RST需外部10K上拉
 */
void GT911_I2C_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOI_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();

    /* SDA/SCK：开漏输出+上拉（符合I2C总线要求） */
    GPIO_InitStruct.Pin   = T_SDA_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_OD;  // 开漏输出
    GPIO_InitStruct.Pull  = GPIO_PULLUP;          // 内部上拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;  // 支持400Kbps
    HAL_GPIO_Init(T_SDA_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = T_SCK_PIN;
    HAL_GPIO_Init(T_SCK_PORT, &GPIO_InitStruct);

    /* RST：推挽输出（手册4.22节：需外部10K上拉） */
    GPIO_InitStruct.Pin   = T_RST_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;  // 依赖外部上拉
    HAL_GPIO_Init(T_RST_PORT, &GPIO_InitStruct);

    /* INT：输入（手册4.16节：中断输出） */
    GPIO_InitStruct.Pin  = T_INT_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;  // 空闲高电平
    HAL_GPIO_Init(T_INT_PORT, &GPIO_InitStruct);

    /* 初始状态：I2C总线空闲，RST拉高 */
    I2C_SCK_HIGH();
    I2C_SDA_HIGH();
    I2C_RST_HIGH();
}

/**
 * @brief I2C起始信号（手册6.1节图6.1时序）
 * 起始条件：SCL高电平时，SDA从高→低
 */
void GT911_I2C_Start(void) {
    SDA_OUT();
    I2C_SDA_HIGH();
    I2C_SCK_HIGH();
    I2C_DELAY();  // t_st1 ≥0.6us
    I2C_SDA_LOW();
    I2C_DELAY();  // t_hd1 ≥0.6us
    I2C_SCK_LOW();  // 准备发送数据
}

/**
 * @brief I2C停止信号（手册6.1节图6.1时序）
 * 停止条件：SCL高电平时，SDA从低→高
 */
void GT911_I2C_Stop(void) {
    SDA_OUT();
    I2C_SCK_LOW();
    I2C_SDA_LOW();
    I2C_DELAY();
    I2C_SCK_HIGH();
    I2C_DELAY();  // t_st3 ≥0.6us
    I2C_SDA_HIGH();
    I2C_DELAY();
}

/**
 * @brief 等待I2C应答（手册6.1节数据传输机制）
 * @return 0-应答成功，1-应答失败
 */
uint8_t GT911_I2C_Wait_Ack(void) {
    uint8_t err = 0;
    SDA_IN();
    I2C_SDA_HIGH();  // 释放SDA
    I2C_DELAY();
    I2C_SCK_HIGH();
    I2C_DELAY();

    while (I2C_SDA_READ()) {  // 等待SDA拉低（应答）
        err++;
        if (err > 250) {  // 超时判定
            GT911_I2C_Stop();
            return 1;
        }
        I2C_DELAY();
    }
    I2C_SCK_LOW();
    return 0;
}

/**
 * @brief 发送I2C应答（手册6.1节）
 */
void GT911_I2C_Ack(void) {
    I2C_SCK_LOW();
    SDA_OUT();
    I2C_SDA_LOW();  // 拉低SDA表示应答
    I2C_DELAY();
    I2C_SCK_HIGH();
    I2C_DELAY();
    I2C_SCK_LOW();
}

/**
 * @brief 发送I2C非应答（手册6.1节）
 */
void GT911_I2C_NAck(void) {
    I2C_SCK_LOW();
    SDA_OUT();
    I2C_SDA_HIGH();  // 拉高SDA表示非应答
    I2C_DELAY();
    I2C_SCK_HIGH();
    I2C_DELAY();
    I2C_SCK_LOW();
}

/**
 * @brief I2C发送一个字节（手册6.1节时序）
 * @param txd：待发送字节
 * @return 0-发送成功，1-发送失败
 */
uint8_t GT911_I2C_Send_Byte(uint8_t txd) {
    uint8_t i;
    SDA_OUT();
    I2C_SCK_LOW();

    for (i = 0; i < 8; i++) {  // 高位先发送
        if ((txd & 0x80) >> 7)
            I2C_SDA_HIGH();
        else
            I2C_SDA_LOW();
        txd <<= 1;
        I2C_DELAY();  // SDA建立时间
        I2C_SCK_HIGH();
        I2C_DELAY();  // t_hi ≥0.6us
        I2C_SCK_LOW();
        I2C_DELAY();  // t_lo ≥1.3us
    }
    return GT911_I2C_Wait_Ack();  // 等待应答
}

/**
 * @brief I2C读取一个字节（手册6.1节时序）
 * @param ack：1-发送应答，0-发送非应答
 * @return 读取到的字节
 */
uint8_t GT911_I2C_Read_Byte(uint8_t ack) {
    uint8_t i, val = 0;
    SDA_IN();

    for (i = 0; i < 8; i++) {  // 高位先接收
        I2C_SCK_LOW();
        I2C_DELAY();  // t_lo ≥1.3us
        I2C_SCK_HIGH();
        val <<= 1;
        if (I2C_SDA_READ()) val++;
        I2C_DELAY();  // t_hi ≥0.6us
    }

    if (ack)
        GT911_I2C_Ack();
    else
        GT911_I2C_NAck();
    return val;
}

/**
 * @brief 硬件复位（手册4.22节及图6.3复位时序）
 * 复位流程：RST拉低≥100us，释放后等待≥5ms
 */
void GT911_HardReset(void) {
    I2C_RST_LOW();
    delay_us(200);  // ≥100us
    I2C_RST_HIGH();
    delay_ms(10);   // ≥5ms，等待芯片上电
}

/**
 * @brief 写入寄存器（手册6.1.2节写操作时序）
 * @param reg：16位寄存器地址
 * @param buf：数据缓冲区
 * @param len：数据长度
 * @return 0-成功，1-失败
 */
uint8_t GT911_WriteReg(uint16_t reg, uint8_t *buf, uint8_t len) {
    uint8_t i;
    GT911_I2C_Start();

    // 发送写地址
    if (GT911_I2C_Send_Byte(GT911_WRITE_ADDR) != 0) {
        GT911_I2C_Stop();
        return 1;
    }

    // 发送16位寄存器地址（高8位+低8位）
    if (GT911_I2C_Send_Byte(reg >> 8) != 0) {
        GT911_I2C_Stop();
        return 1;
    }
    if (GT911_I2C_Send_Byte(reg & 0xFF) != 0) {
        GT911_I2C_Stop();
        return 1;
    }

    // 发送数据
    for (i = 0; i < len; i++) {
        if (GT911_I2C_Send_Byte(buf[i]) != 0) {
            GT911_I2C_Stop();
            return 1;
        }
    }

    GT911_I2C_Stop();
    delay_ms(1);
    return 0;
}

/**
 * @brief 读取寄存器（手册6.1.3节读操作时序）
 * @param reg：16位寄存器地址
 * @param buf：数据缓冲区
 * @param len：数据长度
 * @return 0-成功，1-失败
 */
uint8_t GT911_ReadReg(uint16_t reg, uint8_t *buf, uint8_t len) {
    uint8_t i;
    GT911_I2C_Start();

    // 发送写地址（设置寄存器）
    if (GT911_I2C_Send_Byte(GT911_WRITE_ADDR) != 0) {
        GT911_I2C_Stop();
        return 1;
    }
    GT911_I2C_Send_Byte(reg >> 8);
    GT911_I2C_Send_Byte(reg & 0xFF);

    // 重新启动，发送读地址
    GT911_I2C_Start();
    if (GT911_I2C_Send_Byte(GT911_READ_ADDR) != 0) {
        GT911_I2C_Stop();
        return 1;
    }

    // 读取数据
    for (i = 0; i < len; i++) {
        buf[i] = GT911_I2C_Read_Byte((i != len - 1) ? 1 : 0);
    }

    GT911_I2C_Stop();
    return 0;
}

/**
 * @brief 初始化GT911（手册8.6节自校准及初始化流程）
 * @return 0-成功，1-失败
 */
uint8_t GT911_Init(void) {
    uint8_t temp[4];
    uint8_t retry = 3;

    GT911_I2C_Init();
    GT911_HardReset();  // 硬件复位

    // 读取ID（手册8.1节：0x8140存储"911"）
    while (retry--) {
        if (GT911_ReadReg(GT911_ID_REG, temp, 4) == 0) {
            if (strncmp((char*)temp, "911", 3) == 0) break;
        }
        delay_ms(10);
    }
    if (retry == 0) {
        printf("GT911 ID验证失败\r\n");
        return 1;
    }
    printf("GT911 ID: %c%c%c\r\n", temp[0], temp[1], temp[2]);

    // 软复位（手册8.1节：0x8040写入0x01）
    temp[0] = 0x01;
    if (GT911_WriteReg(GT911_RESET_REG, temp, 1) != 0) {
        printf("软复位失败\r\n");
        return 1;
    }
    delay_ms(200);  // 等待自校准完成（手册8.6节：<200ms）

    // 配置中断：电平模式+低电平有效（手册8.2节）
    temp[0] = 0x00;  // 0x804D=0：电平模式
    GT911_WriteReg(GT911_INT_MODE_REG, temp, 1);
    temp[0] = 0x00;  // 0x8050=0：低电平有效
    GT911_WriteReg(GT911_INT_POL_REG, temp, 1);

    // 配置扫描周期（手册8.1节：正常模式7-10ms）
    temp[0] = 0x0A;  // 10ms周期
    GT911_WriteReg(GT911_SCAN_PERIOD, temp, 1);

    // 清除触摸状态（手册8.1节：0x814E写入0x00）
    temp[0] = 0x00;
    GT911_WriteReg(GT911_TOUCH_STATUS, temp, 1);

    printf("GT911初始化成功\r\n");
    return 0;
}

/**
 * @brief 进入睡眠模式（手册8.3节）
 * 注：需先确保INT为低电平，再发送睡眠命令
 */
void GT911_EnterSleep(void) {
    uint8_t cmd = 0x05;  // 睡眠模式命令
    GT911_WriteReg(GT911_RESET_REG, &cmd, 1);
    delay_ms(1);
}

/**
 * @brief 退出睡眠模式（手册8.3节）
 * 注：INT引脚需保持高电平2-5ms
 */
void GT911_ExitSleep(void) {
    HAL_GPIO_WritePin(T_INT_PORT, T_INT_PIN, GPIO_PIN_SET);
    delay_ms(5);  // 保持高电平≥2ms
    HAL_GPIO_WritePin(T_INT_PORT, T_INT_PIN, GPIO_PIN_RESET);
    delay_ms(10);  // 恢复正常模式
}

/**
 * @brief 获取触摸坐标（手册8.1节触摸数据格式）
 * @param x/y：输出坐标
 * @return 1-有触摸，0-无触摸
 */
uint8_t GT911_GetTouch(uint16_t *x, uint16_t *y) {
    uint8_t buf[8];
    uint8_t status;

    // 读取触摸状态（0x814E：bit7=1表示有触摸）
    if (GT911_ReadReg(GT911_TOUCH_STATUS, &status, 1) != 0)
        return 0;

    if (status & 0x80) {  // 有触摸
        // 读取第一个触摸点（0x8150：x低8位、x高8位、y低8位、y高8位）
        if (GT911_ReadReg(GT911_FIRST_TOUCH, buf, 8) != 0)
            return 0;

        // 解析坐标（低字节在前，手册8.1节）
        *x = (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
        *y = (uint16_t)buf[2] | ((uint16_t)buf[3] << 8);

        // 清除触摸标志（必须操作，否则会持续触发）
        status = 0x00;
        GT911_WriteReg(GT911_TOUCH_STATUS, &status, 1);
        return 1;
    }

    return 0;  // 无触摸
}

/**
 * @brief I2C设备扫描（调试用）
 */
void GT911_ScanI2C(void) {
    uint8_t i, ack;
    printf("扫描I2C设备...\r\n");
    for (i = 0; i < 128; i++) {
        GT911_I2C_Start();
        ack = GT911_I2C_Send_Byte(i << 1);  // 发送写地址
        GT911_I2C_Stop();
        if (ack == 0)
            printf("发现设备：0x%02X\r\n", i);
    }
    printf("扫描完成\r\n");
}