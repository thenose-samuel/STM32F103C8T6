```
// To compile and flash
 arm-none-eabi-gcc -mcpu=cortex-m3 main.c -c && arm-none-eabi-gcc -T link.ld -nostdlib main.o -o firmware.elf && 
 arm-none-eabi-objcopy -O binary firmware.elf firmware.bin &&  
 st-flash --reset write firmware.bin 0x8000000
```
