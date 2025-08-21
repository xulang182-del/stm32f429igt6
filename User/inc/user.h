#ifndef __USER_H
#define __USER_H

#include "stdio.h"
#include "sections.h"
#include "bsp_driver_sd.h"
#include "dma.h"
#include "dma2d.h"
#include "fatfs.h"
#include "fmc.h"
#include "gpio.h"
#include "i2c.h"
#include "ltdc.h"
#include "main.h"
#include "rtc.h"
#include "sdio.h"
#include "test.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"

#include "custom.h"
#include "events_init.h"
#include "gui.h"
#include "gui_guider.h"
#include "lv_port_disp.h"
#include "lv_port_fs.h"
#include "lv_port_indev.h"
#include "widgets_init.h"

#include "DS18B20.h"
#include "WS2812B.h"
#include "aht10.h"
#include "gt911.h"
#include "lcd.h"

extern RTC_TimeTypeDef sTime;
extern char rx_buff[1];
#endif // __USER_H
