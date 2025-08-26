python tool/replace_code.py
mkdir build
cd build
del LCD_RGB.elf
del startup_stm32f429xx.s
del STM32F429XX_FLASH.ld

cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build . -j 16
cd ..
openocd -f interface/stlink.cfg -f stm32429i_eval_stlink.cfg -c "program build/LCD_RGB.elf reset exit"
