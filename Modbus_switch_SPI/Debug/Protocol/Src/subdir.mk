################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Protocol/Src/Protocol.c 

OBJS += \
./Protocol/Src/Protocol.o 

C_DEPS += \
./Protocol/Src/Protocol.d 


# Each subdirectory must supply rules for building sources it contributes
Protocol/Src/%.o Protocol/Src/%.su Protocol/Src/%.cyclo: ../Protocol/Src/%.c Protocol/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/EEPROM/Inc" -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Protocol/Inc" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Modbus/Inc" -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Protocol-2f-Src

clean-Protocol-2f-Src:
	-$(RM) ./Protocol/Src/Protocol.cyclo ./Protocol/Src/Protocol.d ./Protocol/Src/Protocol.o ./Protocol/Src/Protocol.su

.PHONY: clean-Protocol-2f-Src

