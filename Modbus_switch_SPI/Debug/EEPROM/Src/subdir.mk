################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../EEPROM/Src/eeprom.c 

OBJS += \
./EEPROM/Src/eeprom.o 

C_DEPS += \
./EEPROM/Src/eeprom.d 


# Each subdirectory must supply rules for building sources it contributes
EEPROM/Src/%.o EEPROM/Src/%.su EEPROM/Src/%.cyclo: ../EEPROM/Src/%.c EEPROM/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/EEPROM/Inc" -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Protocol/Inc" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Modbus/Inc" -I"C:/Users/Dmitry/Desktop/Работа/Test_version_develop/Develop/Modbus_switch_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-EEPROM-2f-Src

clean-EEPROM-2f-Src:
	-$(RM) ./EEPROM/Src/eeprom.cyclo ./EEPROM/Src/eeprom.d ./EEPROM/Src/eeprom.o ./EEPROM/Src/eeprom.su

.PHONY: clean-EEPROM-2f-Src

