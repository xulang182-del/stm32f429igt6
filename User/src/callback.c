#include "callback.h"
char rx_data[128];
char string_buffer[128];
file_transfer_protocal tfp;

#define Serial_DEBUG 1
#if Serial_DEBUG
#define SerialDebug(...) printf(__VA_ARGS__)
#else
#define SerialDebug(...)
#endif

void execute_command();

void timestamp_to_rtc(uint32_t timestamp, int8_t timezone_offset, RTC_TimeTypeDef *sTime,
                      RTC_DateTypeDef *sDate) {
    if (sTime == NULL || sDate == NULL) return;

    struct tm timeinfo;
    time_t t_val                   = (time_t)timestamp;
    const time_t *__restrict t_ptr = &t_val;
    gmtime_r(t_ptr, &timeinfo);

    timeinfo.tm_hour += timezone_offset;
    if (timeinfo.tm_hour >= 24) {
        timeinfo.tm_hour -= 24;
        timeinfo.tm_mday += 1;
    } else if (timeinfo.tm_hour < 0) {
        timeinfo.tm_hour += 24;
        timeinfo.tm_mday -= 1;
    }

    sTime->Hours          = timeinfo.tm_hour;
    sTime->Minutes        = timeinfo.tm_min;
    sTime->Seconds        = timeinfo.tm_sec;
    sTime->DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime->StoreOperation = RTC_STOREOPERATION_RESET;

    sDate->WeekDay = (timeinfo.tm_wday == 0) ? 7 : timeinfo.tm_wday;
    sDate->Month   = timeinfo.tm_mon + 1;
    sDate->Date    = timeinfo.tm_mday;

    uint16_t full_year = timeinfo.tm_year + 1900;
    if (full_year >= 2000 && full_year <= 2099) {
        sDate->Year = full_year % 100;
    } else {
        sDate->Year = 0;
    }
}

int time_val = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM7) {
        HAL_IncTick();
    }
    if (htim->Instance == TIM6) {
        lv_tick_inc(1);
        time_val += 1;
        if (time_val == 1000) {
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            time_val = 0;
        }
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *UartHandle) {
    static uint8_t receive_byte = 0;

    if (tfp.transfering) {
        UINT real_write = 0;
        UINT write_size = tfp.block_size;
        UINT read_size  = tfp.block_size;
        tfp.left_block_num -= 1;
        if (tfp.left_block_num == 1) {
            if (tfp.file_size % tfp.block_size != 0) {
                read_size = tfp.file_size % tfp.block_size;
            } else {
                read_size = tfp.block_size;
            }
            SerialDebug("last block size: %d\r\n", read_size);
        } else if (tfp.left_block_num == 0) {
            tfp.transfering = false;
            if (tfp.file_size % tfp.block_size != 0) {
                write_size = tfp.file_size % tfp.block_size;
            } else {
                write_size = tfp.block_size;
            }
            f_write(&tfp.file, tfp.data, write_size, &real_write);
            f_close(&tfp.file);

            FRESULT res;
            FILINFO fno;

            res = f_stat(tfp.file_path, &fno);
            if (res == FR_OK) {
                printf("file transfer complete, total %d bytes\r\n", fno.fsize);
            } else {
                printf("file stat error\r\n");
            }
            HAL_UART_Receive_DMA(&huart1, (uint8_t *)rx_buff, 1);
            return;
        }
        f_write(&tfp.file, tfp.data, write_size, &real_write);
        if (real_write != tfp.block_size) {
            SerialDebug("write error, real_write: %d\r\n", real_write);
        } else {
            SerialDebug("write block %d, OK\r\n", real_write);
        }

        printf("READY\r\n");
        HAL_UART_Receive_DMA(&huart1, (uint8_t *)tfp.data, read_size);
        return;
    }

    if (rx_buff[0] != '\r') {
        receive_byte += 1;
        rx_data[receive_byte - 1] = rx_buff[0];
    }

    if (rx_buff[0] == '\n') {

        execute_command();
        memset(rx_data, 0, sizeof(rx_data));
        receive_byte = 0;
    }
    rx_buff[0] = 0;
    HAL_UART_Receive_DMA(&huart1, (uint8_t *)rx_buff, 1);
}

extern int screen_digital_clock_1_hour_value;
extern int screen_digital_clock_1_min_value;
extern int screen_digital_clock_1_sec_value;

void execute_command() {
    char cmd[128];
    double value;
    RTC_DateTypeDef sDateStructure;
    RTC_TimeTypeDef sTimeStructure;
    sscanf((const char *)rx_data, "%s %lf\r\n", cmd, &value);
    printf("execute command %s, value: %.2f\r\n", cmd, value);
    if (strcmp("CORRECT_CLOCK", cmd) == 0) {
        timestamp_to_rtc((uint32_t)value, 0, &sTimeStructure, &sDateStructure);
        HAL_RTC_SetTime(&hrtc, &sTimeStructure, RTC_FORMAT_BCD);
        HAL_RTC_SetDate(&hrtc, &sDateStructure, RTC_FORMAT_BCD);
        screen_digital_clock_1_hour_value = sTimeStructure.Hours;
        screen_digital_clock_1_min_value  = sTimeStructure.Minutes;
        screen_digital_clock_1_sec_value  = sTimeStructure.Seconds;
        printf("set time to %d-%d-%d %d:%d:%d\r\n", sDateStructure.Year, sDateStructure.Month,
               sDateStructure.Date, screen_digital_clock_1_hour_value,
               screen_digital_clock_1_min_value, screen_digital_clock_1_sec_value);
    } else if (strcmp("TEST", cmd) == 0) {
        printf("test response\r\n");
    } else if (strncmp("FILE", cmd, 4) == 0) {
        char file_name[20];
        sscanf(cmd, "FILE_%49[^_]_%d %d", file_name, &tfp.block_size);
        uint16_t file_size = (uint16_t)value;
        uint16_t block_num = 0;
        if (file_size % tfp.block_size != 0) {
            block_num = file_size / tfp.block_size + 1;
        } else {
            block_num = file_size / tfp.block_size;
        }
        tfp.transfering    = true;
        tfp.left_block_num = block_num;
        tfp.file_size      = file_size;
        sprintf(tfp.file_path, "0:/%s", file_name);
        f_open(&tfp.file, tfp.file_path, FA_WRITE | FA_OPEN_ALWAYS);
        sprintf(string_buffer, "transferring file: %s, file_size: %d\r\n", tfp.file_path,
                file_size);
        SerialDebug("file path: %s, file_size: %d, block_num: %d, block_size: %d\r\n",
                    tfp.file_path, tfp.file_size, tfp.left_block_num, tfp.block_size);
        printf("READY\r\n");
        HAL_UART_Receive_DMA(&huart1, tfp.data, tfp.block_size);
    }
}
