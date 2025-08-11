#include "gui.h"

lv_ui guider_ui;
lv_ui *ui = &guider_ui;

void gui_init() {
    load_bin_to_sdram("0:/lvgl_app/images/"
                      "moutain.bin");
    
}
