#ifndef __TEST_H
#define __TEST_H

#include "sdio.h"
#include "stm32f4xx_hal_sd.h"
#include "fatfs.h"
#include "bsp_driver_sd.h"

void SDCard_ShowInfo(void);
void SDCard_ShowStatus(void);
void SDCard_EraseBlocks(void);
void SDCard_TestWrite(void);

void SDCard_TestRead();
void fatfs_test(void);

#endif