################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../AT24Cxx/Src/AT24Cxx.c 

OBJS += \
./AT24Cxx/Src/AT24Cxx.o 

C_DEPS += \
./AT24Cxx/Src/AT24Cxx.d 


# Each subdirectory must supply rules for building sources it contributes
AT24Cxx/Src/%.o AT24Cxx/Src/%.su AT24Cxx/Src/%.cyclo: ../AT24Cxx/Src/%.c AT24Cxx/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/EEPROM/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Protocol/Inc" -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Modbus/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/AT24Cxx/Inc" -I"C:/Users/VirtWin10/Desktop/Home_mode/Modbus_switch_SPI/Relay/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-AT24Cxx-2f-Src

clean-AT24Cxx-2f-Src:
	-$(RM) ./AT24Cxx/Src/AT24Cxx.cyclo ./AT24Cxx/Src/AT24Cxx.d ./AT24Cxx/Src/AT24Cxx.o ./AT24Cxx/Src/AT24Cxx.su

.PHONY: clean-AT24Cxx-2f-Src

