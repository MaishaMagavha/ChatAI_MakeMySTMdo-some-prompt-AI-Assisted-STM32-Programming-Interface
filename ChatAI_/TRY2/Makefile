# Project name
PROJECT = TRY2

# Toolchain
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Compiler/Linker flags
CFLAGS  = -mcpu=cortex-m0 -mthumb -O2 -g -Wall -fdata-sections -ffunction-sections \
          -DSTM32F051x8
LDFLAGS = -TSTM32F051C6TX_FLASH.ld -Wl,--gc-sections

# Include paths
INCLUDES = -ICore/Inc \
           -IDrivers/CMSIS/Include \
           -IDrivers/CMSIS/Device/ST/STM32F0xx/Include \
           -IDrivers/STM32F0xx_HAL_Driver/Inc

# Source files
SRCS = Core/Src/main.c \
       Core/Src/stm32f0xx_hal_msp.c \
       Core/Src/stm32f0xx_it.c \
       Core/Src/syscalls.c \
       Core/Src/sysmem.c \
       Core/Src/system_stm32f0xx.c \
       Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal.c \
       Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal_cortex.c \
       Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal_gpio.c \
       Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal_rcc.c \
       Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal_rcc_ex.c
# Add more HAL driver source files here if your project uses them

# Startup file
STARTUP = Core/Startup/startup_stm32f051c6tx.s

# Object files
OBJS = $(SRCS:.c=.o) $(STARTUP:.s=.o)

# Default build target
all: $(PROJECT).bin

# Compilation rules
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

# Linking
$(PROJECT).elf: $(OBJS) STM32F051C6TX_FLASH.ld
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@

# Create binary from ELF
$(PROJECT).bin: $(PROJECT).elf
	$(OBJCOPY) -O binary $< $@

# Flash to device using stlink
flash: $(PROJECT).bin
	st-flash write $(PROJECT).bin 0x8000000

# Clean build files
clean:
	rm -f $(OBJS) $(PROJECT).elf $(PROJECT).bin
