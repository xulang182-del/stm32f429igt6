mkdir build
cd build
del LCD_RGB.elf
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build . -j 16
cd ..
openocd -f interface/stlink.cfg -f stm32429i_eval_stlink.cfg -c "program build/LCD_RGB.elf reset exit"
