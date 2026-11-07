################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/Ethernet/loopback/loopback.c 

OBJS += \
./Drivers/Ethernet/loopback/loopback.o 

C_DEPS += \
./Drivers/Ethernet/loopback/loopback.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/Ethernet/loopback/%.o Drivers/Ethernet/loopback/%.su Drivers/Ethernet/loopback/%.cyclo: ../Drivers/Ethernet/loopback/%.c Drivers/Ethernet/loopback/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-Ethernet-2f-loopback

clean-Drivers-2f-Ethernet-2f-loopback:
	-$(RM) ./Drivers/Ethernet/loopback/loopback.cyclo ./Drivers/Ethernet/loopback/loopback.d ./Drivers/Ethernet/loopback/loopback.o ./Drivers/Ethernet/loopback/loopback.su

.PHONY: clean-Drivers-2f-Ethernet-2f-loopback

