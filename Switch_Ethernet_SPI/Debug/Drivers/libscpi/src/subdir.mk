################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/libscpi/src/error.c \
../Drivers/libscpi/src/expression.c \
../Drivers/libscpi/src/fifo.c \
../Drivers/libscpi/src/ieee488.c \
../Drivers/libscpi/src/lexer.c \
../Drivers/libscpi/src/minimal.c \
../Drivers/libscpi/src/parser.c \
../Drivers/libscpi/src/units.c \
../Drivers/libscpi/src/utils.c 

OBJS += \
./Drivers/libscpi/src/error.o \
./Drivers/libscpi/src/expression.o \
./Drivers/libscpi/src/fifo.o \
./Drivers/libscpi/src/ieee488.o \
./Drivers/libscpi/src/lexer.o \
./Drivers/libscpi/src/minimal.o \
./Drivers/libscpi/src/parser.o \
./Drivers/libscpi/src/units.o \
./Drivers/libscpi/src/utils.o 

C_DEPS += \
./Drivers/libscpi/src/error.d \
./Drivers/libscpi/src/expression.d \
./Drivers/libscpi/src/fifo.d \
./Drivers/libscpi/src/ieee488.d \
./Drivers/libscpi/src/lexer.d \
./Drivers/libscpi/src/minimal.d \
./Drivers/libscpi/src/parser.d \
./Drivers/libscpi/src/units.d \
./Drivers/libscpi/src/utils.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/libscpi/src/%.o Drivers/libscpi/src/%.su Drivers/libscpi/src/%.cyclo: ../Drivers/libscpi/src/%.c Drivers/libscpi/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/libscpi/inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-libscpi-2f-src

clean-Drivers-2f-libscpi-2f-src:
	-$(RM) ./Drivers/libscpi/src/error.cyclo ./Drivers/libscpi/src/error.d ./Drivers/libscpi/src/error.o ./Drivers/libscpi/src/error.su ./Drivers/libscpi/src/expression.cyclo ./Drivers/libscpi/src/expression.d ./Drivers/libscpi/src/expression.o ./Drivers/libscpi/src/expression.su ./Drivers/libscpi/src/fifo.cyclo ./Drivers/libscpi/src/fifo.d ./Drivers/libscpi/src/fifo.o ./Drivers/libscpi/src/fifo.su ./Drivers/libscpi/src/ieee488.cyclo ./Drivers/libscpi/src/ieee488.d ./Drivers/libscpi/src/ieee488.o ./Drivers/libscpi/src/ieee488.su ./Drivers/libscpi/src/lexer.cyclo ./Drivers/libscpi/src/lexer.d ./Drivers/libscpi/src/lexer.o ./Drivers/libscpi/src/lexer.su ./Drivers/libscpi/src/minimal.cyclo ./Drivers/libscpi/src/minimal.d ./Drivers/libscpi/src/minimal.o ./Drivers/libscpi/src/minimal.su ./Drivers/libscpi/src/parser.cyclo ./Drivers/libscpi/src/parser.d ./Drivers/libscpi/src/parser.o ./Drivers/libscpi/src/parser.su ./Drivers/libscpi/src/units.cyclo ./Drivers/libscpi/src/units.d ./Drivers/libscpi/src/units.o ./Drivers/libscpi/src/units.su ./Drivers/libscpi/src/utils.cyclo ./Drivers/libscpi/src/utils.d ./Drivers/libscpi/src/utils.o ./Drivers/libscpi/src/utils.su

.PHONY: clean-Drivers-2f-libscpi-2f-src

