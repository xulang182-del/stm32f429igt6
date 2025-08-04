#include "test.h"
/*显示SD卡的信息*/
void SDCard_ShowInfo(void) {
    // SD卡信息结构体变量
    HAL_SD_CardInfoTypeDef cardInfo;
    HAL_StatusTypeDef res = HAL_SD_GetCardInfo(&hsd, &cardInfo);

    if (res != HAL_OK) {
        printf("HAL_SD_GetCardInfo() error\r\n");
        return;
    }

    printf("\r\n*** HAL_SD_GetCardInfo() info ***\r\n");
    printf("Card Type= %d\r\n", cardInfo.CardType);
    printf("Card Version= %d\r\n", cardInfo.CardVersion);
    printf("Card Class= %d\r\n", cardInfo.Class);
    printf("Relative Card Address= %d\r\n", cardInfo.RelCardAdd);
    printf("Block Count= %d\r\n", cardInfo.BlockNbr);
    printf("Block Size(Bytes)= %d\r\n", cardInfo.BlockSize);
    printf("LogiBlockCount= %d\r\n", cardInfo.LogBlockNbr);
    printf("LogiBlockSize(Bytes)= %d\r\n", cardInfo.LogBlockSize);
    printf("SD Card Capacity(MB)= %d\r\n", cardInfo.BlockNbr >> 1 >> 10);
}

// 获取SD卡当前状态
void SDCard_ShowStatus(void) {
    // SD卡状态结构体变量
    HAL_SD_CardStatusTypeDef cardStatus;
    HAL_StatusTypeDef res = HAL_SD_GetCardStatus(&hsd, &cardStatus);

    if (res != HAL_OK) {
        printf("HAL_SD_GetCardStatus() error\r\n");
        return;
    }

    printf("\r\n*** HAL_SD_GetCardStatus() info ***\r\n");
    printf("DataBusWidth= %d\r\n", cardStatus.DataBusWidth);
    printf("CardType= %d\r\n", cardStatus.CardType);
    printf("SpeedClass= %d\r\n", cardStatus.SpeedClass);
    printf("AllocationUnitSize= %d\r\n", cardStatus.AllocationUnitSize);
    printf("EraseSize= %d\r\n", cardStatus.EraseSize);
    printf("EraseTimeout= %d\r\n", cardStatus.EraseTimeout);
}

/*SD卡擦除测试*/
void SDCard_EraseBlocks(void) {
    uint32_t BlockAddrStart = 0;
    uint32_t BlockAddrEnd   = 10;

    printf("\r\n*** Erasing blocks ***\r\n");

    if (HAL_SD_Erase(&hsd, BlockAddrStart, BlockAddrEnd) == HAL_OK)
        printf("Erasing blocks,OK\r\n");
    else
        printf("Erasing blocks,fail\r\n");

    HAL_SD_CardStateTypeDef cardState = HAL_SD_GetCardState(&hsd);
    printf("GetCardState()= %d\r\n", cardState);

    while (cardState != HAL_SD_CARD_TRANSFER) {
        HAL_Delay(1);
        cardState = HAL_SD_GetCardState(&hsd);
    }
    printf("Blocks 0-10 is erased.\r\n");
}

/*SD卡写入测试函数*/
void SDCard_TestWrite(void) {
    printf("\r\n*** Writing blocks ***\r\n");

    // BLOCKSIZE为512，在stm32f4xx_hal_sd.h中被定义
    uint8_t pData[BLOCKSIZE] = "Hello, welcome to UPC\0";
    uint32_t BlockAddr       = 5;
    uint32_t BlockCount      = 1;
    uint32_t TimeOut         = 1000;

    if (HAL_SD_WriteBlocks(&hsd, pData, BlockAddr, BlockCount, TimeOut) == HAL_OK) {
        printf("Write to block 5, OK\r\n");
        printf("The string is: %s\r\n", pData);
    } else {
        printf("Write to block 5, fail ***\r\n");
        return;
    }

    for (uint16_t i = 0; i < BLOCKSIZE; i++)
        pData[i] = i;

    BlockAddr = 6;
    if (HAL_SD_WriteBlocks(&hsd, pData, BlockAddr, BlockCount, TimeOut) == HAL_OK) {
        printf("Write block 6, OK\r\n");
        printf("Data in [10:15] is: ");
        for (uint16_t j = 11; j <= 15; j++) {
            printf("%d,", pData[j]);
        }
        printf("\r\n");
    } else
        printf("Write to block 6, fail ***\r\n");
}

