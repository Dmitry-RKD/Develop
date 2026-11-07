################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Relay/Src/Relay.c 

OBJS += \
./Relay/Src/Relay.o 

C_DEPS += \
./Relay/Src/Relay.d 


# Each subdirectory must supply rules for building sources it contributes
Relay/Src/%.o Relay/Src/%.su Relay/Src/%.cyclo: ../Relay/Src/%.c Relay/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/libscpi/inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Drivers/Ethernet" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Home_mode/Switch_Ethernet_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Relay-2f-Src

clean-Relay-2f-Src:
	-$(RM) ./Relay/Src/Relay.cyclo ./Relay/Src/Relay.d ./Relay/Src/Relay.o ./Relay/Src/Relay.su

.PHONY: clean-Relay-2f-Src

