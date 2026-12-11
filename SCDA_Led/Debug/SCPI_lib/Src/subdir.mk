################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SCPI_lib/Src/error.c \
../SCPI_lib/Src/expression.c \
../SCPI_lib/Src/fifo.c \
../SCPI_lib/Src/ieee488.c \
../SCPI_lib/Src/lexer.c \
../SCPI_lib/Src/minimal.c \
../SCPI_lib/Src/parser.c \
../SCPI_lib/Src/units.c \
../SCPI_lib/Src/utils.c 

OBJS += \
./SCPI_lib/Src/error.o \
./SCPI_lib/Src/expression.o \
./SCPI_lib/Src/fifo.o \
./SCPI_lib/Src/ieee488.o \
./SCPI_lib/Src/lexer.o \
./SCPI_lib/Src/minimal.o \
./SCPI_lib/Src/parser.o \
./SCPI_lib/Src/units.o \
./SCPI_lib/Src/utils.o 

C_DEPS += \
./SCPI_lib/Src/error.d \
./SCPI_lib/Src/expression.d \
./SCPI_lib/Src/fifo.d \
./SCPI_lib/Src/ieee488.d \
./SCPI_lib/Src/lexer.d \
./SCPI_lib/Src/minimal.d \
./SCPI_lib/Src/parser.d \
./SCPI_lib/Src/units.d \
./SCPI_lib/Src/utils.d 


# Each subdirectory must supply rules for building sources it contributes
SCPI_lib/Src/%.o SCPI_lib/Src/%.su SCPI_lib/Src/%.cyclo: ../SCPI_lib/Src/%.c SCPI_lib/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-SCPI_lib-2f-Src

clean-SCPI_lib-2f-Src:
	-$(RM) ./SCPI_lib/Src/error.cyclo ./SCPI_lib/Src/error.d ./SCPI_lib/Src/error.o ./SCPI_lib/Src/error.su ./SCPI_lib/Src/expression.cyclo ./SCPI_lib/Src/expression.d ./SCPI_lib/Src/expression.o ./SCPI_lib/Src/expression.su ./SCPI_lib/Src/fifo.cyclo ./SCPI_lib/Src/fifo.d ./SCPI_lib/Src/fifo.o ./SCPI_lib/Src/fifo.su ./SCPI_lib/Src/ieee488.cyclo ./SCPI_lib/Src/ieee488.d ./SCPI_lib/Src/ieee488.o ./SCPI_lib/Src/ieee488.su ./SCPI_lib/Src/lexer.cyclo ./SCPI_lib/Src/lexer.d ./SCPI_lib/Src/lexer.o ./SCPI_lib/Src/lexer.su ./SCPI_lib/Src/minimal.cyclo ./SCPI_lib/Src/minimal.d ./SCPI_lib/Src/minimal.o ./SCPI_lib/Src/minimal.su ./SCPI_lib/Src/parser.cyclo ./SCPI_lib/Src/parser.d ./SCPI_lib/Src/parser.o ./SCPI_lib/Src/parser.su ./SCPI_lib/Src/units.cyclo ./SCPI_lib/Src/units.d ./SCPI_lib/Src/units.o ./SCPI_lib/Src/units.su ./SCPI_lib/Src/utils.cyclo ./SCPI_lib/Src/utils.d ./SCPI_lib/Src/utils.o ./SCPI_lib/Src/utils.su

.PHONY: clean-SCPI_lib-2f-Src