/*SD卡读取测试函数*/
void SDCard_TestRead(void) {
    printf("\r\n*** Reading blocks ***\r\n");

    uint8_t pData[BLOCKSIZE];
    uint32_t BlockAddr  = 5;
    uint32_t BlockCount = 1;
    uint32_t TimeOut    = 1000;

    if (HAL_SD_ReadBlocks(&hsd, pData, BlockAddr, BlockCount, TimeOut) == HAL_OK)
    // if(HAL_SD_ReadBlocks_IT(&hsd,pData,BlockAddr,BlockCount) == HAL_OK)
    {
        printf("Read block 5, OK\r\n");
        printf("The string is: %s\r\n", pData);
    } else {
        printf("Read block 5, fail ***\r\n");
        return;
    }

    BlockAddr = 6;
    if (HAL_SD_ReadBlocks(&hsd, pData, BlockAddr, BlockCount, TimeOut) == HAL_OK)
    // if(HAL_SD_ReadBlocks_IT(&hsd,pData,BlockAddr,BlockCount) == HAL_OK)
    {
        printf("Read block 6, OK\r\n");
        printf("Data in [10:15] is: ");

        for (uint16_t j = 11; j <= 15; j++) {
            printf("%d,", pData[j]);
        }
        printf("\r\n");
    }
}

void fatfs_test() {
    FATFS fs;                    /* FatFs 文件系统对象 */
    FIL file;                    /* 文件对象 */
    FRESULT f_res;               /* 文件操作结果 */
    UINT fnum;                   /* 文件成功读写数量 */
    BYTE ReadBuffer[1024] = {0}; /* 读缓冲区 */
    BYTE WriteBuffer[]    =      /* 写缓冲区 */
        "This is STM32 working with FatFs \r\n";
	uint8_t work_buffer[512]; 

    printf("\r\n ****** FatFs Example ****** \r\n \r\n");

    // 在外部 SD 卡挂载文件系统，文件系统挂载时会对 SD 卡初始化
    // note:必须先要保证SD卡正常拥有FAT文件系统，如果没有会失败。
    f_res = f_mount(&fs, "0:", 1);

    /*----------------------- 格式化测试 ---------------------------*/
    printf("\r\n ****** Register the file system object to the FatFs module ****** \r\n");

    /* 如果没有文件系统就格式化创建创建文件系统 */
    if (f_res == FR_NO_FILESYSTEM) {
        printf("The SD card does not yet have a file system and is about to be formatted... \r\n");
        /* 格式化 */
        f_res = f_mkfs("0:", FM_FAT32, 512, work_buffer, sizeof(work_buffer));
        if (f_res == FR_OK) {
            printf("The SD card successfully formatted the file system\r\n");
            /* 格式化后，先取消挂载 */
            f_res = f_mount(NULL, "0:", 1);
            /* 重新挂载 */
            f_res = f_mount(&fs, "0:", 1);
        } else {
            printf("The format failed\r\n");
            while (1)
                ;
        }
    } else if (f_res != FR_OK) {
        printf(" mount error : %d \r\n", f_res);
        while (1)
            ;
    } else {
        printf(" mount sucess!!! \r\n");
    }

    /*----------------------- 文件系统测试：写测试 -----------------------------*/
    /* 打开文件，如果文件不存在则创建它 */
    printf("\r\n ****** Create and Open new text file objects with write access ****** \r\n");

    f_res = f_open(&file, "0:FatFs STM32cube.txt", FA_CREATE_ALWAYS | FA_WRITE);
    if (f_res == FR_OK) {
        printf(" open file sucess!!! \r\n");
        /* 将指定存储区内容写入到文件内 */
        printf("\r\n****** Write data to the text files ******\r\n");
        f_res = f_write(&file, WriteBuffer, sizeof(WriteBuffer), &fnum);
        if (f_res == FR_OK) {
            printf(" write file sucess!!! (%d)\n", fnum);
            printf(" write Data : %s\r\n", WriteBuffer);
        } else {
            printf(" write file error : %d\r\n", f_res);
        }
        /* 不再读写，关闭文件 */
        f_close(&file);
    } else {
        printf(" open file error : %d\r\n", f_res);
    }

    /*------------------- 文件系统测试：读测试 ------------------------------------*/
    printf("\r\n****** Read data from the text files ******\r\n");
    f_res = f_open(&file, "0:FatFs STM32cube.txt", FA_OPEN_EXISTING | FA_READ);
    if (f_res == FR_OK) {
        printf(" open file sucess!!! \r\n");
        f_res = f_read(&file, ReadBuffer, sizeof(ReadBuffer), &fnum);
        if (f_res == FR_OK) {
            printf("read sucess!!! (%d)\n", fnum);
            printf("read Data : %s\r\n", ReadBuffer);
        } else {
            printf(" read error!!! %d\r\n", f_res);
        }
    } else {
        printf(" open file error : %d\r\n", f_res);
    }
    /* 不再读写，关闭文件 */
    f_close(&file);
    /* 不再使用文件系统，取消挂载文件系统 */
    f_mount(NULL, "0:", 1);
    /* 操作完成，停机 */
}
