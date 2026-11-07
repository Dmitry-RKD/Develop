################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../EEPROM/Src/Protocol/Src/Protocol.c 

OBJS += \
./EEPROM/Src/Protocol/Src/Protocol.o 

C_DEPS += \
./EEPROM/Src/Protocol/Src/Protocol.d 


# Each subdirectory must supply rules for building sources it contributes
EEPROM/Src/Protocol/Src/%.o EEPROM/Src/Protocol/Src/%.su EEPROM/Src/Protocol/Src/%.cyclo: ../EEPROM/Src/Protocol/Src/%.c EEPROM/Src/Protocol/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Modbus/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/AT24Cxx/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-EEPROM-2f-Src-2f-Protocol-2f-Src

clean-EEPROM-2f-Src-2f-Protocol-2f-Src:
	-$(RM) ./EEPROM/Src/Protocol/Src/Protocol.cyclo ./EEPROM/Src/Protocol/Src/Protocol.d ./EEPROM/Src/Protocol/Src/Protocol.o ./EEPROM/Src/Protocol/Src/Protocol.su

.PHONY: clean-EEPROM-2f-Src-2f-Protocol-2f-Src

