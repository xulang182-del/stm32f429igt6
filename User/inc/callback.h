#ifndef __CALLBACK_H
#define __CALLBACK_H

#include "lv_port_fs.h"
#include "string.h"
#include "user.h"
#include <time.h>
#include "sections.h"

#define MAX_BLOCK_SIZE (1 * 1024)
typedef struct {
    char file_path[20];
    bool transfering;
    uint8_t data[MAX_BLOCK_SIZE];
    uint16_t left_block_num;
    uint16_t file_size;
    uint16_t block_size;
    FIL file;
} file_transfer_protocal;

#endif
