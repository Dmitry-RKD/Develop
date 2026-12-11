################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/socket.c \
../Drivers/Ethernet/wizchip_conf.c \
../Drivers/Ethernet/wizchip_port.c 

OBJS += \
./Drivers/Ethernet/socket.o \
./Drivers/Ethernet/wizchip_conf.o \
./Drivers/Ethernet/wizchip_port.o 

C_DEPS += \
./Drivers/Ethernet/socket.d \
./Drivers/Ethernet/wizchip_conf.d \
./Drivers/Ethernet/wizchip_port.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/%.o Drivers/Ethernet/%.su Drivers/Ethernet/%.cyclo: ../Drivers/Ethernet/%.c Drivers/Ethernet/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/SCPI_lib/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/HTTP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/TCP_Server/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/LED_WS2812/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/MUX_HC40__/Inc" -I"C:/Users/VirtWin10/Desktop/Test_version_develop/SCDA_Led/Drivers/Ethernet" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet

clean-Drivers-2f-Ethernet:
	-$(RM) ./Drivers/Ethernet/socket.cyclo ./Drivers/Ethernet/socket.d ./Drivers/Ethernet/socket.o ./Drivers/Ethernet/socket.su ./Drivers/Ethernet/wizchip_conf.cyclo ./Drivers/Ethernet/wizchip_conf.d ./Drivers/Ethernet/wizchip_conf.o ./Drivers/Ethernet/wizchip_conf.su ./Drivers/Ethernet/wizchip_port.cyclo ./Drivers/Ethernet/wizchip_port.d ./Drivers/Ethernet/wizchip_port.o ./Drivers/Ethernet/wizchip_port.su

.PHONY: clean-Drivers-2f-Ethernet

